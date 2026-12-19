#include <iostream>

#include <numeric>
#include <algorithm>
#include <cmath>

#include <vector>

int N, M;

std::vector<std::pair<int, int>> G;

struct Path
{
    int u, v;
    double d;

    Path(int u, int v, double d) : u(u), v(v), d(d) {}

    bool operator<(const Path& other) const {
        return d < other.d;
    };
};

std::vector<Path> P;

double dist(int u, int v){
    return sqrt(pow(G[u].first - G[v].first, 2) + pow(G[u].second - G[v].second, 2));
}

std::vector<int> parent;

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

double res = 0.0;

int main(){
    std::cin >> N >> M;

    G.resize(N + 1);
    for(int i = 1; i <= N; ++i) std::cin >> G[i].first >> G[i].second;

    parent.resize(N + 1);
    std::iota(parent.begin(), parent.end(), 0);

    for(int i = 0; i < M; ++i){
        int u, v;
        std::cin >> u >> v;

        merge_root(u, v);
    }

    for(int i = 1; i <= N - 1; ++i)
        for(int j = i + 1; j <= N; ++j)
            P.push_back(Path(i, j, dist(i, j)));

    std::sort(P.begin(), P.end());

    for(Path p: P)
        if(merge_root(p.u, p.v))
            res += p.d;

    std::cout << std::fixed;
    std::cout.precision(2);

    std::cout << res;

    return 0;
}