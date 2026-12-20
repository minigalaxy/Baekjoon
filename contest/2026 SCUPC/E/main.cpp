#include <iostream>

int R, C;

std::string grid[3'000];

int W[3'000][3'000];

int head[3'000][3'000][2];

int get_width(int x1, int y1, int x2, int y2){
    int ret = W[x2][y2];

    if(x1 > 0) ret -= W[x1 - 1][y2];
    if(y1 > 0) ret -= W[x2][y1 - 1];
    if(x1 > 0 && y1 > 0) ret += W[x1 - 1][y1 - 1];

    return ret;
}

bool is_t1(int x, int y, int l){
    int left = y - l;
    int right = y + l;
    int bottom = x + l * 2;
    
    if(bottom >= R) return false;
    
    return ((get_width(x, y, bottom, y)) == l * 2 + 1)
        && (get_width(x + 1, left, bottom, y - 1) == 0)
        && (get_width(x + 1, y + 1, bottom, right) == 0);
}

int N = 0;

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    
    std::cin >> R >> C;

    for(int i = 0; i < R; ++i)
        std::cin >> grid[i];

    for(int i = 0; i < R; ++i)
        for(int j = 0; j < C; ++j)
            W[i][j] = grid[i][j] - '0';
    
    for(int i = 0; i < R; ++i)
        for(int j = 1; j < C; ++j)
            W[i][j] += W[i][j - 1];

    for(int i = 1; i < R; ++i)
        for(int j = 0; j < C; ++j)
            W[i][j] += W[i - 1][j];

    for(int i = 0; i < R; ++i){
        head[i][0][0] = 0;
        for(int j = 1; j < C; ++j){
            if(grid[i][j - 1] == '1') head[i][j][0] = head[i][j - 1][0] + 1;
            else head[i][j][0] = 0;
        }

        head[i][C - 1][1] = 0;
        for(int j = C - 2; j >= 0; --j){
            if(grid[i][j + 1] == '1') head[i][j][1] = head[i][j + 1][1] + 1;
            else head[i][j][1] = 0;
        }

        for(int j = 0; j < C; ++j)
            for(int k = 1; k <= std::min(head[i][j][0], head[i][j][1]); ++k)
                if(is_t1(i, j, k)) ++N;
                else break;
    }

    std::cout << "T~" << N;
    
    return 0;
}