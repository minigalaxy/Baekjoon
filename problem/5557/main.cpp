#include <iostream>

int N;

int nums[100];

long long dp[99][21];

int main(){
    std::cin >> N;

    for(int i = 0; i < N; ++i) std::cin >> nums[i];

    dp[0][nums[0]] = 1;

    for(int i = 1; i < N - 1; ++i){
        for(int j = 0; j <= 20; ++j){
            if(j - nums[i] >= 0) dp[i][j] += dp[i - 1][j - nums[i]];
            if(j + nums[i] <= 20) dp[i][j] += dp[i - 1][j + nums[i]];
        }
    }

    std::cout << dp[N - 2][nums[N - 1]];

    return 0;
}