#pragma once
#include "Book.h"

struct node{
    Book data;
    node *next;
};

class BookList{
    private:
       node *head;
       node *tail;
    public:
       BookList();
       bool empty();
       node *makeNode(Book);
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
