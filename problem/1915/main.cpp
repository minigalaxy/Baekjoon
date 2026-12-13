#include <iostream>

#include <algorithm>

int n, m;

std::string arr[1'000];

int dp[1'000][1'000];

int res = 0;

int main(){
    std::cin >> n >> m;

    for(int i = 0; i < n; ++i) std::cin >> arr[i];

    for(int i = 0; i < n; ++i){
        for(int j = 0; j < m; ++j){
            if(arr[i][j] == '1'){
                dp[i][j] = 1;

                if(i > 0 && j > 0){
                    dp[i][j] = std::min(dp[i - 1][j], dp[i][j - 1]);
                    dp[i][j] += arr[i - dp[i][j]][j - dp[i][j]] - '0';
                }
            }
        }
    }

    // for(int i = 0; i < n; ++i){
    //     for(int j = 0; j < m; ++j) std::cout << '(' << dp[i][j][0] << ',' << dp[i][j][1] << ") ";
    //     std::cout << '\n';
    // }
    
    for(int i = 0; i < n; ++i){
        for(int j = 0; j < m; ++j){
            res = std::max(res, dp[i][j]);
        }
    }

    std::cout << res * res;

    return 0;
}