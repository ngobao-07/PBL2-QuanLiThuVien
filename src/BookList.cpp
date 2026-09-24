#include "../include/BookList.h"
#include <iostream>

BookList::BookList(){
    head = NULL;
    tail = NULL;
}

node* BookList::makeNode(Book x){
    node *newNode = new node;
    newNode->data = x;
    newNode->next = NULL;
    return newNode;
}

bool BookList::empty(){
    return head == NULL;
}

void BookList::display(){
    if(empty()){
        cout << "Danh sach rong!\n";
        return;
    }
    node *temp = head;
    while(temp != NULL){
        temp->data.output();
        temp = temp->next;
    }
}