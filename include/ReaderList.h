#pragma once

#include <string>
#include "Reader.h"

struct ReaderNode{
    Reader data;
    ReaderNode *next;
};

class ReaderList{
    private:
       ReaderNode *head;
       ReaderNode *tail;
    public:
       ReaderList();
       bool empty();
       ReaderNode* makeNode(Reader);
       void addFirst();
       void addLast();
       void addAtPosition(int);
       void removeFirst();
       void removeLast();
       void removeAtPosition(int);
       void searchById();
       void searchByName();
       void sort();
       void display();
       void saveToFile(const std::string& filePath);
       void loadFromFile(const std::string& filePath);
};