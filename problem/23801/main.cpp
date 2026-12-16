#include <iostream>

#include <queue>
#include <vector>

int N, M;

std::vector<std::pair<int, long long>> edge[100'001];

int X, Z;

int P;

int WP[100'001] = { 0, };

struct Visitor
{
    int node;
    long long dist;
    int passed;

    bool operator<(const Visitor& other) const {
        return dist < other.dist;
    }
};

std::priority_queue<Visitor> visit;
long long dist[100'001][2];

constexpr long long INF = 300'000'000'000;

int main(){
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::cin >> N >> M;

    for(int i = 0; i < M; ++i){
        int u, v, w;
        std::cin >> u >> v >> w;

        edge[u].push_back({ v, w });
        edge[v].push_back({ u, w });
    }

    std::cin >> X >> Z;

    std::cin >> P;

    for(int i = 0; i < P; ++i){
        int Y;
        std::cin >> Y;

        WP[Y] = 1;
    }

    for(int i = 1; i <= N; ++i) dist[i][0] = dist[i][1] = INF;
    
    dist[X][0] = 0;
    visit.push({ X, 0, 0 });

    while(!visit.empty()){
        Visitor v = visit.top();
        visit.pop();

        if(v.dist > dist[v.node][v.passed]) continue;
        if(v.node == Z && v.passed == 1) break;

        for(std::pair<int, long long> next: edge[v.node]){
            long long& next_dist = dist[next.first][v.passed | WP[next.first]];

            if(next_dist > -v.dist + next.second){
                next_dist = -v.dist + next.second;
                visit.push({ next.first, -next_dist, v.passed | WP[next.first],  });
            }
        }
    }

    std::cout << ((dist[Z][1] == INF) ? -1 : dist[Z][1]);

    return 0;
}