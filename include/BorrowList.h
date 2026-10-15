#pragma once

#include <string>
#include "BorrowSlip.h"
using namespace std;

struct BorrowNode{
    BorrowSlip data;
    BorrowNode* next;
};

class BorrowList{
    private:
       BorrowNode* head;
       BorrowNode* tail;
    public:
       BorrowList();
       bool empty();
       BorrowNode* makeNode(BorrowSlip);
       void addFirst();
       void addLast();
       void addAtPosition(int);
       void removeFirst();
       void removeLast();
       void removeAtPosition(int);
       void removeById();
       void returnBook();
       void searchById();
       void searchByReaderId();
       void searchByBookId();
       void display();
       void saveToFile(const string& filePath);
       void loadFromFile(const string& filePath);
};