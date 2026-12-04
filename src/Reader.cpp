#include "../include/Reader.h"

using namespace std;

Reader::Reader(){
    id = "";
    name = "";
    birth = "";
    address = "";
    phoneNumber = "";
}

string Reader::getId() const{
    return id;
}

string Reader::getName() const{
    return name;
}

string Reader::getBirth() const{
    return birth;
}

string Reader::getAddress() const{
    return address;
}

string Reader::getPhoneNumber() const{
    return phoneNumber;
}

void Reader::setId(const string& value){
    id = value;
}

void Reader::setName(const string& value){
    name = value;
}

void Reader::setBirth(const string& value){
    birth = value;
}

void Reader::setAddress(const string& value){
    address = value;
}

void Reader::setPhoneNumber(const string& value){
    phoneNumber = value;
}
