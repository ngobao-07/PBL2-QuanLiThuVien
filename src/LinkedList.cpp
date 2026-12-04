#include "../include/LinkedList.h"

#include "../include/Book.h"
#include "../include/BorrowSlip.h"
#include "../include/Reader.h"

template <typename T>
LinkedListNode<T>::LinkedListNode(const T& value) : data(value), next(nullptr){}

template <typename T>
LinkedList<T>::LinkedList() : head(nullptr), tail(nullptr){}

template <typename T>
LinkedList<T>::~LinkedList(){
    clear();
}

template <typename T>
bool LinkedList<T>::empty() const{
    return head == nullptr;
}

template <typename T>
LinkedListNode<T>* LinkedList<T>::makeNode(const T& value) const{
    return new LinkedListNode<T>(value);
}

template <typename T>
void LinkedList<T>::insertLast(const T& value){
    LinkedListNode<T>* node = makeNode(value);
    if(tail == nullptr){
        head = node;
        tail = node;
        return;
    }

    tail->next = node;
    tail = node;
}

template <typename T>
bool LinkedList<T>::eraseFirst(){
    if(head == nullptr){
        return false;
    }

    LinkedListNode<T>* node = head;
    head = head->next;
    delete node;
    if(head == nullptr){
        tail = nullptr;
    }
    return true;
}

template <typename T>
void LinkedList<T>::clear(){
    while(head != nullptr){
        eraseFirst();
    }
}

template struct LinkedListNode<Book>;
template struct LinkedListNode<BorrowSlip>;
template struct LinkedListNode<Reader>;

template class LinkedList<Book>;
template class LinkedList<BorrowSlip>;
template class LinkedList<Reader>;
