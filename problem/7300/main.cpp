#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

int t;

int n, m;

int dir[501][501][2];

int main(){
    std::cin >> t;

    while(t--){
        std::fill(&dir[0][0][0], &dir[500][500][2], 2);

        std::cin >> n >> m;

        for(int i = 1; i <= n; ++i) dir[i][i][0] = dir[i][i][1] = 0;

        while(m--){
            int i, j;
            std::string rel;

            std::cin >> i >> rel >> j;

            if(rel == "N" || rel == "S") dir[i][j][1] = dir[j][i][1] = 0;
            else if(rel == "E" || rel == "W") dir[i][j][0] = dir[j][i][0] = 0;

            if(rel.front() == 'N') dir[i][j][0] = 1, dir[j][i][0] = -1;
            else if(rel.front() == 'S') dir[i][j][0] = -1, dir[j][i][0] = 1;
            if(rel.back() == 'E') dir[i][j][1] = 1, dir[j][i][1] = -1;
            else if(rel.back() == 'W') dir[i][j][1] = -1, dir[j][i][1] = 1;
        }

        for(int k = 1; k <= n; ++k){
            for(int i = 1; i <= n; ++i){
                for(int j = 1; j <= n; ++j){
                    for(int d = 0; d < 2; ++d){
                        int t = 2;
                        if(dir[i][k][d] == dir[k][j][d]) t = dir[i][k][d];
                        else if()
                    }
                }
            }
        }
    }

    return 0;
}