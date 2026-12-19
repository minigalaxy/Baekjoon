#include <iostream>

#include <algorithm>

int N;

int A[100'000];
int B[100'000];

int C[100'001];

int lcs[100'001] = { -1, };
int L = 0;

int main(){
    std::cin >> N;

    for(int i = 0; i < N; ++i) std::cin >> A[i];
    for(int i = 0; i < N; ++i) std::cin >> B[i];

    for(int i = 0; i < N; ++i) C[B[i]] = i;

    for(int i = 0; i < N; ++i){
        if(C[A[i]] > lcs[L])
            lcs[++L] = C[A[i]];
        else 
            *std::upper_bound(lcs, lcs + L + 1, C[A[i]]) = C[A[i]];
    }

    std::cout << L;

    return 0;
}