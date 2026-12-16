#include <iostream>

#include <algorithm>

int N, M, D;

int grid[15][15];

int enemies = 0;

std::pair<int, int> archer[3];

int res = 0;

int dist(int a, std::pair<int, int> t){
    return abs(archer[a].first - t.first) + abs(archer[a].second - t.second);
}

int simulate(){
    bool eliminated[15][15] = { false, };
    int shot_cnt = 0;
    
    for(int t = 0; t < N; ++t){
        std::pair<int, int> target[3] = {
            { 100, 100 },
            { 100, 100 },
            { 100, 100 }
        };

        for(int a = 0; a < 3; ++a){
            for(int i = 0; i < N - t; ++i){
                for(int j = 0; j < M; ++j){
                    if(grid[i][j] == 1 && !eliminated[i][j] && dist(a, { i, j }) <= D){
                        if(dist(a, { i, j }) < dist(a, target[a]) || (dist(a, { i, j }) == dist(a, target[a]) && j < target[a].second))
                            target[a] = { i, j };
                    }
                }
            }
        }
        for(int a = 0; a < 3; ++a){
            if(target[a].first != 100 && target[a].second != 100 && !eliminated[target[a].first][target[a].second]){
                eliminated[target[a].first][target[a].second] = true;
                ++shot_cnt;
            }
            --archer[a].first;
        }
        
    }
    
    return shot_cnt;
}

int main(){
    std::cin >> N >> M >> D;

    for(int i = 0; i < N; ++i)
        for(int j = 0; j < M; ++j)
            std::cin >> grid[i][j];

    for(int a = 0; a < M - 2; ++a){
        for(int b = a + 1; b < M - 1; ++b){
            for(int c = b + 1; c < M; ++c){
                archer[0] = { N, a };
                archer[1] = { N, b };
                archer[2] = { N, c };

                res = std::max(res, simulate());
            }
        }
    }

    std::cout << res;
}
