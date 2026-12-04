#pragma once

#include <sstream>
#include <string>
#include <vector>

using namespace std;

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
