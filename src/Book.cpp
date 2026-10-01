#include <iostream>
#include "../include/Book.h"

Book::Book(){
    bookID = "";
    title = "";
    author = "";
    category = "";
    quantity = 0;
    availableQuantity = 0;
}

string Book::getBookID(){
    return bookID;
}

string Book::getTitle(){
    return title;
}

string Book::getAuthor(){
    return author;
}

void Book::input(){
    cout << "Nhap ma sach: "; cin >> bookID;
    cin.ignore();
    cout << "Nhap ten sach: "; getline(cin, title);
    cout << "Nhap ten tac gia: "; getline(cin, author);
    cout << "Nhap the loai sach: "; getline(cin, category);
    cout << "Nhap so luong sach: "; cin >> quantity;
    availableQuantity = quantity;
}

void Book::output(){
    cout << "Ma sach: " << bookID << endl;
    cout << "Ten sach: " << title << endl;
    cout << "Tac gia: " << author << endl;
    cout << "The loai: " << category << endl;
    cout << "Tong so luong sach: " << quantity << endl;
    cout << "So luong con: " << availableQuantity << endl;
};