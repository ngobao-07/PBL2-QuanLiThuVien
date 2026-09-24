#include "Reader.h"

struct node{
    Reader data;
    node *next;
};

class ReaderList{
    private:
       node *head;
       node *tail;
    public:
       ReaderList();
       bool empty();
       node* makeNode(Reader);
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
};