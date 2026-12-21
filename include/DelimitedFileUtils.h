#pragma once

#include <cctype>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

inline bool isWhitespaceOnly(const string& value){
    for(unsigned char character : value){
        if(!isspace(character)){
            return false;
        }
    }
    return true;
}

inline string trimWhitespace(const string& value){
    size_t first = 0;
    while(first < value.size() && isspace(static_cast<unsigned char>(value[first]))){
        ++first;
    }

    size_t last = value.size();
    while(last > first && isspace(static_cast<unsigned char>(value[last - 1]))){
        --last;
    }

    return value.substr(first, last - first);
}

inline void stripUtf8Bom(string& value){
    const string bom("\xEF\xBB\xBF", 3);
    if(value.compare(0, bom.size(), bom) == 0){
        value.erase(0, bom.size());
    }
}

inline vector<string> splitDelimitedLine(const string& line, char delimiter){
    vector<string> fields;
    string field;
    istringstream input(line);

    while(getline(input, field, delimiter)){
        fields.push_back(field);
    }

    if(!line.empty() && line.back() == delimiter){
        fields.emplace_back();
    }

    return fields;
}

inline bool parseInteger(const string& text, int& value){
    istringstream input(text);
    input >> value;
    if(input.fail()){
        return false;
    }

    input >> ws;
    return input.eof();
}
