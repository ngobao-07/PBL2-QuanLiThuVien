#include "../include/BorrowList.h"
#include <iostream>

using namespace std;

BorrowList::BorrowList(){
    head = NULL;
    tail = NULL;
}

bool BorrowList::empty(){
    return head == NULL;
}

BorrowNode* BorrowList::makeNode(BorrowSlip x){
    BorrowNode *newNode = new BorrowNode;
    newNode->data = x;
    newNode->next = NULL;
    return newNode;
}

void BorrowList::display(){
    if (empty())
    {
        cout << "Danh sach rong!" << endl;
        return;
    }

    BorrowNode* p = head;
    while (p != NULL)
    {
        p->data.output();
        cout << "------------------------" << endl;
        p = p->next;
    }
}

void BorrowList::addFirst(){
    BorrowSlip x;
    x.input();

    BorrowNode* newNode = makeNode(x);
    if (empty())
    {
        head = newNode;
        tail = newNode;
    }
    else
    {
        newNode->next = head;
        head = newNode;
    }
}

void BorrowList::addLast(){
    BorrowSlip x;
    x.input();

    BorrowNode* newNode = makeNode(x);
    if (empty())
    {
        head = newNode;
        tail = newNode;
    }
    else
    {
        tail->next = newNode;
        tail = newNode;
    }
}

void BorrowList::addAtPosition(int k){
    if (k < 0)
    {
        cout << "Vi tri khong hop le!" << endl;
        return;
    }

    if (k == 0)
    {
        addFirst();
        return;
    }

    BorrowNode* p = head;
    int i = 0;

    while (p != NULL && i < k - 1)
    {
        p = p->next;
        i++;
    }

    if (p == NULL)
    {
        cout << "Vi tri khong hop le!" << endl;
        return;
    }

    BorrowSlip x;
    x.input();

    BorrowNode* newNode = makeNode(x);
    newNode->next = p->next;
    p->next = newNode;

    if (newNode->next == NULL)
    {
        tail = newNode;
    }
}

void BorrowList::removeFirst(){
    if (empty())
    {
        cout << "Danh sach rong!" << endl;
        return;
    }

    BorrowNode* p = head;
    head = head->next;
    delete p;

    if (head == NULL)
    {
        tail = NULL;
    }
}

void BorrowList::removeLast(){
    if (empty())
    {
        cout << "Danh sach rong!" << endl;
        return;
    }

    if (head == tail)
    {
        delete head;
        head = NULL;
        tail = NULL;
        return;
    }

    BorrowNode* p = head;
    while (p->next != tail)
    {
        p = p->next;
    }

    delete tail;
    tail = p;
    tail->next = NULL;
}

void BorrowList::removeAtPosition(int k){
    if (empty())
    {
        cout << "Danh sach rong!" << endl;
        return;
    }

    if (k < 0)
    {
        cout << "Vi tri khong hop le!" << endl;
        return;
    }

    if (k == 0)
    {
        removeFirst();
        return;
    }

    BorrowNode* p = head;
    int i = 0;

    while (p != NULL && i < k - 1)
    {
        p = p->next;
        i++;
    }

    if (p == NULL || p->next == NULL)
    {
        cout << "Vi tri khong hop le!" << endl;
        return;
    }

    BorrowNode* q = p->next;
    p->next = q->next;

    if (q == tail)
    {
        tail = p;
    }

    delete q;
}

void BorrowList::searchById(){
    string id;
    cout << "Nhap ma phieu muon can tim: ";
    cin >> id;

    BorrowNode* p = head;
    while (p != NULL)
    {
        if (p->data.getSlipID() == id)
        {
            cout << "Tim thay phieu muon:" << endl;
            p->data.output();
            return;
        }
        p = p->next;
    }

    cout << "Khong tim thay phieu muon!" << endl;
}

void BorrowList::searchByReaderId(){
    string id;
    cout << "Nhap ma doc gia can tim: ";
    cin >> id;

    BorrowNode* p = head;
    bool found = false;
    while (p != NULL)
    {
        if (p->data.getReaderID() == id)
        {
            p->data.output();
            cout << "------------------------" << endl;
            found = true;
        }
        p = p->next;
    }

    if (!found)
    {
        cout << "Khong tim thay phieu muon cua doc gia!" << endl;
    }
}

void BorrowList::searchByBookId(){
    string id;
    cout << "Nhap ma sach can tim: ";
    cin >> id;

    BorrowNode* p = head;
    bool found = false;
    while (p != NULL)
    {
        if (p->data.getBookID() == id)
        {
            p->data.output();
            cout << "------------------------" << endl;
            found = true;
        }
        p = p->next;
    }

    if (!found)
    {
        cout << "Khong tim thay phieu muon cho sach nay!" << endl;
    }
}