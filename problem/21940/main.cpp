#include <iostream>

#include <vector>

#include <algorithm>

constexpr int INF = 1'000'000'000;

int N, M;

int T[201][201];

int K;

int C[200];

std::vector<std::pair<int, int>> X;

int main(){
    std::cin >> N >> M;

    for(int i = 1; i <= N; ++i)
        for(int j = 1; j <= N; ++j)
            if(i == j) T[i][j] = 0;
            else T[i][j] = INF;
    

    for(int i = 0; i < M; ++i){
        int A, B;
        std::cin >> A >> B;

        std::cin >> T[A][B];
    }

    std::cin >> K;

    for(int i = 0; i < K; ++i) std::cin >> C[i];

    for(int k = 1; k <= N; ++k)
        for(int i = 1; i <= N; ++i)
            for(int j = 1; j <= N; ++j)
                T[i][j] = std::min(T[i][j], T[i][k] + T[k][j]);

    for(int i = 1; i <= N; ++i){
        int far = 0;

        for(int j = 0; j < K; ++j)
            far = std::max(far, T[C[j]][i] + T[i][C[j]]);
        
        if(far >= INF) continue;

        X.push_back({ far, i });
    }

    std::sort(X.begin(), X.end());

    for(int i = 0; i < X.size() && X[i].first == X[0].first; ++i)
        std::cout << X[i].second << ' ';
    
    return 0;
}