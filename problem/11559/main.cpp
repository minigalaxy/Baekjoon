#include <iostream>

#include <queue>

constexpr int dx[4] = { 1, -1, 0, 0 };
constexpr int dy[4] = { 0, 0, 1, -1 };

constexpr int H = 12;
constexpr int W = 6;

std::string F[H];

int chain = 0;

struct Puyo
{
    int x, y;
};

void fall(){
    for(int i = 0; i < W; ++i){
        std::queue<int> bottom;

        for(int j = H - 1; j >= 0; --j){
            if(F[j][i] == '.') bottom.push(j);
            else if(!bottom.empty()) {
                F[bottom.front()][i] = F[j][i];
                F[j][i] = '.';
                bottom.pop();
                bottom.push(j);
            }
        }
    }
}

bool boom(){
    bool is_boomed = false;

    std::queue<Puyo> visit;
    int g = 0;
    int group[H][W] = { 0, };
    int cnt[H * W + 1] = { 0, };

    for(int i = 0; i < H; ++i){
        for(int j = 0; j < W; ++j){
            if(group[i][j] == 0 && F[i][j] != '.'){
                ++g;
                visit.push({ i, j });
                group[i][j] = g;
                ++cnt[g];

                while(!visit.empty()){
                    Puyo v = visit.front();
                    visit.pop();

                    for(int d = 0; d < 4; ++d){
                        int nx = v.x + dx[d];
                        int ny = v.y + dy[d];

                        if(nx < 0 || nx >= H || ny < 0 || ny >= W) continue;
                        if(F[v.x][v.y] != F[nx][ny]) continue;
                        if(group[nx][ny] > 0) continue;

                        visit.push({ nx, ny });
                        group[nx][ny] = g;
                        ++cnt[g];
                    }
                }
            }
        }
    }

    for(int i = 0; i < H; ++i){
        for(int j = 0; j < W; ++j){
            if(cnt[group[i][j]] >= 4){
                is_boomed = true;

                F[i][j] = '.';
            }
        }
    }

    fall();

    return is_boomed;
}

int main(){
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    for(int i = 0; i < H; ++i) std::cin >> F[i];

    while(boom()) ++chain;

    std::cout << chain;

    return 0;
}