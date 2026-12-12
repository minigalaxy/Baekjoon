#include <iostream>

int n, m;

long long dp[1'000][1'000] = { 0, };

constexpr long long mod = 1'000'000'007;

int main(){
    std::cin >> n >> m;

    dp[0][0] = 1;

    for(int i = 0; i < n; ++i){
        for(int j = 0; j < m; ++j){
            if(i > 0 && j > 0) dp[i][j] = (dp[i][j] + dp[i - 1][j - 1]) % mod;
            if(i > 0) dp[i][j] = (dp[i][j] + dp[i - 1][j]) % mod;
            if(j > 0) dp[i][j] = (dp[i][j] + dp[i][j - 1]) % mod;
        }
    }

    std::cout << dp[n - 1][m - 1];

    return 0;
}