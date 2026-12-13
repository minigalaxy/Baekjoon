#include <iostream>

int N, M;

int value[1'000][1'000];

int dp[1'000][1'000][2] = { 0, };

int main(){
    std::cin >> N >> M;

    for(int i = 0; i < N; ++i)
        for(int j = 0; j < M; ++j)
            std::cin >> value[i][j];

    dp[0][0][0] = dp[0][0][1] = value[0][0];

    for(int i = 1; i < M; ++i) dp[0][i][0] = dp[0][i][1] = dp[0][i - 1][0] + value[0][i];

    for(int i = 1; i < N; ++i){
        for(int j = 0; j < M; ++j)
            dp[i][j][0] = dp[i][j][1] = std::max(dp[i - 1][j][0], dp[i - 1][j][1]) + value[i][j];

        for(int j = 1; j < M; ++j)
            dp[i][j][1] = std::max(dp[i][j][1], dp[i][j - 1][1] + value[i][j]);
        
        for(int j = M - 2; j >= 0; --j)
            dp[i][j][0] = std::max(dp[i][j][0], dp[i][j + 1][0] + value[i][j]);
    }

    // for(int i = 0; i < N; ++i){
    //     for(int j = 0; j < M; ++j)
    //         std::cout << '(' << dp[i][j][0] << ',' << dp[i][j][1] << ") ";
    //     std::cout << '\n';
    // }

    std::cout << dp[N - 1][M - 1][1];

    return 0;
}