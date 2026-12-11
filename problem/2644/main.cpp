#include <iostream>

#include <vector>

int n;

int a, b;

int m;

std::vector<int> edge[101];

int find_family(int p, int c){
    if(c == b) return 0;

    for(int next: edge[c]){
        if(next != p){
            int ret = find_family(c, next);

            if(ret != -1) return ret + 1;
        }
    }

    return -1;
}

int main(){
    std::cin >> n;

    std::cin >> a >> b;

    std::cin >> m;

    for(int i = 0; i < m; ++i){
        int x, y;
        std::cin >> x >> y;

        edge[x].push_back(y);
        edge[y].push_back(x);
    }

    std::cout << find_family(a, a);

    return 0;
}