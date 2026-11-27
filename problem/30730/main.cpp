#include <iostream>
#include <unordered_map>

int n;

int a[1'000'001];
long long sum[1'000'001] = { 0LL, };

int res[2] = { 1, 1 };

std::unordered_map<int, int> left;

long long get_sum(int l, int r){
    return sum[r] - sum[l - 1];
}

int main(){
    std::cin >> n;

    for(int i = 1; i <= n; ++i){
        std::cin >> a[i];

        sum[i] = a[i] + sum[i - 1];
    }

    for(int i = n; i >= 1; --i) left[a[i]] = i;
    for(int i = 1; i <= n; ++i)
        if(i >= left[a[i]]){
            if(get_sum(left[a[i]], i) <= 0) left[a[i]] = i;
            else if(get_sum(left[a[i]], i) > get_sum(res[0], res[1]))
                res[0] = left[a[i]], res[1] = i;
        }

    std::cout << get_sum(res[0], res[1]) << '\n';
    std::cout << res[0] << ' ' << res[1];

    return 0;
}