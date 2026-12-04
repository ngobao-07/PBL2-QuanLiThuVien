#pragma once

template <typename T>
struct LinkedListNode{
    T data;
    LinkedListNode* next;

    explicit LinkedListNode(const T& value);
};

template <typename T>
class LinkedList{
protected:
    LinkedListNode<T>* head;
    LinkedListNode<T>* tail;

public:
    LinkedList();

    LinkedList(const LinkedList&) = delete;
    LinkedList& operator=(const LinkedList&) = delete;

    ~LinkedList();

    bool empty() const;
    void insertLast(const T& value);
    bool eraseFirst();
    void clear();

private:
    LinkedListNode<T>* makeNode(const T& value) const;
};
