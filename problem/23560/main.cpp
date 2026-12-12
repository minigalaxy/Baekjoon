#include <iostream>

int N;

int dp[46][46] = { 0, };

int res = 0;

int main(){
    std::cin >> N;

    dp[0][0] = 1;

    for(int i = 0; i <= N * 3; ++i){
        for(int j = 0; i + j <= N * 3; ++j){
            if(i > 0 && ((i % 3) == 2) == (((i + j) % 3) == 2)) dp[i][j] += dp[i - 1][j];
            if(j > 0 && ((j % 3) == 2) == (((i + j) % 3) == 2)) dp[i][j] += dp[i][j - 1];
        }
    }

    for(int i = 0; i <= N * 3; ++i) res += dp[i][N * 3 - i];

    std::cout << res / 2;

    return 0;
}