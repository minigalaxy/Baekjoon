#include <iostream>

int ccw(int x1, int y1, int x2, int y2, int x3, int y3){
    return (x1 - x2) * (y3 - y2) - (y1 - y2) * (x3 - x2);
}

int N, X, Y;

struct Wall
{
    std::pair<int, int> a, b;
    int cost;

    Wall(int x1, int y1, int x2, int y2, int c) : a({ x1, y1 }), b({ x2, y2 }), cost(c) {}

    bool is_intersection(Wall other){
        if()
    }
};

Wall W[100];

int main(){
    std::cin >> N >> X >> Y;

    for(int i = 0; i < )

    return 0;
}