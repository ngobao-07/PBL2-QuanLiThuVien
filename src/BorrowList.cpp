#include "../include/BorrowList.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>

using namespace std;

namespace {
    vector<string> splitBorrowString(const string& line, char delimiter)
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

BorrowList::BorrowList(){
    head = NULL;
    tail = NULL;
}

bool BorrowList::empty(){
    return head == NULL;
}

BorrowNode* BorrowList::makeNode(BorrowSlip x){
    BorrowNode* newNode = new BorrowNode;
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

void BorrowList::removeById(){
    if (empty())
    {
        cout << "Danh sach rong!" << endl;
        return;
    }

    string id;
    cout << "Nhap ma phieu muon can xoa: ";
    cin >> id;

    BorrowNode* prev = NULL;
    BorrowNode* p = head;

    while (p != NULL && p->data.getSlipID() != id)
    {
        prev = p;
        p = p->next;
    }

    if (p == NULL)
    {
        cout << "Khong tim thay phieu muon!" << endl;
        return;
    }

    if (prev == NULL)
    {
        removeFirst();
    }
    else
    {
        prev->next = p->next;
        if (p == tail)
        {
            tail = prev;
        }
        delete p;
    }

    cout << "Da xoa phieu muon thanh cong!" << endl;
}

void BorrowList::returnBook(){
    if (empty())
    {
        cout << "Danh sach rong!" << endl;
        return;
    }

    string id;
    cout << "Nhap ma phieu muon can tra: ";
    cin >> id;

    BorrowNode* p = head;
    while (p != NULL)
    {
        if (p->data.getSlipID() == id)
        {
            string returnDate;
            do
            {
                cout << "Nhap ngay tra (dd-mm-yyyy): ";
                cin >> returnDate;
                if (returnDate.empty())
                {
                    cout << "Ngay khong hop le! Vui long nhap theo dinh dang dd-mm-yyyy." << endl;
                }
                else if (returnDate.find('-') == string::npos)
                {
                    cout << "Ngay khong hop le! Vui long nhap theo dinh dang dd-mm-yyyy." << endl;
                }
            } while (returnDate.empty() || returnDate.find('-') == string::npos);

            p->data.setReturnDate(returnDate);
            p->data.setStatus("Da Tra");

            cout << "Cap nhat trang thai thanh cong!" << endl;
            p->data.output();
            return;
        }
        p = p->next;
    }

    cout << "Khong tim thay phieu muon!" << endl;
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

void BorrowList::saveToFile(const string& filePath)
{
    ofstream out(filePath.c_str());
    if (!out)
    {
        cout << "Khong the mo file de luu danh sach phieu muon!" << endl;
        return;
    }

    BorrowNode* p = head;
    while (p != NULL)
    {
        out << p->data.getSlipID() << "|"
            << p->data.getReaderID() << "|"
            << p->data.getBookID() << "|"
            << p->data.getBorrowDate() << "|"
            << p->data.getDueDate() << "|"
            << p->data.getReturnDate() << "|"
            << p->data.getStatus() << endl;
        p = p->next;
    }

    cout << "Da luu danh sach phieu muon vao file!" << endl;
}

void BorrowList::loadFromFile(const string& filePath)
{
    ifstream in(filePath.c_str());
    if (!in)
    {
        cout << "Khong tim thay file phieu muon!" << endl;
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

        vector<string> parts = splitBorrowString(line, '|');
        if (parts.size() != 7)
        {
            continue;
        }

        BorrowSlip slip;
        slip.setSlipID(parts[0]);
        slip.setReaderID(parts[1]);
        slip.setBookID(parts[2]);
        slip.setBorrowDate(parts[3]);
        slip.setDueDate(parts[4]);
        slip.setReturnDate(parts[5]);
        slip.setStatus(parts[6]);

        BorrowNode* newNode = makeNode(slip);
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

    cout << "Da tai danh sach phieu muon tu file!" << endl;
}