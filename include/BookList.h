#pragma once
#include "Book.h"

struct BookNode{
    Book data;
    BookNode *next;
};

class BookList{
    private:
       BookNode *head;
       BookNode *tail;
    public:
       BookList();
       bool empty();
       BookNode* makeNode(Book);
       void display();
       void addFirst();
       void addLast();
       void addAtPosition(int);
       void removeFirst();
       void removeLast();
       void removeAtPosition(int);
       void updateBook();
       void searchByID();
       void searchByTitle();
       void seachByAuthor();
       void sortBooks();
};
