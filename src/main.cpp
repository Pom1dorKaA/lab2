#include <iostream>
#include <string>
#include "Thirteen.h"

int main() {
    std::cout << "enter two numbers" << std::endl;
    std::string x_s, y_s;

    std::cin >> x_s;
    std::cin >> y_s;

    Thirteen x{x_s};
    Thirteen y{y_s};

    Thirteen add{x.add(y)};
    
    Thirteen sub{x.sub(y)};

    std::cout << "sum: ";
    std::cout << add.toString() << std::endl;
  
    std::cout << "dif: ";
    std::cout << sub.toString() << std::endl;

    return 0;
}