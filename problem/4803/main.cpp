#include <iostream>

#include <numeric>

#include <vector>
#include <queue>

int n, m;

int C = 1;

int main(){
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    while(true){
        std::cin >> n >> m;

        if(n == 0 && m == 0) break;

        std::vector<int> edge[501];

        for(int i = 0; i < m; ++i){
            int u, v;
            std::cin >> u >> v;

            edge[u].push_back(v);
            edge[v].push_back(u);
        }

        std::queue<int> visit;
        bool visited[501] = { false, };

        int parent[501];
        std::iota(parent + 1, parent + n + 1, 1);

        int T = 0;

        for(int i = 1; i <= n; ++i){
            if(!visited[i]){
                bool is_tree = true;

                visit.push(i);
                visited[i] = true;

                while(!visit.empty()){
                    int v = visit.front();
                    visit.pop();

                    for(int next: edge[v]){
                        if(next != parent[v]){
                            if(!visited[next]){
                                visit.push(next);
                                visited[next] = true;
                                parent[next] = v;
                            }
                            else is_tree = false;
                        }
                    }
                }

                if(is_tree) ++T;
            }
        }

        std::cout << "Case " << C << ": "; 

        if(T == 0) std::cout << "No trees.";
        else if(T == 1) std::cout << "There is one tree.";
        else std::cout << "A forest of " << T << " trees.";

        std::cout << '\n';

        ++C;
    }

    return 0;
}