#include <iostream>

#include <algorithm>

#include <queue>
#include <vector>

int N, M;

std::vector<int> edge[200'001];

std::queue<int> visit;
int dist[200'001] = { 0, };

int max_dist;

int cnt[200'001] = { 0, };

constexpr long long mod = 1'000'000'007;

long long res = 1;

int main(){
    std::cin >> N >> M;

    for(int i = 0; i < M; ++i){
        int a, b;
        std::cin >> a >> b;

        edge[a].push_back(b);
        edge[b].push_back(a);
    }

    visit.push(1);
    dist[1] = 1;

    while(!visit.empty()){
        int v = visit.front();
        visit.pop();

        ++cnt[dist[v]];

        for(int next: edge[v]){
            if(dist[next] == 0){
                visit.push(next);
                dist[next] = dist[v] + 1;
            }
        }
    }

    max_dist = *std::max_element(dist + 1, dist + N + 1);

    for(int i = 1; i <= max_dist; ++i)
        res = (res * (cnt[i] + 1)) % mod;

    std::cout << (res - 1 + mod) % mod;

    return 0;
}