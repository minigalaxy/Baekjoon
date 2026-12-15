#include <iostream>

int H, W;

bool B[500][500] = { false, };

int res = 0;

int main(){
    std::cin >> H >> W;

    for(int i = 0; i < W; ++i){
        int h;
        std::cin >> h;

        for(int j = 0; j < h; ++j) B[j][i] = true;
    }

    for(int i = 0; i < H; ++i){
        bool is_walled = false;
        int water = 0;

        for(int j = 0; j < W; ++j){
            if(B[i][j]){
                res += water;
                water = 0;
                is_walled = true;
            }
            else if(is_walled) ++water;
        }
    }

    std::cout << res;

    return 0;
}