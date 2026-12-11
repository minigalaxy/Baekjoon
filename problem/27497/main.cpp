#include <iostream>

#include <deque>

int N;

int b;
char c;

std::deque<std::pair<char, int>> S;

int main(){
    std::cin >> N;

    for(int i = 0; i < N; ++i){
        std::cin >> b;

        if(b == 1){
            std::cin >> c;

            S.push_back({ c, i });
        } else if(b == 2){
            std::cin >> c;

            S.push_front({ c, i });
        } else {
            if(!S.empty()){
                if(S.front().second > S.back().second) S.pop_front();
                else S.pop_back();
            }
        }
    }

    if(S.empty()) std::cout << 0;

    while(!S.empty()){
        std::cout << S.front().first;
        S.pop_front();
    }

    return 0;
}