#include <iostream>
#include <algorithm>

int T;

std::string S, F;

int main(){
    std::cin >> T;

    for(int i = 1; i <= T; ++i){
        std::cin >> S >> F;

        int res = 0;

        for(char s: S){
            int t = 26;

            for(char f: F)
                t = std::min(t, std::min((f - s + 26) % 26, (s - f + 26) % 26));
            
            res += t;
        }

        std::cout << "Case #" << i << ": " << res << '\n';
    }
}