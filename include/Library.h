#pragma once

#include "BookList.h"
#include "ReaderList.h"
#include "BorrowList.h"

class Library{
    private:
        BookList books;
        ReaderList readers;
        BorrowList borrows;
    public:
        void menu();
};
