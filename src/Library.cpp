#include "../include/Library.h"
#include "../include/DateUtils.h"
#include "../include/IdentifierUtils.h"
#include "../include/DelimitedFileUtils.h"

#include <map>
#include <utility>
#include <vector>

using namespace std;

namespace{
    using InventoryUpdate = pair<string, int>;

    bool validateBorrowReferences(
        const BookList& books,
        const ReaderList& readers,
        const BorrowList& borrows,
        vector<InventoryUpdate>& inventoryUpdates,
        string& error
    ){
        map<string, int> activeBorrowCounts;
        for(const BorrowSlip& slip : borrows.records()){
            if(readers.findById(slip.getReaderID()) == nullptr){
                error = "Phiếu mượn '" + slip.getSlipID()
                    + "' tham chiếu đến độc giả không tồn tại (mã: "
                    + slip.getReaderID() + ").";
                return false;
            }

            const Book* book = books.findById(slip.getBookID());
            if(book == nullptr){
                error = "Phiếu mượn '" + slip.getSlipID()
                    + "' tham chiếu đến sách không tồn tại (mã: "
                    + slip.getBookID() + ").";
                return false;
            }

            if(slip.getStatus() == "Dang Muon"){
                ++activeBorrowCounts[normalizeIdentifier(book->getBookID())];
            }else if(slip.getStatus() != "Da Tra"){
                error = "Phiếu mượn '" + slip.getSlipID() + "' có trạng thái không hợp lệ.";
                return false;
            }
        }

        inventoryUpdates.clear();
        for(const Book& book : books.records()){
            const int activeBorrowCount = activeBorrowCounts[normalizeIdentifier(book.getBookID())];
            if(activeBorrowCount > book.getQuantity()){
                error = "Số phiếu mượn chưa trả của sách '" + book.getBookID()
                    + "' vượt quá tổng số lượng (" + to_string(book.getQuantity()) + ").";
                return false;
            }
            inventoryUpdates.emplace_back(book.getBookID(), book.getQuantity() - activeBorrowCount);
        }
        return true;
    }

    void applyInventoryUpdates(BookList& books, const vector<InventoryUpdate>& inventoryUpdates){
        for(const InventoryUpdate& update : inventoryUpdates){
            Book* book = books.findById(update.first);
            if(book != nullptr){
                book->setAvailableQuantity(update.second);
            }
        }
    }
}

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

bool Library::loadBooksFromFile(const string& filePath, string& error){
    BookList loadedBooks;
    if(!loadedBooks.loadFromFile(filePath, error)){
        return false;
    }

    if(!borrowList.empty()){
        vector<InventoryUpdate> inventoryUpdates;
        if(!validateBorrowReferences(loadedBooks, readerList, borrowList, inventoryUpdates, error)){
            return false;
        }
        applyInventoryUpdates(loadedBooks, inventoryUpdates);
    }

    const vector<Book> loadedRecords = loadedBooks.records();
    bookList.clear();
    for(const Book& book : loadedRecords){
        bookList.insertLast(book);
    }
    markBooksSaved();
    error.clear();
    return true;
}

bool Library::loadReadersFromFile(const string& filePath, string& error){
    ReaderList loadedReaders;
    if(!loadedReaders.loadFromFile(filePath, error)){
        return false;
    }

    vector<InventoryUpdate> inventoryUpdates;
    if(!validateBorrowReferences(bookList, loadedReaders, borrowList, inventoryUpdates, error)){
        return false;
    }

    const vector<Reader> loadedRecords = loadedReaders.records();
    readerList.clear();
    for(const Reader& reader : loadedRecords){
        readerList.insertLast(reader);
    }
    markReadersSaved();
    error.clear();
    return true;
}

bool Library::loadBorrowSlipsFromFile(const string& filePath, string& error){
    BorrowList loadedSlips;
    if(!loadedSlips.loadFromFile(filePath, error)){
        return false;
    }

    vector<InventoryUpdate> inventoryUpdates;
    if(!validateBorrowReferences(bookList, readerList, loadedSlips, inventoryUpdates, error)){
        return false;
    }

    const vector<BorrowSlip> loadedRecords = loadedSlips.records();
    borrowList.clear();
    for(const BorrowSlip& slip : loadedRecords){
        borrowList.insertLast(slip);
    }
    applyInventoryUpdates(bookList, inventoryUpdates);
    markBorrowsSaved();
    error.clear();
    return true;
}

bool Library::removeBook(const string& id, string& error){
    error.clear();
    if(bookList.findById(id) == nullptr){
        error = "Không tìm thấy sách.";
        return false;
    }
    for(const BorrowSlip& slip : borrowList.records()){
        if(normalizeIdentifier(slip.getBookID()) == normalizeIdentifier(id)){
            error = "Không thể xóa sách đã có trong phiếu mượn.";
            return false;
        }
    }
    if(bookList.removeRecordById(id)){
        markBooksDirty();
        return true;
    }
    return false;
}

bool Library::removeReader(const string& id, string& error){
    error.clear();
    if(readerList.findById(id) == nullptr){
        error = "Không tìm thấy độc giả.";
        return false;
    }
    for(const BorrowSlip& slip : borrowList.records()){
        if(normalizeIdentifier(slip.getReaderID()) == normalizeIdentifier(id)){
            error = "Không thể xóa độc giả đã có trong phiếu mượn.";
            return false;
        }
    }
    if(readerList.removeRecordById(id)){
        markReadersDirty();
        return true;
    }
    return false;
}

bool Library::createBorrow(const BorrowSlip& slip, string& error){
    error.clear();
    if(isWhitespaceOnly(slip.getSlipID())){
        error = "Mã phiếu mượn không được để trống.";
        return false;
    }
    if(isWhitespaceOnly(slip.getReaderID())){
        error = "Mã độc giả không được để trống.";
        return false;
    }
    if(isWhitespaceOnly(slip.getBookID())){
        error = "Mã sách không được để trống.";
        return false;
    }
    if(slip.getBorrowDate().empty()){
        error = "Ngày mượn không được để trống.";
        return false;
    }
    if(!isValidDate(slip.getBorrowDate())){
        error = "Ngày mượn không hợp lệ; định dạng phải là dd-MM-yyyy và ngày phải tồn tại.";
        return false;
    }
    if(slip.getDueDate().empty()){
        error = "Hạn trả không được để trống.";
        return false;
    }
    if(!isValidDate(slip.getDueDate())){
        error = "Hạn trả không hợp lệ; định dạng phải là dd-MM-yyyy và ngày phải tồn tại.";
        return false;
    }
    if(isDateBefore(slip.getDueDate(), slip.getBorrowDate())){
        error = "Hạn trả không được trước ngày mượn.";
        return false;
    }
    if(slip.getSlipID().find('|') != string::npos){
        error = "Mã phiếu mượn không được chứa ký tự '|'.";
        return false;
    }
    if(slip.getReaderID().find('|') != string::npos){
        error = "Mã độc giả không được chứa ký tự '|'.";
        return false;
    }
    if(slip.getBookID().find('|') != string::npos){
        error = "Mã sách không được chứa ký tự '|'.";
        return false;
    }
    if(slip.getStatus() != "Dang Muon"){
        error = "Phiếu mượn mới phải có trạng thái 'Đang mượn'.";
        return false;
    }
    if(!slip.getReturnDate().empty()){
        error = "Phiếu mượn mới không được có ngày trả.";
        return false;
    }
    if(borrowList.findById(slip.getSlipID()) != nullptr){
        error = "Mã phiếu mượn đã tồn tại.";
        return false;
    }
    if(readerList.findById(slip.getReaderID()) == nullptr){
        error = "Không tìm thấy độc giả.";
        return false;
    }
    Book* book = bookList.findById(slip.getBookID());
    if(book == nullptr){
        error = "Không tìm thấy sách.";
        return false;
    }
    if(book->getAvailableQuantity() <= 0){
        error = "Sách hiện không còn bản để mượn.";
        return false;
    }
    if(!borrowList.addRecord(slip, error)){
        return false;
    }
    book->setAvailableQuantity(book->getAvailableQuantity() - 1);
    markBorrowsDirty();
    return true;
}

bool Library::returnBorrow(const string& slipId, const string& returnDate, string& error){
    error.clear();
    BorrowSlip* slip = borrowList.findById(slipId);
    if(slip == nullptr){
        error = "Không tìm thấy phiếu mượn.";
        return false;
    }
    if(slip->getStatus() == "Da Tra"){
        error = "Phiếu mượn này đã được trả trước đó.";
        return false;
    }
    if(!isValidDate(returnDate) || isDateBefore(returnDate, slip->getBorrowDate())){
        error = "Ngày trả không hợp lệ hoặc sớm hơn ngày mượn.";
        return false;
    }
    Book* book = bookList.findById(slip->getBookID());
    if(book == nullptr){
        error = "Không tìm thấy sách trong danh sách.";
        return false;
    }
    if(book->getAvailableQuantity() >= book->getQuantity()){
        error = "Số lượng sách hiện tại đã đầy; không thể cập nhật tồn kho.";
        return false;
    }

    slip->setReturnDate(returnDate);
    slip->setStatus("Da Tra");
    book->setAvailableQuantity(book->getAvailableQuantity() + 1);
    markBorrowsDirty();
    markBooksDirty();
    return true;
}

bool Library::removeBorrow(const string& slipId, string& error){
    error.clear();
    BorrowSlip* slip = borrowList.findById(slipId);
    if(slip == nullptr){
        error = "Không tìm thấy phiếu mượn.";
        return false;
    }
    Book* book = nullptr;
    if(slip->getStatus() != "Da Tra"){
        book = bookList.findById(slip->getBookID());
        if(book == nullptr){
            error = "Không tìm thấy sách trong danh sách.";
            return false;
        }
        if(book->getAvailableQuantity() >= book->getQuantity()){
            error = "Số lượng sách hiện tại đã đầy; không thể cập nhật tồn kho.";
            return false;
        }
    }

    if(!borrowList.removeRecordById(slipId)){
        error = "Không thể xóa phiếu mượn.";
        return false;
    }
    if(book != nullptr){
        book->setAvailableQuantity(book->getAvailableQuantity() + 1);
    }
    markBorrowsDirty();
    markBooksDirty();
    return true;
}

bool Library::hasUnsavedBooks() const{
    return booksDirty;
}

bool Library::hasUnsavedReaders() const{
    return readersDirty;
}

bool Library::hasUnsavedBorrows() const{
    return borrowsDirty;
}

bool Library::hasUnsavedChanges() const{
    return booksDirty || readersDirty || borrowsDirty;
}

void Library::markBooksDirty(){
    booksDirty = true;
}

void Library::markReadersDirty(){
    readersDirty = true;
}

void Library::markBorrowsDirty(){
    borrowsDirty = true;
}

void Library::markBooksSaved(){
    booksDirty = false;
}

void Library::markReadersSaved(){
    readersDirty = false;
}

void Library::markBorrowsSaved(){
    borrowsDirty = false;
}
