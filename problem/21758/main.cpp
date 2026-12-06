#include <iostream>

int N;

int H[100'000];

int sum[100'001] = { 0, };

int main(){
    std::cin >> N;

    for(int i = 0; i < N; ++i){
        std::cin >> H[i];

        sum[i + 1] = sum[i] + H[i];
    }

    int res = 0;

    for(int i = 2; i < N; ++i)
        res = std::max(res, std::max(sum[N - 1] + sum[i - 1] * 2 - sum[i], sum[N] * 2 - sum[i] * 2 + sum[i - 1] - sum[1]));
    for(int i = 2; i < N; ++i)
        res = std::max(res, sum[N - 1] - sum[1] + sum[i] - sum[i - 1]);

    std::cout << res;

    return 0;
}