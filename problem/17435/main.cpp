#include <iostream>

int m;

int f[200'001][19];

int Q;

int main(){
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::cin >> m;

    for(int i = 1; i <= m; ++i) std::cin >> f[i][0];

    for(int j = 0; j < 18; ++j)
        for(int i = 1; i <= m; ++i)
            f[i][j + 1] = f[f[i][j]][j];
    
    std::cin >> Q;

    for(int i = 0; i < Q; ++i){
        int n, x;
        std::cin >> n >> x;

        for(int j = 0; j < 19; ++j)
            if(n & (1 << j)) x = f[x][j];

        std::cout << x << '\n';
    }

    return 0;
}