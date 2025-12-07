#ifndef THIRTEEN_H
#define THIRTEEN_H

#include <iostream>
#include <string>
#include <initializer_list>
#include <stdexcept>

class Thirteen {
private:
    unsigned char* _digits;
    size_t _size;

     void _cleanup(); 

public:
    // Конструкторы
    Thirteen();                                                 
    Thirteen(const size_t& n, unsigned char t = 0);            
    Thirteen(const std::initializer_list<unsigned char>& t);   
    Thirteen(const std::string& t);          
    
    // Копирование и перемещение
    Thirteen(const Thirteen& other);              
    Thirteen(Thirteen&& other) noexcept;                  
    virtual ~Thirteen() noexcept;                  

    // Методы доступа (геттеры)
    size_t getSize() const;
    unsigned char getDigit(size_t index) const;
    std::string toString() const; 

    Thirteen add(const Thirteen& other) const;
    Thirteen sub(const Thirteen& other) const;

    bool isEqual(const Thirteen& other) const;
    bool isLess(const Thirteen& other) const;
    bool isGreater(const Thirteen& other) const;
};

#endif