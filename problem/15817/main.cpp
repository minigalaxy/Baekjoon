#include <iostream>

int N, x;

int L[100], C[100];

int dp[101][10'001] = { 0, };

int main(){
    std::cin >> N >> x;

    for(int i = 0; i < N; ++i) std::cin >> L[i] >> C[i];

    dp[0][x] = 1;

    for(int i = 1; i <= N; ++i){
        for(int j = 0; j <= C[i - 1]; ++j){
            for(int k = 0; k + j * L[i - 1] <= x; ++k){
                dp[i][k] += dp[i - 1][k + j * L[i - 1]];
            }
        }
    }

    std::cout << dp[N][0] << '\n';

    return 0;
}