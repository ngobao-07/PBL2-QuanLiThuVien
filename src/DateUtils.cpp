#include "../include/DateUtils.h"

#include <cstddef>
#include <ctime>

using namespace std;

namespace{
    bool isLeapYear(int year){
        return year % 400 == 0 || (year % 4 == 0 && year % 100 != 0);
    }
}

bool isValidDate(const string& date){
    if(date.size() != 10 || date[2] != '-' || date[5] != '-'){
        return false;
    }

    for(size_t i = 0; i < date.size(); ++i){
        if(i != 2 && i != 5 && (date[i] < '0' || date[i] > '9')){
            return false;
        }
    }

    const int day = (date[0] - '0') * 10 + (date[1] - '0');
    const int month = (date[3] - '0') * 10 + (date[4] - '0');
    const int year = (date[6] - '0') * 1000 + (date[7] - '0') * 100 +
        (date[8] - '0') * 10 + (date[9] - '0');

    if(year < 1900 || year > 2100 || month < 1 || month > 12){
        return false;
    }

    int maxDay = 31;
    switch(month){
        case 2:
            maxDay = isLeapYear(year) ? 29 : 28;
            break;
        case 4:
        case 6:
        case 9:
        case 11:
            maxDay = 30;
            break;
        default:
            break;
    }

    return day >= 1 && day <= maxDay;
}

bool isDateBefore(const string& first, const string& second){
    if(!isValidDate(first) || !isValidDate(second)){
        return false;
    }

    const string firstKey = first.substr(6, 4) + first.substr(3, 2) + first.substr(0, 2);
    const string secondKey = second.substr(6, 4) + second.substr(3, 2) + second.substr(0, 2);
    return firstKey < secondKey;
}

bool isDateAfterToday(const string& date){
    if(!isValidDate(date)){
        return false;
    }

    const time_t currentTime = time(nullptr);
    if(currentTime == static_cast<time_t>(-1)){
        return true;
    }
    const tm* currentDate = localtime(&currentTime);
    if(currentDate == nullptr){
        return true;
    }

    const int day = (date[0] - '0') * 10 + (date[1] - '0');
    const int month = (date[3] - '0') * 10 + (date[4] - '0');
    const int year = (date[6] - '0') * 1000 + (date[7] - '0') * 100 +
        (date[8] - '0') * 10 + (date[9] - '0');
    const int currentYear = currentDate->tm_year + 1900;
    const int currentMonth = currentDate->tm_mon + 1;
    const int currentDay = currentDate->tm_mday;

    if(year != currentYear){
        return year > currentYear;
    }
    if(month != currentMonth){
        return month > currentMonth;
    }
    return day > currentDay;
}
