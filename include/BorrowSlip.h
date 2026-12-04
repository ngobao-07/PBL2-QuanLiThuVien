#pragma once

#include <string>

using namespace std;

class BorrowSlip{
    private:
       string slipID;
       string bookID;
       string readerID;
       string borrowDate;
       string dueDate;
       string returnDate;
       string status;
    public:
       BorrowSlip();
       string getSlipID() const;
       string getBookID() const;
       string getReaderID() const;
       string getStatus() const;
       string getBorrowDate() const;
       string getDueDate() const;
       string getReturnDate() const;
       void setSlipID(const string& newSlipID);
       void setBookID(const string& newBookID);
       void setReaderID(const string& newReaderID);
       void setBorrowDate(const string& newBorrowDate);
       void setDueDate(const string& newDueDate);
       void setStatus(const string& newStatus);
       void setReturnDate(const string& newReturnDate);
};