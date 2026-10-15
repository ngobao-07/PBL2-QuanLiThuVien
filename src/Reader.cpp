#include <iostream>
#include "../include/Reader.h"

using namespace std;

Reader::Reader(){
    id = "";
    name = "";
    birth = "";
    address = "";
    phoneNumber = "";
}

string Reader::getId(){
    return id;
}

string Reader::getName(){
    return name;
}

string Reader::getBirth(){
    return birth;
}

string Reader::getAddress(){
    return address;
}

string Reader::getPhoneNumber(){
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

void Reader::input(){
    cout << "Nhap ma doc gia: "; cin >> id;
    cin.ignore();
    cout << "Nhap ten doc gia: "; getline(cin, name);
    cout << "Nhap ngay sinh: "; getline(cin, birth);
    cout << "Nhap dia chi: "; getline(cin, address);
    cout << "Nhap so dien thoai: "; getline(cin, phoneNumber);
}

void Reader::output(){
    cout << "Ma doc gia: " << id << endl;
    cout << "Ten doc gia: " << name << endl;
    cout << "Ngay sinh: " << birth << endl;
    cout << "Dia chi: " << address << endl;
    cout << "So dien thoai: " << phoneNumber << endl; 
}