#pragma once

#include <cctype>
#include <string>

using namespace std;

inline string normalizeIdentifier(const string& value){
    string normalized = value;
    for(char& character : normalized){
        character = static_cast<char>(tolower(static_cast<unsigned char>(character)));
    }
    return normalized;
}
