#include <iostream>

#include <algorithm>

#include <queue>

int dx[4] = { 1, -1, 0, 0 }, dy[4] = { 0, 0, 1, -1 };

int n, m;

int P[500][500];

std::queue<std::pair<int, int>> visit;
bool visited[500][500] = { false, };

int res = 0;

int extent[250'000] = { 0, };

int main(){
    std::cin >> n >> m;

    for(int i = 0; i < n; ++i)
        for(int j = 0; j < m; ++j)
            std::cin >> P[i][j];

    for(int i = 0; i < n; ++i){
        for(int j = 0; j < m; ++j){
            if(!visited[i][j] && P[i][j] == 1){
                visit.push({ i, j });
                visited[i][j] = true;

                while(!visit.empty()){
                    std::pair<int, int> v = visit.front();
                    visit.pop();

                    ++extent[res];

                    for(int d = 0; d < 4; ++d){
                        int nx = v.first + dx[d], ny = v.second + dy[d];

                        if(nx < 0 || nx >= n || ny < 0 || ny >= m) continue;
                        if(visited[nx][ny]) continue;
                        if(P[nx][ny] == 0) continue;

                        visit.push({ nx, ny });
                        visited[nx][ny] = true;
                    }
                }

                ++res;
            }
        }
    }

    std::cout << res << '\n' << *std::max_element(extent, extent + res);

    return 0;
}