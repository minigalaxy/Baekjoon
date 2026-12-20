#include <iostream>

#include <algorithm>

int N, Q;

bool check[200'001][2] = { false, };

int cur = 0;
int res = 0;

int main() {
    std::cin >> N >> Q;

    for(int i = 0; i < Q; ++i){
        int T, X;
        std::cin >> T >> X;

        if(T == 0){
            if(check[X][0] && check[X][1]) --cur;
            check[X][0] = check[X][1] = false;
        } else {
            if(!check[X][T - 1]){
                check[X][T - 1] = true;
                if(check[X][2 - T]) ++cur;
            }
        }

        res = std::max(res, cur);
    }

    std::cout << res;
    
    return 0;
}