#include <iostream>

int A, B;

int main() {
    std::cin >> A >> B;

    if(A + B == 1) std::cout << "SR";
    else if(A + B == 2) std::cout << "RA";
    else std::cout << "AS";
    
    return 0;
}