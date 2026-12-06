#include <iostream>

#include <unordered_map>

#include <algorithm>

int T;

std::string MBTI[16] = { "ISTJ", "ISFJ", "INFJ", "INTJ", "ISTP", "ISFP", "INFP", "INTP", "ESTP", "ESFP", "ENFP", "ENTP", "ESTJ", "ESFJ", "ENFJ", "ENTJ" };

int main(){
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::cin >> T;

    while(T--){
        int N;
        std::cin >> N;

        std::unordered_map<std::string, int> S;
        for(int i = 0; i < N; ++i){
            std::string s;
            std::cin >> s;

            ++S[s];
        }

        int res = 9;

        for(int A = 0; A < 16; ++A){
            if(S[MBTI[A]] > 0){
                --S[MBTI[A]];
                for(int B = 0; B < 16; ++B){
                    if(S[MBTI[B]] > 0){
                        --S[MBTI[B]];
                        for(int C = 0; C < 16; ++C){
                            if(S[MBTI[C]] > 0){
                                int dist = 0;

                                for(int i = 0; i < 4; ++i) dist += (MBTI[A][i] != MBTI[B][i]);
                                for(int i = 0; i < 4; ++i) dist += (MBTI[B][i] != MBTI[C][i]);
                                for(int i = 0; i < 4; ++i) dist += (MBTI[A][i] != MBTI[C][i]);

                                res = std::min(res, dist);
                            }
                        }
                        ++S[MBTI[B]];
                    }
                }
                ++S[MBTI[A]];
            }
            
        }

        

        std::cout << res << '\n';
    }

    return 0;
}