#include "BorrowSlip.h"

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
       void searchById();
       void searchByReaderId();
       void searchByBookId();
       void display();
};