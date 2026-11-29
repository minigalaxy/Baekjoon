#include <iostream>
#include <algorithm>

int T;

int N;
int a[100'000];

int dp[100'000][2];

int main(){
    std::cin >> T;

    while(T--){
        std::cin >> N;

        for(int i = 0; i < N; ++i) std::cin >> a[i];

        dp[0][0] = dp[0][1] = 0;
        if(a[0] >= 0) dp[0][0] = a[0];
        else dp[0][1] = -a[0];

        int res = a[0];

        for(int i = 1; i < N; ++i){
            if(a[i] > 0){
                dp[i][0] = std::max(a[i], dp[i - 1][0] * a[i]);
                dp[i][1] = dp[i - 1][1] * a[i];
            } else if(a[i] < 0){
                dp[i][0] = dp[i - 1][1] * -a[i];
                dp[i][1] = std::max(-a[i], dp[i - 1][0] * -a[i]);
            }
            else dp[i][0] = dp[i][1] = 0;

            res = std::max(res, dp[i][0]);
        }

        std::cout << res << '\n';
    }

    return 0;
}