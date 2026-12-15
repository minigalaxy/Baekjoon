#include <iostream>

#include <vector>

int dr[8] = { 0, -1, -1, -1, 0, 1, 1, 1 }, dc[8] = { -1, -1, 0, 1, 1, 1, 0, -1 };

int N, M;

int A[50][50];

std::vector<std::pair<int, int>> clouds;

int res = 0;

int main(){
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::cin >> N >> M;

    for(int i = 0; i < N; ++i)
        for(int j = 0; j < N; ++j)
            std::cin >> A[i][j];

    clouds.push_back({ N - 1, 0 });
    clouds.push_back({ N - 1, 1 });
    clouds.push_back({ N - 2, 0 });
    clouds.push_back({ N - 2, 1 });

    while(M--){
        int d, s;
        std::cin >> d >> s;

        for(int i = 0; i < clouds.size(); ++i){
            clouds[i].first = ((clouds[i].first + dr[d - 1] * s) % N + N) % N;
            clouds[i].second = ((clouds[i].second + dc[d - 1] * s) % N + N) % N;

            ++A[clouds[i].first][clouds[i].second];
        }

        for(int i = 0; i < clouds.size(); ++i){
            for(int d2 = 1; d2 < 8; d2 += 2){
                int nr = clouds[i].first + dr[d2], nc = clouds[i].second + dc[d2];

                if(0 <= nr && nr < N && 0 <= nc && nc < N && A[nr][nc] > 0)
                    ++A[clouds[i].first][clouds[i].second];
            }
        }

        bool existed[50][50] = { false, };

        for(int i = 0; i < clouds.size(); ++i)
            existed[clouds[i].first][clouds[i].second] = true;

        clouds.clear();

        for(int i = 0; i < N; ++i)
            for(int j = 0; j < N; ++j)
                if(!existed[i][j] && A[i][j] >= 2){
                    clouds.push_back({ i, j });
                    A[i][j] -= 2;
                }
    }

    for(int i = 0; i < N; ++i)
        for(int j = 0; j < N; ++j)
            res += A[i][j];

    std::cout << res;

    return 0;
}