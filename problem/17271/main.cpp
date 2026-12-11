#include <iostream>

constexpr int mod = 1'000'000'007;

int N, M;

int dp[10'001];

int main(){
    std::cin >> N >> M;

    dp[0] = 1;

    for(int i = 1; i <= N; ++i){
        dp[i] = dp[i - 1];
        if(i >= M) dp[i] += dp[i - M];

        dp[i] %= mod;
    }

    std::cout << dp[N];

    return 0;
}