#include "Thirteen.h"
#include <cstring>
#include <algorithm>
#include <cmath>

unsigned char charToVal(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'A' && c <= 'C') return 10 + (c - 'A');
    throw std::invalid_argument("Invalid Base-13 character");
}

char valToChar(unsigned char v) {
    if (v >= 0 && v <= 9) return v + '0';
    if (v >= 10 && v <= 12) return 'A' + (v - 10);
    throw std::invalid_argument("Invalid Base-13 value");
}


Thirteen::Thirteen() : _size(1) {
    _digits = new unsigned char[1];
    _digits[0] = 0;
}

Thirteen::Thirteen(const size_t& n, unsigned char t) {
    if (t > 12) throw std::invalid_argument("Digit must be between 0 and 12");
    if (n == 0) {
        _size = 1;
        _digits = new unsigned char[1];
        _digits[0] = 0;
    } else {
        _size = n;
        _digits = new unsigned char[_size];
        for (size_t i = 0; i < _size; ++i) _digits[i] = t;
    }
}

Thirteen::Thirteen(const std::initializer_list<unsigned char>& t) {
    _size = t.size();
    if (_size == 0) {
        _size = 1;
        _digits = new unsigned char[1];
        _digits[0] = 0;
        return;
    }
    _digits = new unsigned char[_size];
    size_t i = 0;
    for (auto it = t.begin(); it != t.end(); ++it) {
        if (*it > 12) {
            delete[] _digits;
            throw std::invalid_argument("Digit must be between 0 and 12");
        }
        _digits[_size - 1 - i] = *it;
        i++;
    }
    _cleanup();
}

Thirteen::Thirteen(const std::string& t) {
    if (t.empty()) {
        _size = 1;
        _digits = new unsigned char[1];
        _digits[0] = 0;
        return;
    }
    _size = t.length();
    _digits = new unsigned char[_size];
    
    for (size_t i = 0; i < _size; ++i) {
        _digits[i] = charToVal(t[_size - 1 - i]);
    }
    _cleanup();
}

Thirteen::Thirteen(const Thirteen& other) : _size(other._size) {
    _digits = new unsigned char[_size];
    std::memcpy(_digits, other._digits, _size);
}

Thirteen::Thirteen(Thirteen&& other) noexcept : _digits(other._digits), _size(other._size) {
    other._digits = nullptr;
    other._size = 0;
}

Thirteen::~Thirteen() noexcept {
    delete[] _digits;
}

void Thirteen::_cleanup() {
    if (_size > 1 && _digits[_size - 1] == 0) {
        size_t newSize = _size;
        while (newSize > 1 && _digits[newSize - 1] == 0) {
            newSize--;
        }
        if (newSize != _size) {
            unsigned char* newDigits = new unsigned char[newSize];
            std::memcpy(newDigits, _digits, newSize);
            delete[] _digits;
            _digits = newDigits;
            _size = newSize;
        }
    }
}


size_t Thirteen::getSize() const { return _size; }
unsigned char Thirteen::getDigit(size_t index) const {
    if (index >= _size) throw std::out_of_range("Index out of range");
    return _digits[index];
}

std::string Thirteen::toString() const {
    if (_size == 0) return "";
    std::string s = "";
    for (size_t i = 0; i < _size; ++i) {
        s += valToChar(_digits[i]);
    }
    std::reverse(s.begin(), s.end());
    return s;
}

Thirteen Thirteen::add(const Thirteen& other) const {
    size_t maxSize = std::max(_size, other._size);
    unsigned char* resDigits = new unsigned char[maxSize + 1];
    std::memset(resDigits, 0, maxSize + 1);

    unsigned char carry = 0;
    for (size_t i = 0; i < maxSize || carry; ++i) {
        unsigned char val1 = (i < _size) ? _digits[i] : 0;
        unsigned char val2 = (i < other._size) ? other._digits[i] : 0;
        unsigned int sum = val1 + val2 + carry;
        
        resDigits[i] = sum % 13;
        carry = sum / 13;
    }

    size_t realSize = maxSize + 1;
    while (realSize > 1 && resDigits[realSize - 1] == 0) realSize--;

    std::string tempS;
    for (size_t i = 0; i < realSize; ++i) {
        tempS += valToChar(resDigits[realSize - 1 - i]);
    }
    delete[] resDigits;
    return Thirteen(tempS);
}

Thirteen Thirteen::sub(const Thirteen& other) const {
    if (isLess(other)) {
        throw std::invalid_argument("Result would be negative (unsigned type)");
    }

    unsigned char* resDigits = new unsigned char[_size];
    std::memset(resDigits, 0, _size);
    
    int borrow = 0;
    for (size_t i = 0; i < _size; ++i) {
        int val1 = _digits[i];
        int val2 = (i < other._size) ? other._digits[i] : 0;
        
        int diff = val1 - val2 - borrow;
        if (diff < 0) {
            diff += 13;
            borrow = 1;
        } else {
            borrow = 0;
        }
        resDigits[i] = static_cast<unsigned char>(diff);
    }

    size_t realSize = _size;
    while (realSize > 1 && resDigits[realSize - 1] == 0) realSize--;

    std::string tempS;
    for (size_t i = 0; i < realSize; ++i) {
        tempS += valToChar(resDigits[realSize - 1 - i]);
    }
    delete[] resDigits;
    return Thirteen(tempS);
}


bool Thirteen::isEqual(const Thirteen& other) const {
    if (_size != other._size) return false;
    return std::memcmp(_digits, other._digits, _size) == 0;
}

bool Thirteen::isLess(const Thirteen& other) const {
    if (_size < other._size) return true;
    if (_size > other._size) return false;

    for (size_t i = _size; i > 0; --i) {
        if (_digits[i-1] < other._digits[i-1]) return true;
        if (_digits[i-1] > other._digits[i-1]) return false;
    }
    return false;
}

bool Thirteen::isGreater(const Thirteen& other) const {
    return !isLess(other) && !isEqual(other);
}