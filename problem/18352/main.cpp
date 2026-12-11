#include <iostream>

#include <algorithm>

#include <vector>
#include <queue>

int N, M, K, X;

std::vector<int> edge[300'001];

std::queue<int> visit;
int dist[300'001];

std::vector<int> res;

int main(){
    std::cin >> N >> M >> K >> X;

    for(int i = 0; i < M; ++i){
        int A, B;
        std::cin >> A >> B;

        edge[A].push_back(B);
    }

    std::fill(dist + 1, dist + N + 1, -1);

    visit.push(X);
    dist[X] = 0;

    while(!visit.empty()){
        int v = visit.front();
        visit.pop();

        if(dist[v] == K){
            res.push_back(v);

            continue;
        }

        for(int next: edge[v]){
            if(dist[next] == -1){
                visit.push(next);
                dist[next] = dist[v] + 1;
            }
        }
    }

    std::sort(res.begin(), res.end());

    if(!res.empty())
        for(int i = 0; i < res.size(); ++i) std::cout << res[i] << '\n';
    else std::cout << -1;

    return 0;
}