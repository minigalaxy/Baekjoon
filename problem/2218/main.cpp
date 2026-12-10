#include <iostream>

#include <vector>

#include <algorithm>

int N, A, B;

int score[1'001][1'001] = { 0, };

int marbleA[1'000], marbleB[1'000];

int dp[1'001][1'001] = { 0, };

std::vector<int> tasks;

int main(){
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::cin >> N >> A >> B;

    for(int i = 1; i <= N; ++i){
        for(int j = 1; j <= N; ++j){
            std::cin >> score[i][j];
        }
    }

    for(int i = 0; i < A; ++i) std::cin >> marbleA[i];
    for(int i = 0; i < B; ++i) std::cin >> marbleB[i];

    for(int i = 1; i <= A; ++i){
        for(int j = 1; j <= B; ++j){
            dp[i][j] = std::max(dp[i - 1][j - 1] + score[marbleA[i - 1]][marbleB[j - 1]], std::max(dp[i - 1][j], dp[i][j - 1]));
        }
    }

    int i = A, j = B;

    while(i > 0 || j > 0){
        if(i > 0 && dp[i - 1][j] == dp[i][j]){
            tasks.push_back(1);
            --i;
        } else if(j > 0 && dp[i][j - 1] == dp[i][j]){
            tasks.push_back(2);
            --j;
        } else if(i > 0 && j > 0 && dp[i - 1][j - 1] + score[marbleA[i - 1]][marbleB[j - 1]] == dp[i][j]){
            tasks.push_back(3);
            --i;
            --j;
        }
    }

    std::cout << dp[A][B] << '\n';

    for(int i = tasks.size() - 1; i >= 0; --i) std::cout << tasks[i] << ' ';

    return 0;
}