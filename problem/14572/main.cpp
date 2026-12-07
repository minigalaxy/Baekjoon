#include <iostream>

#include <algorithm>

int N, K, D;

struct Student
{
    int M;
    int d;
    int A = 0;
};

Student S[100'000];

int main(){
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::cin >> N >> K >> D;

    for(int i = 0; i < N; ++i){
        std::cin >> S[i].M >> S[i].d;

        for(int j = 0; j < S[i].M; ++j){
            int A;
            std::cin >> A;

            S[i].A |= (1 << (A - 1));
        }
    }
    
    std::sort(S, S + N, [](const Student &a, const Student &b){
        return a.d < b.d;
    });

    int uni = 0;
    int cnt[30] = { 0, };
    int res = 0;

    auto add = [&](int idx){
        for(int i = 0; i < K; ++i){
            if(S[idx].A & (1 << i)){
                if(++cnt[i] == 1) ++uni;
            }
        }
    };
    auto remove = [&](int idx){
        for(int i = 0; i < K; ++i){
            if(S[idx].A & (1 << i)){
                if(--cnt[i] == 0) --uni;
            }
        }
    };

    int l = 0;

    for(int r = 0; r < N; ++r){
        add(r);

        while(S[r].d - S[l].d > D) remove(l++);

        int n = r - l + 1;
        int inter = 0;

        for(int i = 0; i < K; ++i)
            if(cnt[i] == n) ++inter;

        res = std::max(res, (uni - inter) * n);
    }

    std::cout << res;

    return 0;
}