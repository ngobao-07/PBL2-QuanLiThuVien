#include "../include/BookList.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>

using namespace std;

namespace {
    vector<string> splitString(const string& line, char delimiter)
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

BookList::BookList()
{
    head = NULL;
    tail = NULL;
}

bool BookList::empty()
{
    return head == NULL;
}

BookNode* BookList::makeNode(Book x)
{
    BookNode* newNode = new BookNode;

    newNode->data = x;
    newNode->next = NULL;

    return newNode;
}

void BookList::display()
{
    if (empty())
    {
        cout << "Danh sach rong!" << endl;
        return;
    }

    BookNode* p = head;

    while (p != NULL)
    {
        p->data.output();
        cout << "------------------------" << endl;
        p = p->next;
    }
}

void BookList::addFirst()
{
    Book x;
    x.input();

    BookNode* newNode = makeNode(x);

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

void BookList::addLast()
{
    Book x;
    x.input();

    BookNode* newNode = makeNode(x);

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

void BookList::addAtPosition(int k)
{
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

    BookNode* p = head;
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

    Book x;
    x.input();

    BookNode* newNode = makeNode(x);

    newNode->next = p->next;
    p->next = newNode;

    if (newNode->next == NULL)
    {
        tail = newNode;
    }
}

void BookList::removeFirst()
{
    if (empty())
    {
        cout << "Danh sach rong!" << endl;
        return;
    }

    BookNode* p = head;
    head = head->next;

    delete p;

    if (head == NULL)
    {
        tail = NULL;
    }
}

void BookList::removeLast()
{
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

    BookNode* p = head;

    while (p->next != tail)
    {
        p = p->next;
    }

    delete tail;

    tail = p;
    tail->next = NULL;
}

void BookList::removeAtPosition(int k)
{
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

    BookNode* p = head;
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

    BookNode* q = p->next;

    p->next = q->next;

    if (q == tail)
    {
        tail = p;
    }

    delete q;
}

void BookList::updateBook()
{
    string id;

    cout << "Nhap ma sach can sua: ";
    cin >> id;

    BookNode* p = head;

    while (p != NULL)
    {
        if (p->data.getBookID() == id)
        {
            cout << "Nhap thong tin moi cho sach:" << endl;
            p->data.input();

            cout << "Sua sach thanh cong!" << endl;
            return;
        }

        p = p->next;
    }

    cout << "Khong tim thay sach!" << endl;
}

void BookList::searchByID()
{
    string id;

    cout << "Nhap ma sach can tim: ";
    cin >> id;

    BookNode* p = head;

    while (p != NULL)
    {
        if (p->data.getBookID() == id)
        {
            cout << "Tim thay sach:" << endl;
            p->data.output();
            return;
        }

        p = p->next;
    }

    cout << "Khong tim thay sach!" << endl;
}

void BookList::searchByTitle()
{
    string title;

    cin.ignore();

    cout << "Nhap ten sach can tim: ";
    getline(cin, title);

    BookNode* p = head;

    while (p != NULL)
    {
        if (p->data.getTitle() == title)
        {
            p->data.output();
            cout << "------------------------" << endl;
            return;
        }

        p = p->next;
    }

    cout << "Khong tim thay sach!" << endl;
}

void BookList::seachByAuthor()
{
    string author;

    cin.ignore();

    cout << "Nhap ten tac gia can tim: ";
    getline(cin, author);

    BookNode* p = head;

    while (p != NULL)
    {
        if (p->data.getAuthor() == author)
        {
            p->data.output();
            cout << "------------------------" << endl;
        }

        p = p->next;
    }
}

void BookList::sortBooks()
{
    if (empty() || head == tail)
    {
        return;
    }

    for (BookNode* i = head; i != NULL; i = i->next)
    {
        for (BookNode* j = i->next; j != NULL; j = j->next)
        {
            if (i->data.getBookID() > j->data.getBookID())
            {
                Book temp = i->data;
                i->data = j->data;
                j->data = temp;
            }
        }
    }

    cout << "Sap xep thanh cong!" << endl;
}

void BookList::saveToFile(const string& filePath)
{
    ofstream out(filePath.c_str());
    if (!out)
    {
        cout << "Khong the mo file de luu danh sach sach!" << endl;
        return;
    }

    BookNode* p = head;
    while (p != NULL)
    {
        out << p->data.getBookID() << "|"
            << p->data.getTitle() << "|"
            << p->data.getAuthor() << "|"
            << p->data.getCategory() << "|"
            << p->data.getQuantity() << "|"
            << p->data.getAvailableQuantity() << endl;
        p = p->next;
    }

    cout << "Da luu danh sach sach vao file!" << endl;
}

void BookList::loadFromFile(const string& filePath)
{
    ifstream in(filePath.c_str());
    if (!in)
    {
        cout << "Khong tim thay file sach!" << endl;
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

        vector<string> parts = splitString(line, '|');
        if (parts.size() != 6)
        {
            continue;
        }

        Book book;
        book.setBookID(parts[0]);
        book.setTitle(parts[1]);
        book.setAuthor(parts[2]);
        book.setCategory(parts[3]);
        book.setQuantity(stoi(parts[4]));
        book.setAvailableQuantity(stoi(parts[5]));

        BookNode* newNode = makeNode(book);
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

    cout << "Da tai danh sach sach tu file!" << endl;
}