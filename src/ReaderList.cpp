#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include "../include/ReaderList.h"

using namespace std;

namespace {
    vector<string> splitReaderString(const string& line, char delimiter)
    {
        vector<string> parts;
        string item;
        istringstream stream(line);

        while (getline(stream, item, delimiter))
        {
            parts.push_back(item);
        }

        return parts;
    }
}

ReaderList::ReaderList(){
    head = NULL;
    tail = NULL;
}

bool ReaderList::empty(){
    return head == NULL;
}

ReaderNode* ReaderList::makeNode(Reader x){
    ReaderNode *newNode = new ReaderNode;
    newNode->data = x;
    newNode->next = NULL;
    return newNode;
}

void ReaderList::display(){
    if (empty())
    {
        cout << "Danh sach rong!" << endl;
        return;
    }

    ReaderNode* p = head;
    while (p != NULL)
    {
        p->data.output();
        cout << "------------------------" << endl;
        p = p->next;
    }
}

void ReaderList::addFirst(){
    Reader x;
    x.input();

    ReaderNode* newNode = makeNode(x);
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

void ReaderList::addLast(){
    Reader x;
    x.input();

    ReaderNode* newNode = makeNode(x);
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

void ReaderList::addAtPosition(int k){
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

    ReaderNode* p = head;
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

    Reader x;
    x.input();

    ReaderNode* newNode = makeNode(x);
    newNode->next = p->next;
    p->next = newNode;

    if (newNode->next == NULL)
    {
        tail = newNode;
    }
}

void ReaderList::removeFirst(){
    if (empty())
    {
        cout << "Danh sach rong!" << endl;
        return;
    }

    ReaderNode* p = head;
    head = head->next;
    delete p;

    if (head == NULL)
    {
        tail = NULL;
    }
}

void ReaderList::removeLast(){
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

    ReaderNode* p = head;
    while (p->next != tail)
    {
        p = p->next;
    }

    delete tail;
    tail = p;
    tail->next = NULL;
}

void ReaderList::removeAtPosition(int k){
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

    ReaderNode* p = head;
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

    ReaderNode* q = p->next;
    p->next = q->next;

    if (q == tail)
    {
        tail = p;
    }

    delete q;
}

void ReaderList::searchById(){
    string id;
    cout << "Nhap ma doc gia can tim: ";
    cin >> id;

    ReaderNode* p = head;
    while (p != NULL)
    {
        if (p->data.getId() == id)
        {
            cout << "Tim thay doc gia:" << endl;
            p->data.output();
            return;
        }
        p = p->next;
    }

    cout << "Khong tim thay doc gia!" << endl;
}

void ReaderList::searchByName(){
    string name;
    cin.ignore();
    cout << "Nhap ten doc gia can tim: ";
    getline(cin, name);

    ReaderNode* p = head;
    while (p != NULL)
    {
        if (p->data.getName() == name)
        {
            p->data.output();
            cout << "------------------------" << endl;
            return;
        }
        p = p->next;
    }

    cout << "Khong tim thay doc gia!" << endl;
}

void ReaderList::sort(){
    if (empty() || head == tail)
    {
        return;
    }

    for (ReaderNode* i = head; i != NULL; i = i->next)
    {
        for (ReaderNode* j = i->next; j != NULL; j = j->next)
        {
            if (i->data.getId() > j->data.getId())
            {
                Reader temp = i->data;
                i->data = j->data;
                j->data = temp;
            }
        }
    }
}

void ReaderList::saveToFile(const string& filePath)
{
    ofstream out(filePath.c_str());
    if (!out)
    {
        cout << "Khong the mo file de luu danh sach doc gia!" << endl;
        return;
    }

    ReaderNode* p = head;
    while (p != NULL)
    {
        out << p->data.getId() << "|"
            << p->data.getName() << "|"
            << p->data.getBirth() << "|"
            << p->data.getAddress() << "|"
            << p->data.getPhoneNumber() << endl;
        p = p->next;
    }

    cout << "Da luu danh sach doc gia vao file!" << endl;
}

void ReaderList::loadFromFile(const string& filePath)
{
    ifstream in(filePath.c_str());
    if (!in)
    {
        cout << "Khong tim thay file doc gia!" << endl;
        return;
    }

    while (!empty())
    {
        removeFirst();
    }

    string line;
    while (getline(in, line))
    {
        if (line.empty())
        {
            continue;
        }

        vector<string> parts = splitReaderString(line, '|');
        if (parts.size() != 5)
        {
            continue;
        }

        Reader reader;
        reader.setId(parts[0]);
        reader.setName(parts[1]);
        reader.setBirth(parts[2]);
        reader.setAddress(parts[3]);
        reader.setPhoneNumber(parts[4]);

        ReaderNode* newNode = makeNode(reader);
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

    cout << "Da tai danh sach doc gia tu file!" << endl;

    cout << "Sap xep thanh cong!" << endl;
}