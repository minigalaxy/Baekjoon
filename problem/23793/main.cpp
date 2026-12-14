#include <iostream>

#include <vector>
#include <queue>

constexpr long long INF = 1'000'000'000 + 1;

int N, M;

std::vector<std::pair<int, int>> edge[100'001];

int X, Y, Z;

long long res1, res2, res3;

long long shortest_without(int start, int end, int ex){
    std::priority_queue<std::pair<long long, int>, std::vector<std::pair<long long, int>>, std::greater<std::pair<long long, int>>> visit;
    long long dist[100'001];
    
    std::fill(dist + 1, dist + N + 1, INF);

    dist[start] = 0;
    visit.push({ 0, start });

    while(!visit.empty()){
        std::pair<long long, int> v = visit.top();
        visit.pop();

        if(v.first > dist[v.second]) continue;
        if(v.second == end) break;

        for(std::pair<int, int> next: edge[v.second]){
            if(dist[next.first] > v.first + next.second && next.first != ex){
                dist[next.first] = v.first + next.second;
                visit.push({ dist[next.first], next.first });
            }
        }
    }

    return dist[end];
}

int main(){
    std::cin >> N >> M;

    for(int i = 0; i < M; ++i){
        int u, v, w;
        std::cin >> u >> v >> w;

        edge[u].push_back({ v, w });
    }

    std::cin >> X >> Y >> Z;

    res1 = shortest_without(X, Y, 0);
    res2 = shortest_without(Y, Z, 0);
    res3 = shortest_without(X, Z, Y);

    std::cout << ((res1 == INF || res2 == INF) ? -1 : res1 + res2) << ' ' << ((res3 == INF) ? -1 : res3);

    return 0;
}