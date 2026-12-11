#include <iostream>

#include <algorithm>

int N;
int a[200'000];
int b[200'000];

int dp[200'000][3];

int main(){
    std::cin >> N;
    for(int i = 0; i < N; ++i) std::cin >> a[i];
    for(int i = 0; i < N; ++i) std::cin >> b[i];

    dp[0][0] = a[0] * b[0];
    dp[0][1] = a[0] * (1 - b[0]);

    for(int i = 1; i < N; ++i){
        dp[i][0] = dp[i - 1][0] + a[i] * b[i];
        dp[i][1] = std::max(dp[i - 1][0], dp[i - 1][1]) + a[i] * (1 - b[i]);
        dp[i][2] = std::max(dp[i - 1][1], dp[i - 1][2]) + a[i] * b[i];
    }

    std::cout << std::max(dp[N - 1][1], dp[N - 1][2]);
}