#include <iostream>
#include <string>

using namespace std;

class book{
    private:
       string bookID;
       string title;
       string author;
       string category;
       int quantity;
       int availableQuantity;
    public:
       book();
       void input();
       void output();
};

book::book(){
    bookID = "";
    title = "";
    author = "";
    category = "";
    quantity = 0;
    availableQuantity = 0;
}

void book::input(){
    cout << "Nhap ma sach: "; cin >> bookID;
    cin.ignore();
    cout << "Nhap ten sach: "; getline(cin, title);
    cout << "Nhap ten tac gia: "; getline(cin, author);
    cout << "Nhap the loai sach: "; getline(cin, category);
    cout << "Nhap so luong sach: "; cin >> quantity;
    availableQuantity = quantity;
}

void book::output(){
    cout << "Ma sach: " << bookID << endl;
    cout << "Ten sach: " << title << endl;
    cout << "Tac gia: " << author << endl;
    cout << "The loai: " << category << endl;
    cout << "Tong so luong sach: " << quantity << endl;
    cout << "So luong con: " << availableQuantity << endl;
}