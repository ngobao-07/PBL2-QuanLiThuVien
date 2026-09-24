#include <iostream>
#include "../include/ReaderList.h"

ReaderList::ReaderList(){
    head = NULL;
    tail = NULL;
}

node* ReaderList::makeNode(Reader x){
    node *newNode = new node;
    newNode->data = x;
    newNode->next = NULL;
    return newNode;
}

bool ReaderList::empty(){
    return head == NULL;
}