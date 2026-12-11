#include <iostream>

#include <algorithm>

int N;

std::string S;

int dp[5'000][3];

int main(){
    std::cin >> N >> S;

    for(int i = 0; i < N; ++i) dp[i][0] = dp[i][1] = dp[i][2] = 5'000;

    dp[0][0] = 1;

    for(int i = 1; i < N; ++i){
        if(S[i] != '0')
            for(int j = 0; j < 3; ++j)
                dp[i][0] = std::min(dp[i][0], dp[i - 1][j] + 1);
        
        dp[i][1] = dp[i - 1][0];
        
        if(i >= 2 && stoi(S.substr(i - 2, 3)) <= 641) dp[i][2] = dp[i - 1][1];
    }

    std::cout << std::min({ dp[N - 1][0], dp[N - 1][1], dp[N - 1][2] });

    return 0;
}