#include <iostream>
#include <vector>
#include <queue>

int t;

int n, m;

bool is_loop(std::vector<int> v[501]){
    std::queue<int> visit;
    bool visited[501] = { false, };

    bool res = true;

    for(int i = 1; i <= n; ++i){
        if(!visited[i]){
            visit.push(i);

            while(!visit.empty() && res){
                int cur = visit.front();
                visit.pop();

                for(int next: v[cur]){
                    if(visited[next]) return false;

                    visit.push(next);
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

        std::vector<int> east[501], north[501];

        while(m--){
            int i, j;
            std::string rel;

            std::cin >> i >> rel >> j;

            if(rel == "N") north[i].push_back(j);
            else if(rel == "E") east[i].push_back(i);
            else if(rel == "S") north[j].push_back(i);
            else if(rel == "W") east[j].push_back(i);
            else if(rel == "NE") north[i].push_back(j), east[i].push_back(i);
            else if(rel == "NW") north[i].push_back(j), east[j].push_back(i);
            else if(rel == "SE") north[j].push_back(i), east[i].push_back(i);
            else if(rel == "SW") north[j].push_back(i), east[j].push_back(i);
        }

        std::cout << ((is_loop(east) && is_loop(north)) ? "POSSIBLE" : "IMPOSSIBLE") << '\n';
    }

    return 0;
}