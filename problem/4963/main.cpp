#include <iostream>

#include <queue>

int dx[8] = { 1, 1, 1, -1, -1, -1, 0, 0 }, dy[8] = { 1, 0, -1, 1, 0, -1, 1, -1 };

int main(){
    while(true){
        int w, h;
        std::cin >> w >> h;

        if(w == 0 && h == 0) break;

        int res = 0;

        int M[50][50];

        for(int i = 0; i < h; ++i)
            for(int j = 0; j < w; ++j)
                std::cin >> M[i][j];

        bool visited[50][50] = { false, };

        for(int i = 0; i < h; ++i){
            for(int j = 0; j < w; ++j){
                if(!visited[i][j] && M[i][j] == 1){
                    ++res;

                    std::queue<std::pair<int, int>> visit;
                    visit.push({ i, j });
                    visited[i][j] = true;

                    while(!visit.empty()){
                        std::pair<int, int> v = visit.front();
                        visit.pop();

                        for(int d = 0; d < 8; ++d){
                            int nx = v.first + dx[d], ny = v.second + dy[d];

                            if(nx < 0 || nx >= h || ny < 0 || ny >= w) continue;
                            if(visited[nx][ny]) continue;
                            if(M[nx][ny] == 0) continue;

                            visit.push({ nx, ny });
                            visited[nx][ny] = true;
                        }
                    }
                }
            }
        }

        std::cout << res << '\n';
    }

    return 0;
}