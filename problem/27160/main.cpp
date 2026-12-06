#include <iostream>

#include <unordered_map>

int N;

std::unordered_map<std::string, int> F;

int main(){
    std::cin >> N;
    
    while(N--){
        std::string S;
        int X;

        std::cin >> S >> X;

        F[S] += X;
    }

    for(std::pair<std::string, int> p: F){
        if(p.second == 5){
            std::cout << "YES";
            
            return 0;
        }
    }

    std::cout << "NO";

    return 0;
}