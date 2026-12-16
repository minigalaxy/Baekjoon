#include <iostream>

#include <queue>

int dr[8] = { -1, -1, 0, 1, 1, 1, 0, -1 }, dc[8] = { 0, -1, -1, -1, 0, 1, 1, 1 };

int H, W;

std::string TM[500];

int T[2];

struct Boat
{
    int r, c;
    int fuel;

    bool operator<(const Boat& other) const {
        return fuel < other.fuel;
    }
};

std::queue<Boat> visit;
int fuel[500][500];

const int INF = 250'000;

int main(){
    std::cin >> H >> W;

    for(int i = 0; i < H; ++i)
        std::cin >> TM[i];

    for(int i = 0; i < H; ++i)
        for(int j = 0; j < W; ++j)
            fuel[i][j] = INF;
    
    for(int i = 0; i < H; ++i)
        for(int j = 0; j < W; ++j)
            if(TM[i][j] == 'K'){
                fuel[i][j] = 0;
                visit.push({ i, j, 0 });
            } else if(TM[i][j] == '*'){
                T[0] = i;
                T[1] = j;
            }

    while(!visit.empty()){
        Boat v = visit.front();
        visit.pop();

        if(v.fuel > fuel[v.r][v.c]) continue;

        for(int d = 0; d < 8; ++d){
            int nr = v.r + dr[d], nc = v.c + dc[d];
            
            if(nr < 0 || nr >= H || nc < 0 || nc >= W) continue;
            if(TM[nr][nc] == '#') continue;

            int next_fuel = ((d >= 5) ? v.fuel : v.fuel + 1);

            if(fuel[nr][nc] > next_fuel){
                fuel[nr][nc] = next_fuel;
                visit.push({ nr, nc, next_fuel });
            }
        }
    }

    std::cout << ((fuel[T[0]][T[1]] == INF) ? -1 : fuel[T[0]][T[1]]);

    return 0;
}