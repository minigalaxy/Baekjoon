#include <iostream>

std::string ISBN;

int sum = 0;

int main(){
    std::cin >> ISBN;

    for(int i = 0; i < ISBN.size(); ++i){
        if(ISBN[i] != '*')
            if(i & 1 == 1) sum += (ISBN[i] - '0') * 3;
            else sum += ISBN[i] - '0';
    }

    sum %= 10;

    if(sum == 0) std::cout << 0;
    else
        if(ISBN.find('*') & 1 == 1){
            if((10 - sum) % 3 == 0) std::cout << (10 - sum) / 3;
            else if((20 - sum) % 3 == 0) std::cout << (20 - sum) / 3;
            else std::cout << (30 - sum) / 3;
        }
        else std::cout << 10 - sum;

    return 0;
}