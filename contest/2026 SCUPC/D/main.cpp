#include <iostream>

std::string word[3] = {
    "ah yeah?",
    "umm...",
    "anyo anyo anyo?"
};
long long len[40] = {
    8,
    6,
    15,
};
long long cnt[40] = { 0, };

char C;
int K;

long long d(int N, long long pass){
    if(pass <= 0) return 0LL;
    if(pass > cnt[N]) return len[N];
    if(N < 3){
        int ret = -1;
        while(pass--) ret = word[N].find(C, ret + 1);
        return ret + 1;
    }
    
    return d(N - 1, pass) + d(N - 2, pass - cnt[N - 1]) + d(N - 3, pass - cnt[N - 1] - cnt[N - 2]);
}

long long res;

int main() {
    std::cin >> C >> K;
    
    for(int i = 0; i < 3; ++i)
        for(char c: word[i])
            if(c == C) ++cnt[i];

    for(int i = 3; i < 40; ++i){
        len[i] = len[i - 1] + len[i - 2] + len[i - 3];
        cnt[i] = cnt[i - 1] + cnt[i - 2] + cnt[i - 3];
    }

    res = d(39, K);

    std::cout << ((res == len[39]) ? -1 : res);
    
    return 0;
}