#include <iostream>

#include <algorithm>

#include <vector>

int N;

int V[10'001];

std::vector<int> edge[10'001];

// dp[i][s] = i번째 마을을 최상단으로 하는 서브 트리의 최대 우수마을 주민
// s = i번째 마을의 3가지 상태 : 0 - 우수마을, 1 - 우수마을이 아니고 인접 자식 마을에 우수마을이 있음, 2 - 우수마을이 아니고 인접 자식 마을에 우수마을이 없음
int dp[10'001][3];

void solve(int p, int c){
    dp[c][1] = 0;
    dp[c][2] = 0;
    
    int md = 100'000'000;

    for(int nx: edge[c])
        if(nx != p){
            solve(c, nx);
            
            dp[c][1] += std::max({ dp[nx][0], dp[nx][1], dp[nx][2] });
            md = std::min(md, std::max({ dp[nx][0], dp[nx][1], dp[nx][2] }) - dp[nx][0]);
            dp[c][2] += std::max(dp[nx][1], dp[nx][2]);
        }
    
    dp[c][0] = dp[c][2] + V[c];
    if(edge[c].size() > 1) dp[c][1] -= md;
}

int main(){
    std::cin >> N;

    for(int i = 1; i <= N; ++i) std::cin >> V[i];

    for(int i = 0; i < N - 1; ++i){
        int u, v;
        std::cin >> u >> v;

        edge[u].push_back(v);
        edge[v].push_back(u);
    }

    solve(1, 1);

    std::cout << std::max({ dp[1][0], dp[1][1], dp[1][2] });

    return 0;
}