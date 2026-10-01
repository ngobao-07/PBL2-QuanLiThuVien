#include <iostream>
#include "../include/BorrowSlip.h"

BorrowSlip::BorrowSlip(){
    slipID = "";
    bookID = "";
    readerID = "";
    borrowDate = "";
    dueDate = "";
    returnDate = "";
    status = "";
}

string BorrowSlip::getSlipID(){
    return slipID;
}

string BorrowSlip::getBookID(){
    return bookID;
}

string BorrowSlip::getReaderID(){
    return readerID;
}

string BorrowSlip::getStatus(){
    return status;
}

void BorrowSlip::input(){
    cout << "Nhap ma phieu: "; cin >> slipID;
    cout << "Nhap ma doc gia: "; cin >> readerID;
    cout << "Nhap ma sach: "; cin >> bookID;
    cout << "Nhap ngay muon: "; cin >> borrowDate;
    cout << "Nhap han tra: "; cin >> dueDate;
    returnDate = "";
    status = "Dang Muon";
}

void BorrowSlip::output(){
    cout << "Ma phieu: " << slipID << endl;
    cout << "Ma doc gia: " << readerID << endl;
    cout << "Ma sach: " << bookID << endl;
    cout << "Ngay muon: " << borrowDate << endl;
    cout << "Han tra: " << dueDate << endl;
    cout << "Ngay tra: " << returnDate << endl;
    cout << "Trang thai: " << status << endl;
}