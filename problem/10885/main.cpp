#include <iostream>
#include <algorithm>

constexpr int MOD = 1'000'000'007;

int T;

int N;
int a[100'000];

int dp[2][2];

int modpow[100'001] = { 1, };

int main(){
    for(int i = 1; i <= 100'000; i++) modpow[i] = (modpow[i - 1] << 1) % MOD;

    std::cin >> T;

    while(T--){
        std::cin >> N;

        for(int i = 0; i < N; ++i) std::cin >> a[i];

        dp[1][0] = dp[1][1] = -100'000;

        int exp = -1;

        for(int i = 0; i < N; ++i){
            if(a[i] > 0){
                dp[i & 1][0] = std::max(a[i] - 1, dp[1 - (i & 1)][0] + a[i] - 1);
                dp[i & 1][1] = dp[1 - (i & 1)][1] + a[i] - 1;
            } else if(a[i] < 0){
                dp[i & 1][0] = dp[1 - (i & 1)][1] + -a[i] - 1;
                dp[i & 1][1] = std::max(-a[i] - 1, dp[1 - (i & 1)][0] + -a[i] - 1);
            }
            else dp[i & 1][0] = dp[i & 1][1] = -100'000;

            exp = std::max(exp, dp[i & 1][0]);
        }

        if(N == 1) std::cout << a[0] << '\n';
        else if(exp < 0) std::cout << 0 << '\n';
        else std::cout << modpow[exp] << '\n';
    }

    return 0;
}