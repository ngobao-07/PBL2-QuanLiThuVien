#include "../include/BorrowSlip.h"

using namespace std;

BorrowSlip::BorrowSlip(){
    slipID = "";
    bookID = "";
    readerID = "";
    borrowDate = "";
    dueDate = "";
    returnDate = "";
    status = "";
}

string BorrowSlip::getSlipID() const{
    return slipID;
}

string BorrowSlip::getBookID() const{
    return bookID;
}

string BorrowSlip::getReaderID() const{
    return readerID;
}

string BorrowSlip::getStatus() const{
    return status;
}

string BorrowSlip::getBorrowDate() const{
    return borrowDate;
}

string BorrowSlip::getDueDate() const{
    return dueDate;
}

string BorrowSlip::getReturnDate() const{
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
