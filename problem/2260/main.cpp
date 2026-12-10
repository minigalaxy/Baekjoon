#include <iostream>

#include <vector>

#include <algorithm>

struct Point
{
    int x;
    int y;

    Point() : x(0), y(0) {}
    Point(int x, int y) : x(x), y(y) {}

    bool operator<(Point other){
        return (x == other.x) ? y < other.y : x < other.x;
    }

    Point operator+(Point other){
        return Point(x + other.x, y + other.y);
    }
    Point operator-(Point other){
        return Point(x - other.x, y - other.y);
    }
    Point operator*(int n){
        return Point(x * n, y * n);
    }
    bool operator==(Point other){
        return (x == other.x) && (y == other.y);
    }
    bool operator!=(Point other){
        return (x != other.x) || (y != other.y);
    }

    int cross(Point other){
        return x * other.y - y * other.x;
    }
};

int ccw(Point a, Point b, Point c){
    return (a - b).cross(c - b);
}

int N, X, Y;
Point NP;

struct Wall
{
    Point a, b;
    int cost;

    std::vector<std::pair<int, Point>> intersections;

    Wall(Point p1, Point p2, int c) : a(p1), b(p2), cost(c) {}

    Point dir(){
        return b - a;
    }
};

std::vector<Wall> W;

bool is_intersection[100][100];

std::vector<int> convex;

int main(){
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::cin >> N >> X >> Y;
    NP.x = X;
    NP.y = Y;

    for(int i = N; i > 0; --i){
        Point p1, p2;
        int C;
        std::cin >> p1.x >> p1.y >> p2.x >> p2.y >> C;

        if(ccw(p1, NP, p2) == 0){
            --N;

            continue;
        }
        if(ccw(p1, NP, p2) > 0) std::swap(p1, p2);

        W.push_back(Wall(p1, p2, C));
    }

    std::sort(W.begin(), W.end(), [](const Wall &a, const Wall &b){
        return ccw(a.a, NP, b.a) < 0;
    });

    //for(int i = 0; i < N; ++i) std::cout << i << " - (" << W[i].a.x << ',' << W[i].a.y << ") -> (" << W[i].b.x << ',' << W[i].b.y << ") = " << W[i].cost << '\n';

    for(int i = 0; i < N - 1; ++i){
        for(int j = i + 1; j < N; ++j){
            long long ccw1 = 1LL * ccw(W[i].a, W[j].a, W[i].b) * ccw(W[i].a, W[j].b, W[i].b);
            long long ccw2 = 1LL * ccw(W[j].a, W[i].a, W[j].b) * ccw(W[j].a, W[i].b, W[j].b);

            if((W[i].a == W[j].a) || (W[i].a == W[j].b) || (W[i].b == W[j].a) || (W[i].b == W[j].b)) is_intersection[i][j] = true;
            else if(ccw1 == 0 && ccw2 == 0)
                is_intersection[i][j] = ((W[i].a < W[j].a && W[j].b < W[i].b) || (W[j].a < W[i].a && W[i].b < W[j].b));
            else
                is_intersection[i][j] = (ccw1 <= 0 && ccw2 <= 0);

            is_intersection[j][i] = is_intersection[i][j];
        
            //std::cout << i << " - " << j << " = " << is_intersection[i][j] << '\n';
        }
    }

    for(int i = 0; i < N; ++i){
        convex.push_back(i);
        make_wall(1, i + 1, W[i].cost);
        convex.pop_back();
    }

    std::cout << ((res < 10'000 * 100 + 1) ? res : -1);

    return 0;
}