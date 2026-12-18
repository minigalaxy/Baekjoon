#include <iostream>

int N, K;

constexpr int MOD = 1'000'000'003;

int dp[1'000][1'001][2] = { 0, };

int res = 0;

int main(){
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::cin >> N >> K;

    dp[0][0][0] = 1;
    dp[0][1][1] = 0;

    for(int i = 1; i < N; ++i){
        for(int j = 0; j <= K; ++j){
            dp[i][j][0] = dp[i - 1][j][0] + dp[i - 1][j][1];
            if(j > 0) dp[i][j][1] = dp[i - 1][j - 1][0];
            
            dp[i][j][0] %= MOD;
            dp[i][j][1] %= MOD;
        }
    }

    res = (dp[N - 1][K][1] + dp[N - 1][K][0]) % MOD;

    dp[0][0][0] = 0;
    dp[0][1][1] = 1;

    for(int i = 1; i < N; ++i){
        for(int j = 0; j <= K; ++j){
            dp[i][j][0] = dp[i - 1][j][0] + dp[i - 1][j][1];
            if(j > 0) dp[i][j][1] = dp[i - 1][j - 1][0];
            
            dp[i][j][0] %= MOD;
            dp[i][j][1] %= MOD;
        }
    }

    std::cout << (res + dp[N - 1][K][0]) % MOD;
}