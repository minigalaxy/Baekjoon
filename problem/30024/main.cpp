#include <iostream>

#include <queue>

int dx[4] = { 1, -1, 0, 0 }, dy[4] = { 0, 0, 1, -1 };

int N, M;

int a[1'000][1'000];

int K;

std::priority_queue<std::pair<int, std::pair<int, int>>> C;

bool visited[1'000][1'000] = { false, };

int main(){
    std::cin >> N >> M;

    for(int i = 0; i < N; ++i)
        for(int j = 0; j < M; ++j){
            std::cin >> a[i][j];

            if((i == 0 || i == N - 1) || (j == 0 || j == M - 1)){
                visited[i][j] = true;
                C.push({ a[i][j], { i, j } });
            }
        }

    std::cin >> K;

    while(K--){
        std::pair<int, int> pos = C.top().second;
        C.pop();

        std::cout << pos.first + 1 << ' ' << pos.second + 1 << '\n';

        for(int d = 0; d < 4; ++d){
            int nx = pos.first + dx[d], ny = pos.second + dy[d];

            if(nx < 0 || nx >= N || ny < 0 || ny >= M) continue;
            if(visited[nx][ny]) continue;

            visited[nx][ny] = true;
            C.push({ a[nx][ny], { nx, ny } });
        }
    }

    return 0;
}