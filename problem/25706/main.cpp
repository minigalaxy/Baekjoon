#include <iostream>

int N;

int ramp[200'000];

int dp[400'001] = { 0, };

int main(){
    std::cin >> N;

    for(int i = 0; i < N; ++i)
        std::cin >> ramp[i];

    for(int i = N - 1; i >= 0; --i)
        dp[i] = dp[i + ramp[i] + 1] + 1;
    
    for(int i = 0; i < N; ++i)
        std::cout << dp[i] << ' ';

    return 0;
}