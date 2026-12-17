#include <iostream>

int N;

long long C;

long long dp[2][2][2] = { 0, };

int main()
{
	std::ios::sync_with_stdio(false);
 	std::cin.tie(nullptr);

    std::cin >> N;
                	
    std::cin >> C;
                        	
    dp[0][0][0] = C;
    dp[1][0][1] = 1;
    
    for(int i = 1; i < N; ++i){
        std::cin >> C;
                                                    		
        for(int j = 0; j < 2; ++j){
            dp[j][i & 1][0] = std::max(dp[j][1 - (i & 1)][0], dp[j][1 - (i & 1)][1]) + C;
            dp[j][i & 1][1] = dp[j][1 - (i & 1)][0] + 1;
        }
    }
                                                                                                        	
    std::cout << std::max(std::max(dp[0][(N - 1) & 1][0], dp[0][(N - 1) & 1][1]), dp[1][(N - 1) & 1][0]);
                                                                                                                	
    return 0;
}