#include <iostream>

#include <queue>

int dx[4] = { 1, -1, 0, 0 }, dy[4] = { 0, 0, 1, -1 };

int N, M;

int P[1'000][1'000];

std::queue<std::pair<int, int>> visit;
bool visited[1'000][1'000] = { false, };

int res = 0;

int main(){
    std::cin >> N >> M;

    for(int i = 0; i < N; ++i)
        for(int j = 0; j < M; ++j)
            std::cin >> P[i][j];

    for(int i = 0; i < N; ++i){
        for(int j = 0; j < M; ++j){
            if((P[i][j] == 0) && !visited[i][j]){
                ++res;

                visit.push({ i, j });
                visited[i][j] = true;

                while(!visit.empty()){
                    std::pair<int, int> v = visit.front();
                    visit.pop();

                    for(int d = 0; d < 4; ++d){
                        int nx = (v.first + dx[d] + N) % N, ny = (v.second + dy[d] + M) % M;

                        if(visited[nx][ny]) continue;
                        if(P[nx][ny] == 1) continue;

                        visit.push({ nx, ny });
                        visited[nx][ny] = true;
                    }
                }
            }
        }
    }

    std::cout << res;

    return 0;
}