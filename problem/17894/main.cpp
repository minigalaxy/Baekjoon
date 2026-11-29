#include <iostream>

constexpr int dx[4] = { 1, -1, 0, 0 };
constexpr int dy[4] = { 0, 0, 1, -1 };

int n, m;

std::string grid[100];

int main(){
    std::cin >> n >> m;

    for(int i = 0; i < n; ++i) std::cin >> grid[i];

    for(int i = 0; i < n; ++i){
        for(int j = 0; j < m; ++j){
            if(grid[i][j] == '.'){
                bool adj = false;

                for(int d = 0; d < 4; ++d){
                    int nx = i + dx[d], ny = j + dy[d];

                    if(nx < 0 || nx >= n || ny < 0 || ny >= m) continue;
                    if(grid[nx][ny] == 'E') adj = true;
                }

                if(!adj) grid[i][j] = 'E';
            }
        }
    }

    for(int i = 0; i < n; ++i) std::cout << grid[i] << '\n';

    return 0;
}