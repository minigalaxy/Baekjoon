#include <iostream>

#include <algorithm>

int N;

std::pair<int, int> C[50];

long long is_safe[50];

int max_chord(int i, long long c){
    if(i == N) return 0;
    
    if(c & (1LL << i))
        return std::max(max_chord(i + 1, c), max_chord(i + 1, c & is_safe[i]) + 1);

    return max_chord(i + 1, c);
}

int main(){
    std::cin >> N;

    for(int i = 0; i < N; ++i){
        std::cin >> C[i].first >> C[i].second;

        if(C[i].first > C[i].second)
            std::swap(C[i].first, C[i].second);
    }

    for(int i = 0; i < N; ++i)
        is_safe[i] = ((1LL << N) - 1LL) & (~(1LL << i));
    
    for(int i = 0; i < N - 1; ++i){
        for(int j = i + 1; j < N; ++j){
            if((C[j].first < C[i].first && C[i].first < C[j].second)
              ^ (C[j].first < C[i].second && C[i].second < C[j].second)){
                is_safe[i] &= ~(1LL << j);
                is_safe[j] &= ~(1LL << i);
            }
        }
    }

    std::cout << max_chord(0, (1LL << N) - 1LL);

    return 0;
}