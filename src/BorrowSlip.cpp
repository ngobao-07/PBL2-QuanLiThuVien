#include <iostream>
#include <sstream>
#include <vector>
#include "../include/BorrowSlip.h"

using namespace std;

namespace {
    bool isLeapYear(int year)
    {
        return (year % 400 == 0) || (year % 4 == 0 && year % 100 != 0);
    }

    bool isValidDateString(const string& dateStr)
    {
        if (dateStr.empty())
        {
            return false;
        }

        size_t firstDash = dateStr.find('-');
        size_t secondDash = dateStr.find('-', firstDash + 1);
        if (firstDash == string::npos || secondDash == string::npos || secondDash == firstDash + 1)
        {
            return false;
        }

        string dayStr = dateStr.substr(0, firstDash);
        string monthStr = dateStr.substr(firstDash + 1, secondDash - firstDash - 1);
        string yearStr = dateStr.substr(secondDash + 1);

        if (dayStr.empty() || monthStr.empty() || yearStr.empty())
        {
            return false;
        }

        int day = 0;
        int month = 0;
        int year = 0;

        try
        {
            day = stoi(dayStr);
            month = stoi(monthStr);
            year = stoi(yearStr);
        }
        catch (...)
        {
            return false;
        }

        if (year < 1900 || year > 2100)
        {
            return false;
        }

        if (month < 1 || month > 12)
        {
            return false;
        }

        int maxDay = 31;
        switch (month)
        {
            case 2:
                maxDay = isLeapYear(year) ? 29 : 28;
                break;
            case 4:
            case 6:
            case 9:
            case 11:
                maxDay = 30;
                break;
            default:
                maxDay = 31;
                break;
        }

        return day >= 1 && day <= maxDay;
    }
}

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

string BorrowSlip::getBorrowDate(){
    return borrowDate;
}

string BorrowSlip::getDueDate(){
    return dueDate;
}

string BorrowSlip::getReturnDate(){
    return returnDate;
}

void BorrowSlip::setSlipID(const string& newSlipID){
    slipID = newSlipID;
}

void BorrowSlip::setBookID(const string& newBookID){
    bookID = newBookID;
}

void BorrowSlip::setReaderID(const string& newReaderID){
    readerID = newReaderID;
}

void BorrowSlip::setBorrowDate(const string& newBorrowDate){
    borrowDate = newBorrowDate;
}

void BorrowSlip::setDueDate(const string& newDueDate){
    dueDate = newDueDate;
}

void BorrowSlip::setStatus(const string& newStatus){
    status = newStatus;
}

void BorrowSlip::setReturnDate(const string& newReturnDate){
    returnDate = newReturnDate;
}

void BorrowSlip::input(){
    cout << "Nhap ma phieu: "; cin >> slipID;
    cout << "Nhap ma doc gia: "; cin >> readerID;
    cout << "Nhap ma sach: "; cin >> bookID;

    do
    {
        cout << "Nhap ngay muon (dd-mm-yyyy): ";
        cin >> borrowDate;
        if (!isValidDateString(borrowDate))
        {
            cout << "Ngay khong hop le! Vui long nhap theo dinh dang dd-mm-yyyy." << endl;
        }
    } while (!isValidDateString(borrowDate));

    do
    {
        cout << "Nhap han tra (dd-mm-yyyy): ";
        cin >> dueDate;
        if (!isValidDateString(dueDate))
        {
            cout << "Ngay khong hop le! Vui long nhap theo dinh dang dd-mm-yyyy." << endl;
        }
    } while (!isValidDateString(dueDate));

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