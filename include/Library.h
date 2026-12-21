#pragma once

#include "BookList.h"
#include "ReaderList.h"
#include "BorrowList.h"
#include <string>

class Library{
    private:
        BookList bookList;
        ReaderList readerList;
        BorrowList borrowList;
    public:
        BookList& books();
        const BookList& books() const;
        ReaderList& readers();
        const ReaderList& readers() const;
        BorrowList& borrows();
        const BorrowList& borrows() const;

        bool loadBooksFromFile(const string& filePath, string& error);
        bool loadReadersFromFile(const string& filePath, string& error);
        bool loadBorrowSlipsFromFile(const string& filePath, string& error);
        bool removeBook(const string& id, string& error);
        bool removeReader(const string& id, string& error);
        bool createBorrow(const BorrowSlip& slip, string& error);
        bool returnBorrow(const string& slipId, const string& returnDate, string& error);
        bool removeBorrow(const string& slipId, string& error);
};
