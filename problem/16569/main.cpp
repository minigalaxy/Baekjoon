#include <iostream>

#include <algorithm>

#include <queue>

int dx[4] = { 1, -1, 0, 0 }, dy[4] = { 0, 0, 1, -1 };

int M, N, V;

int X, Y;

int h[100][100];

struct Lava
{
    int x, y, t;

    Lava(int x, int y, int t) : x(x), y(y), t(t) {}
};
std::queue<Lava> L;
int safe[100][100];
bool volcano[100][100];

std::queue<std::pair<int, int>> visit;
bool visited[100][100];

int highest = -1;
int highest_time = 0;

int main(){
    std::cin >> M >> N >> V;

    for(int i = 0; i < M; ++i)
        for(int j = 0; j < N; ++j){
            safe[i][j] = 10'000 + 1;
            volcano[i][j] = false;
            visited[i][j] = false;
        }

    std::cin >> X >> Y;
    visit.push({ X - 1, Y - 1 });
    visited[X - 1][Y - 1] = true;

    for(int i = 0; i < M; ++i)
        for(int j = 0; j < N; ++j)
            std::cin >> h[i][j];

    for(int i = 0; i < V; ++i){
        int x, y, t;
        std::cin >> x >> y >> t;

        L.push(Lava(x - 1, y - 1, t));
        safe[x - 1][y - 1] = t;
        volcano[x - 1][y - 1] = true;
    }

    while(!L.empty()){
        Lava l = L.front();
        L.pop();

        for(int d = 0; d < 4; ++d){
            int nx = l.x + dx[d], ny = l.y + dy[d];

            if(nx < 0 || nx >= M || ny < 0 || ny >= N) continue;
            if(l.t + 1 >= safe[nx][ny]) continue;

            L.push(Lava(nx, ny, l.t + 1));
            safe[nx][ny] = l.t + 1;
        }
    }

    int time = 0;

    while(!visit.empty()){
        ++time;

        for(int i = visit.size(); i > 0; --i){
            std::pair<int, int> v = visit.front();
            visit.pop();

            if(h[v.first][v.second] > highest){
                highest = h[v.first][v.second];
                highest_time = time - 1;
            }

            for(int d = 0; d < 4; ++d){
                int nx = v.first + dx[d], ny = v.second + dy[d];

                if(nx < 0 || nx >= M || ny < 0 || ny >= N) continue;
                if(visited[nx][ny]) continue;
                if(volcano[nx][ny]) continue;
                if(safe[nx][ny] <= time) continue;

                visit.push({ nx, ny });
                visited[nx][ny] = true;
            }
        }
    }

    std::cout << highest << ' ' << highest_time;

    return 0;
}