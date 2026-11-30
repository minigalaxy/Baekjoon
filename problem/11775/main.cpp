#include <iostream>

struct Exp
{
    // a + bx
    long long a, b;

    Exp(long long a, long long b) : a(a), b(b) {}

    Exp operator+(Exp other){
        return Exp(a + other.a, b + other.b);
    }
    Exp operator-(Exp other){
        return Exp(a - other.a, b - other.b);
    }
    Exp operator*(Exp other){
        if(b != 0) return Exp(a * other.a, other.a * b);
        else return Exp(a * other.a, a * other.b);
    }
    Exp operator%(int mod){
        return Exp((a % mod + mod) % mod, (b % mod + mod) % mod);
    }
};

std::string A;

long long P, M;

Exp solve(int &i, bool m, bool q){
    Exp ret(0, 0);

    while(++i < A.size()){
        if(std::isdigit(A[i])){
            ret.a *= 10LL;
            ret.a += A[i] - '0';
            ret.a %= M;
        } else if(A[i] == 'x'){
            ret.b = 1;
        } else if(A[i] == '+'){
            if(m){
                --i;
                return ret % M;
            }
            ret = (ret + solve(i, true, false)) % M;
        } else if(A[i] == '-'){
            if(m){
                --i;
                return ret % M;
            }
            ret = (ret - solve(i, true, false)) % M;
        } else if(A[i] == '*'){
            ret = (ret * solve(i, true, false)) % M;
        } else if(A[i] == '('){
            ret = solve(i, false, true) % M;
        } else if(A[i] == ')'){
            if(!q) --i;
            return ret % M;
        }
    }

    return ret % M;
}

int main(){
    std::cin >> A;
    std::cin >> P >> M;

    int i = -1;

    Exp res = solve(i, false, false);

    int x = 0;

    while(res.a != P){
        ++x;
        res.a += res.b;
        res.a %= M;
    }

    std::cout << x;

    return 0;
}