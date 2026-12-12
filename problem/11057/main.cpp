#include <iostream>

int N;

int dp[1'000][10] = { 0, };

constexpr int mod = 10'007;

int res = 0;

int main(){
    std::cin >> N;

    for(int i = 0; i < 10; ++i) dp[0][i] = 1;

    for(int i = 1; i < N; ++i){
        for(int j = 0; j < 10; ++j){
            for(int k = 0; k <= j; ++k){
                dp[i][j] = (dp[i][j] + dp[i - 1][k]) % mod;
            }
        }
    }

    for(int i = 0; i < 10; ++i) res = (res + dp[N - 1][i]) % mod;

    std::cout << res;

    return 0;
}