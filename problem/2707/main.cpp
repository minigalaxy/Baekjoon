#include <iostream>
#include <algorithm>
#include <vector>

inline bool is_num(char c){
    return (std::isdigit(c) || c == '+' || c == '-');
}

void div(std::vector<std::string> &v, std::string s){
    v.push_back("");
    v.back().push_back(s[0]);

    for(int i = 1; i < s.size(); ++i){
        if(!is_num(s[i]) && is_num(s[i])) v.push_back("");
        else if(is_num(s[i]) && !std::isdigit(s[i])) v.push_back("");
        
        v.back().push_back(s[i]);
    }
}

std::string merge(std::vector<std::string> v){
    std::string res;

    for(std::string s: v){
        if(is_num(s[0])){
            std::reverse(s.begin(), s.end());
            
            bool sign = false;

            if(s.back() == '+') s.pop_back();
            else sign = true, s.pop_back();

            while(s.back() == '0' && s.size() > 1) s.pop_back();

            if(sign) s.push_back('-');

            std::reverse(s.begin(), s.end());
        }
        
        res += s;
    }

    return res;
}

int N;

int main(){
    std::cin >> N;
    std::cin.clear();

    while(N--){
        std::string a, b;
        std::getline(std::cin, a, ' ');
        std::getline(std::cin, b, '\n');

        for(int i = 0; i < a.size(); ++i)
            if(std::isalpha(a[i])) a[i] = std::tolower(a[i]);
        for(int i = 0; i < b.size(); ++i)
            if(std::isalpha(b[i])) b[i] = std::tolower(b[i]);

        std::vector<std::string> va, vb;

        div(va, a);
        div(vb, b);

        a = merge(va);
        b = merge(vb);
        
        if(a < b) std::cout << -1 << '\n';
        else if(a > b) std::cout << 1 << '\n';
        else std::cout << 0 << '\n';
    }

    return 0;
}