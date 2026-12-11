#include <iostream>

int n;

int dp[2][2];

constexpr int mod = 10;

int main(){
    std::cin >> n;

    dp[1][0] = 0;
    dp[1][1] = 1;

    for(int i = 0; i < n; ++i){
        dp[i & 1][0] = (dp[(i - 1) & 1][0] + dp[(i - 1) & 1][1]) % mod;
        dp[i & 1][1] = dp[(i - 1) & 1][0];
    }

    std::cout << (dp[(n - 1) & 1][0] + dp[(n - 1) & 1][1]) % mod; 

    return 0;
}