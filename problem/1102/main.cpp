#include <iostream>

#include <algorithm>

int N;

int C[16][16];

constexpr int INF = 16 * 36 + 1;

int dp[17][65536];

std::string S;

unsigned int state = 0;

int P;

int res = INF;

int main(){
    std::cin >> N;

    for(int i = 0; i < N; ++i)
        for(int j = 0; j < N; ++j)
            std::cin >> C[i][j];

    std::cin >> S;

    for(int i = 0; i < N; ++i)
        if(S[i] == 'Y') state |= (1 << i);

    std::cin >> P;

    for(int i = __builtin_popcount(state); i <= P; ++i)
        for(int j = 0; j < (1 << N); ++j)
            dp[i][j] = INF;

    dp[__builtin_popcount(state)][state] = 0;

    for(int c = __builtin_popcount(state); c < P; ++c)
        for(int s = 0; s < (1 << N); ++s)
            for(int i = 0; i < N; ++i)
                if((s & (1 << i)) > 0)
                    for(int j = 0; j < N; ++j)
                        if((s & (1 << j)) == 0)
                            dp[c + 1][s | (1 << j)] = std::min(dp[c + 1][s | (1 << j)], dp[c][s] + C[i][j]);
    
    for(int i = 0; i < (1 << N); ++i) res = std::min(res, dp[P][i]);

    std::cout << ((res == INF) ? -1 : res);
}