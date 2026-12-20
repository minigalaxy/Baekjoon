#include <iostream>

int N, K;

constexpr long long MOD = 998'244'353;

long long dp[3'000][3'000];

int main() {
    std::cin >> N >> K;

    dp[0][0] = 1LL;

    for(int i = 1; i < N; ++i){
        for(int j = 0; j < K; ++j){
            dp[i][j] = (dp[i - 1][j] * (j + 1)) % MOD;
            if(j > 0)
                dp[i][j] = (dp[i][j] + dp[i - 1][j - 1]) % MOD;
        }
    }

    std::cout << dp[N - 1][K - 1];
    
    return 0;
}