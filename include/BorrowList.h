#include "BorrowSlip.h"

struct node{
    BorrowSlip data;
    node* next;
};

class BorrowList{
    private:
       node* head;
       node* tail;
    public:
       BorrowList();
       bool empty();
       node* makeNode(BorrowSlip);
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