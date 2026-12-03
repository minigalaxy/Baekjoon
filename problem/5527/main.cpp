#include <iostream>
#include <algorithm>

int N;

bool light[100'000];

int dp[3] = { 1, };

int res = 1;

int main(){
    std::cin >> N;

    for(int i = 0; i < N; ++i) std::cin >> light[i];

    for(int i = 1; i < N; ++i){
        if(light[i] != light[i - 1])
            for(int j = 0; j < 3; ++j)
                dp[j] = dp[j] + 1;
        else {
            for(int j = 2; j > 0; --j)
                dp[j] = dp[j - 1] + 1;

            dp[0] = 1;
        }

        res = std::max({ res, dp[0], dp[1], dp[2] });
    }

    std::cout << res;

    return 0;
}