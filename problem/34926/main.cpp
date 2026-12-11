#include <iostream>

int N, K;

std::string obstacles;

bool dp[2'000'000];

int main(){
    std::cin >> N >> K;
    std::cin >> obstacles;

    dp[0] = true;

    for(int i = 0; i < N; ++i){
        if(obstacles[i] != '#'){
            dp[i + K] |= dp[i];
            dp[i + 1] |= dp[i];
        }
    }

    std::cout << (dp[N - 1] ? "YES" : "NO");

    return 0;
}