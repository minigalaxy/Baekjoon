#include <iostream>

#include <algorithm>
#include <numeric>

#include <vector>

int N;

int W;

struct Path
{
    int u, v, c;

    Path(int u, int v, int c) : u(u), v(v), c(c) {}

    bool operator<(const Path& other) const {
        return c < other.c;
    };
};

std::vector<Path> edge;

int parent[301];

int find_root(int a){
    return (a == parent[a]) ? a : parent[a] = find_root(parent[a]);
}

bool merge_root(int a, int b){
    int ra = find_root(a);
    int rb = find_root(b);

    if(ra == rb) return false;

    parent[rb] = ra;

    return true;
}

int res = 0;

int main(){
    std::cin >> N;

    std::iota(parent, parent + N + 1, 0);

    for(int i = 1; i <= N; ++i){
        std::cin >> W;

        edge.push_back(Path(0, i, W));
    }
        

    for(int i = 1; i <= N; ++i)
        for(int j = 1; j <= N; ++j){
            int P;
            std::cin >> P;

            if(i < j)
                edge.push_back(Path(i, j, P));
        }

    std::sort(edge.begin(), edge.end());

    for(Path p: edge)
        if(merge_root(p.u, p.v))
            res += p.c;

    std::cout << res;

    return 0;
}