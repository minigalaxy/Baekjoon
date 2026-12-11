#include <iostream>

#include <algorithm>

#include <queue>

int F, S, G, U, D;

std::queue<int> visit;
int dist[1'000'001];

int main(){
    std::cin >> F >> S >> G >> U >> D;

    std::fill(dist + 1, dist + F + 1, -1);

    visit.push(S);
    dist[S] = 0;

    while(!visit.empty()){
        int v = visit.front();
        visit.pop();

        if(v == G){
            std::cout << dist[v];

            return 0;
        }

        if(v + U <= F && dist[v + U] == -1){
            visit.push(v + U);
            dist[v + U] = dist[v] + 1;
        }
        if(v - D >= 1 && dist[v - D] == -1){
            visit.push(v - D);
            dist[v - D] = dist[v] + 1;
        }
    }

    std::cout << "use the stairs";

    return 0;
}