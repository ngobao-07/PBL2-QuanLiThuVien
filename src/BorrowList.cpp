#include "../include/BorrowList.h"
#include <iostream>

BorrowList::BorrowList(){
    head = NULL;
    tail = NULL;
}

node* BorrowList::makeNode(BorrowSlip x){
    node *newNode = new node;
    newNode->data = x;
    newNode->next = NULL;
    return newNode;
}

bool BorrowList::empty(){
    return head == NULL;
}