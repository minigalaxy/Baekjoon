#include <iostream>

#include <vector>
#include <queue>

const int dx[4] = { 1, -1, 0, 0 };
const int dy[4] = { 0, 0, 1, -1 };

int R, C;

std::string cave[100];

int N;

struct Cluster
{
    int x, y;

    std::vector<std::pair<int, int>> minerals;

    Cluster(int x, int y) : x(x), y(y) {};
};

void fall(Cluster cluster){
    for(std::pair<int, int> m: cluster.minerals)
        cave[cluster.x + m.first][cluster.y + m.second] = '.';
    
    while(cluster.x < R - 1){
        bool can_fall = true;

        for(std::pair<int, int> m: cluster.minerals){
            if(cave[cluster.x + m.first + 1][cluster.y + m.second] == 'x'){
                can_fall = false;
                break;
            }
        }

        if(!can_fall) break;

        ++cluster.x;
    }

    for(std::pair<int, int> m: cluster.minerals)
        cave[cluster.x + m.first][cluster.y + m.second] = 'x';
}

int main(){
    std::cin >> R >> C;

    for(int i = 0; i < R; ++i) std::cin >> cave[i];

    std::cin >> N;

    for(int n = 0; n < N; ++n){
        int h;
        std::cin >> h;

        h = R - h;
        
        if((n & 1) == 0){
            for(int i = 0; i < C; ++i)
                if(cave[h][i] == 'x'){
                    cave[h][i] = '.';
                    break;
                }
        } else {
            for(int i = C - 1; i >= 0; --i)
                if(cave[h][i] == 'x'){
                    cave[h][i] = '.';
                    break;
                }
        }

        std::vector<Cluster> clusters;

        std::queue<std::pair<int, int>> visit;
        bool is_visited[100][100] = { false, };

        for(int i = R - 1; i >= 0; --i){
            for(int j = 0; j < C; ++j){
                if(cave[i][j] == 'x' && !is_visited[i][j]){
                    visit.push({ i, j });
                    is_visited[i][j] = true;

                    Cluster c = Cluster(i, j);

                    while(!visit.empty()){
                        std::pair<int, int> v = visit.front();
                        visit.pop();

                        c.minerals.push_back({ v.first - i, v.second - j });

                        for(int d = 0; d < 4; ++d){
                            int nx = v.first + dx[d];
                            int ny = v.second + dy[d];

                            if(nx < 0 || nx >= R || ny < 0 || ny >= C) continue;
                            if(cave[nx][ny] == '.') continue;
                            if(is_visited[nx][ny]) continue;

                            visit.push({ nx, ny });
                            is_visited[nx][ny] = true;
                        }
                    }

                    clusters.push_back(c);
                }
            }
        }

        for(Cluster c: clusters) fall(c);
    }

    for(int i = 0; i < R; ++i)
        std::cout << cave[i] << '\n';

    return 0;
}