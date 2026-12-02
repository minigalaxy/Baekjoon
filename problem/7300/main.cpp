#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <numeric>

int t;

int n, m;

int get_axis(int axis[501], int a){
    return (a == axis[a]) ? a : axis[a] = get_axis(axis, axis[a]);
}

void merge_axis(int axis[501], int a, int b){
    int xa = get_axis(axis, a);
    int xb = get_axis(axis, b);

    if(xa <= xb) axis[xb] = xa;
    else axis[xa] = xb;
}

void init_axis(int axis[501], std::vector<int> dir[501], std::vector<int> axis_dir[501]){
    for(int i = 1; i <= n; ++i) get_axis(axis, i);
    
    bool used[501][501] = { false, };

    for(int i = 1; i <= n; ++i){
        for(int j: dir[i]){
            if(!used[axis[i]][axis[j]]){
                axis_dir[axis[i]].push_back(axis[j]);
                used[axis[i]][axis[j]] = true;
            }
        }
    }

    // for(int i = 1; i <= n; ++i){
    //     std::cout << i << '-' << axis[i] << " : ";

    //     for(int j: axis_dir[axis[i]]) std::cout << j << ' ';

    //     std::cout << '\n';
    // }
}

bool possible(std::vector<int> axis_dir[501]){
    std::queue<int> visit;
    bool starting_visited[501] = { false, };
    
    for(int i = 1; i <= n; ++i){
        if(!starting_visited[i]){
            starting_visited[i] = true;

            bool axis_visited[501] = { false, };

            visit.push(i);
            axis_visited[i] = true;

            while(!visit.empty()){
                int cur = visit.front();
                visit.pop();

                for(int next: axis_dir[cur]){
                    if(next == i) return false;
                    if(axis_visited[next]) continue;

                    visit.push(next);
                    axis_visited[next] = true;
                }
            }
        }
    }

    return true;
}

int main(){
    std::cin >> t;

    while(t--){
        std::cin >> n >> m;
        //std::cout << '\n';

        std::vector<int> north[501], east[501];
        std::vector<int> axis_north[501], axis_east[501];
        int vertical[501], horizontal[501];

        for(int i = 1; i <= n; ++i) north[i].clear(), east[i].clear();

        std::iota(vertical + 1, vertical + n + 1, 1);
        std::iota(horizontal + 1, horizontal + n + 1, 1);

        while(m--){
            int i, j;
            std::string rel;

            std::cin >> i >> rel >> j;

            if(rel == "N" || rel == "S") merge_axis(vertical, i, j);
            else if(rel == "E" || rel == "W") merge_axis(horizontal, i, j);

            if(rel.front() == 'N') north[i].push_back(j);
            else if(rel.front() == 'S') north[j].push_back(i);
            if(rel.back() == 'E') east[i].push_back(j);
            else if(rel.back() == 'W') east[j].push_back(i);
        }

        init_axis(horizontal, north, axis_north);
        init_axis(vertical, east, axis_east);

        std::cout << ((possible(axis_north) && possible(axis_east)) ? "POSSIBLE" : "IMPOSSIBLE") << '\n';
    }

    return 0;
}