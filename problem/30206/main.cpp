#include <iostream>

#include <queue>
#include <vector>

int N, M;

std::vector<int> edge[200'001];

int car_at_time[200'000] = { 0, };

std::queue<int> visit;
int dist[200'001];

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

    std::fill(dist + 1, dist + N + 1, -1);

    visit.push(1);
    dist[1] = 0;

    while(!visit.empty()){
        int v = visit.front();
        visit.pop();

        ++car_at_time[dist[v]];

        for(int next: edge[v]){
            if(dist[next] == -1){
                visit.push(next);
                dist[next] = dist[v] + 1;
            }
        }
    }

    for(int i = 0; i < N && car_per_time[i] > 0; ++i)
        res = (res * car_at_time[i]) % mod;

    std::cout << res;

    return 0;
}