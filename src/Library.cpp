#include "../include/Library.h"
#include "../include/DateUtils.h"
#include "../include/IdentifierUtils.h"

using namespace std;

BookList& Library::books(){
    return bookList;
}

const BookList& Library::books() const{
    return bookList;
}

ReaderList& Library::readers(){
    return readerList;
}

const ReaderList& Library::readers() const{
    return readerList;
}

BorrowList& Library::borrows(){
    return borrowList;
}

const BorrowList& Library::borrows() const{
    return borrowList;
}

bool Library::removeBook(const string& id, string& error){
    error.clear();
    if(bookList.findById(id) == nullptr){
        error = "Khong tim thay sach.";
        return false;
    }
    for(const BorrowSlip& slip : borrowList.records()){
        if(normalizeIdentifier(slip.getBookID()) == normalizeIdentifier(id)){
            error = "Khong the xoa sach da co trong phieu muon.";
            return false;
        }
    }
    return bookList.removeRecordById(id);
}

bool Library::removeReader(const string& id, string& error){
    error.clear();
    if(readerList.findById(id) == nullptr){
        error = "Khong tim thay doc gia.";
        return false;
    }
    for(const BorrowSlip& slip : borrowList.records()){
        if(normalizeIdentifier(slip.getReaderID()) == normalizeIdentifier(id)){
            error = "Khong the xoa doc gia da co trong phieu muon.";
            return false;
        }
    }
    return readerList.removeRecordById(id);
}

bool Library::createBorrow(const BorrowSlip& slip, string& error){
    error.clear();
    if(slip.getStatus() != "Dang Muon" || !slip.getReturnDate().empty()){
        error = "Phieu muon moi phai co trang thai Dang Muon.";
        return false;
    }
    if(readerList.findById(slip.getReaderID()) == nullptr){
        error = "Khong tim thay doc gia.";
        return false;
    }
    Book* book = bookList.findById(slip.getBookID());
    if(book == nullptr){
        error = "Khong tim thay sach.";
        return false;
    }
    if(book->getAvailableQuantity() <= 0){
        error = "Sach hien khong con ban de muon.";
        return false;
    }
    if(!borrowList.addRecord(slip, error)){
        return false;
    }
    book->setAvailableQuantity(book->getAvailableQuantity() - 1);
    return true;
}

bool Library::returnBorrow(const string& slipId, const string& returnDate, string& error){
    error.clear();
    BorrowSlip* slip = borrowList.findById(slipId);
    if(slip == nullptr){
        error = "Khong tim thay phieu muon.";
        return false;
    }
    if(slip->getStatus() == "Da Tra"){
        error = "Phieu muon nay da duoc tra truoc do.";
        return false;
    }
    if(!isValidDate(returnDate) || isDateBefore(returnDate, slip->getBorrowDate())){
        error = "Ngay tra khong hop le hoac som hon ngay muon.";
        return false;
    }
    Book* book = bookList.findById(slip->getBookID());
    if(book == nullptr){
        error = "Khong tim thay sach trong danh sach.";
        return false;
    }
    if(book->getAvailableQuantity() >= book->getQuantity()){
        error = "So luong sach hien tai da day; khong the cap nhat ton kho.";
        return false;
    }

    slip->setReturnDate(returnDate);
    slip->setStatus("Da Tra");
    book->setAvailableQuantity(book->getAvailableQuantity() + 1);
    return true;
}

bool Library::removeBorrow(const string& slipId, string& error){
    error.clear();
    BorrowSlip* slip = borrowList.findById(slipId);
    if(slip == nullptr){
        error = "Khong tim thay phieu muon.";
        return false;
    }
    Book* book = nullptr;
    if(slip->getStatus() != "Da Tra"){
        book = bookList.findById(slip->getBookID());
        if(book == nullptr){
            error = "Khong tim thay sach trong danh sach.";
            return false;
        }
        if(book->getAvailableQuantity() >= book->getQuantity()){
            error = "So luong sach hien tai da day; khong the cap nhat ton kho.";
            return false;
        }
    }

    if(!borrowList.removeRecordById(slipId)){
        error = "Khong the xoa phieu muon.";
        return false;
    }
    if(book != nullptr){
        book->setAvailableQuantity(book->getAvailableQuantity() + 1);
    }
    return true;
}
