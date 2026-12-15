#include <iostream>

#include <queue>

int dx[4] = { 1, -1, 0, 0 }, dy[4] = { 0, 0, 1, -1 };

int N, M, K;

std::string Map[1'000];

struct Destroyer
{
    int x, y, dest;
};

std::queue<Destroyer> visit;

int dist[1'000][1'000][11];

constexpr int INF = 1'000'000 + 1;

int res = INF;

int main(){
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::cin >> N >> M >> K;

    for(int i = 0; i < N; ++i)
        std::cin >> Map[i];

    for(int i = 0; i < N; ++i)
        for(int j = 0; j < M; ++j)
            for(int k = 0; k <= K; ++k)
                dist[i][j][k] = INF;
    
    visit.push({ 0, 0, 0 });
    dist[0][0][0] = 1;

    while(!visit.empty()){
        Destroyer v = visit.front();
        visit.pop();

        for(int d = 0; d < 4; ++d){
            int nx = v.x + dx[d], ny = v.y + dy[d];
            if(nx < 0 || nx >= N || ny < 0 || ny >= M) continue;

            int nd = v.dest + Map[nx][ny] - '0';
            if(nd > K || dist[nx][ny][nd] <= dist[v.x][v.y][v.dest] + 1) continue;

            visit.push({ nx, ny, nd });
            dist[nx][ny][nd] = dist[v.x][v.y][v.dest] + 1;
        }
    }

    for(int i = 0; i <= K; ++i)
        res = std::min(res, dist[N - 1][M - 1][i]);
    
    std::cout << ((res == INF) ? -1 : res);
    
    return 0;
}