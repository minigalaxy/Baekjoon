#include <iostream>

#include <algorithm>

int N, M;

struct Item
{
    int V, C, K; 

    Item(int V, C, K) : V(V), C(C), K(K) {}
};

Item I[100];

int res = 0;

int max_satisfy(int i, int rest){
    
}

int main(){
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    
    std::cin >> N >> M;

    for(int i = 0; i < N; ++i){
        int V, C, K;
        std::cin >> V >> C >> K;

        I[i] = Item(V, C, K);
    }

    std::sort(I, I + N, [](const Item& a, const Item& b){
        return a.C * b.V > b.C * a.V;
    });

    max_satisfy();

    std::cout << res;
    
    return 0;
}