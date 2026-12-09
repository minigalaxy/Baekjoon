#include <iostream>

int N;

std::string s;

int main(){
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::cin >> N;
    std::cin.ignore();

    while(N--){
        std::getline(std::cin, s);

        std::string title = s.substr(0, s.find(','));
        int playtime = stoi(s.substr(s.find(',') + 1, s.size() - s.find(',') - 1));

        int year, day, hour, minute;

        minute = playtime % 60;
        playtime /= 60;
        hour = playtime % 24;
        playtime /= 24;
        day = playtime % 365;
        playtime /= 365;
        year = playtime;

        std::cout << title << " - ";

        if(year) std::cout << year << " year(s) ";
        if(day) std::cout << day << " day(s) ";
        if(hour) std::cout << hour << " hour(s) ";
        if(minute) std::cout << minute << " minute(s)";
        std::cout << '\n';
    }

    return 0;
}