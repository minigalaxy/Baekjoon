#include <iostream>

#include <stack>

int N;

std::stack<std::pair<int, int>> assignments;

int score = 0;

int main(){
    std::cin >> N;

    while(N--){
        int Q;
        
        std::cin >> Q;
        
        if(Q == 1){
            int A, T;
            std::cin >> A >> T;
            
            assignments.push({ A, T });
        }

        if(!assignments.empty()){
            if(--assignments.top().second == 0){
                score += assignments.top().first;
                assignments.pop();
            }
        }
    }

    std::cout << score;

    return 0;
}