#include <iostream>

#include <queue>

int dx[4] = { 1, -1, 0, 0 }, dy[4] = { 0, 0, 1, -1 };

int R, C;

std::string W[1'000];

bool lighted[1'000][1'000] = { false, };

int HR, HC;

std::string trip;

int main(){
    std::cin >>R >> C;

    for(int i = 0; i < R; ++i)
        std::cin >> W[i];

    std::cin >> HR >> HC;
    
    --HR;
    --HC;

    std::cin >> trip;

    for(char t: trip){
        if(t == 'U') --HR;
        else if(t == 'D') ++HR;
        else if(t == 'L') --HC;
        else if(t == 'R') ++HC;
        else if(t == 'W'){
            std::queue<std::pair<int, int>> visit;

            visit.push({ HR, HC });
            lighted[HR][HC] = true;

            while(!visit.empty()){
                std::pair<int, int> v = visit.front();
                visit.pop();

                for(int d = 0; d < 4; ++d){
                    int nx = v.first + dx[d], ny = v.second + dy[d];

                    if(nx < 0 || nx >= R || ny < 0 || ny >= C) continue;
                    if(W[nx][ny] != W[v.first][v.second]) continue;
                    if(lighted[nx][ny]) continue;

                    visit.push({ nx, ny });
                    lighted[nx][ny] = true;
                }
            }
        }
    }

    lighted[HR][HC] = true;

    for(int d = 0; d < 4; ++d)
        if(0 <= HR + dx[d] && HR + dx[d] < R && 0 <= HC + dy[d] && HC + dy[d] < C) lighted[HR + dx[d]][HC + dy[d]] = true;
    

    for(int i = 0; i < R; ++i){
        for(int j = 0; j < C; ++j)
            std::cout << (lighted[i][j] ? '.' : '#');
        std::cout << '\n';
    }

    return 0;
}