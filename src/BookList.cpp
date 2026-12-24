#include "../include/BookList.h"
#include <fstream>
#include <vector>
#include "../include/DelimitedFileUtils.h"
#include "../include/IdentifierUtils.h"

using namespace std;

namespace{
    bool bookComesAfter(const Book& left, const Book& right, int column){
        if(column == 4){
            return left.getQuantity() > right.getQuantity();
        }
        if(column == 5){
            return left.getAvailableQuantity() > right.getAvailableQuantity();
        }

        const string leftValue = column == 0 ? left.getBookID() :
            column == 1 ? left.getTitle() :
            column == 2 ? left.getAuthor() : left.getCategory();
        const string rightValue = column == 0 ? right.getBookID() :
            column == 1 ? right.getTitle() :
            column == 2 ? right.getAuthor() : right.getCategory();
        return normalizeIdentifier(leftValue) > normalizeIdentifier(rightValue);
    }
}

vector<Book> BookList::records() const{
    vector<Book> result;
    for(const BookNode* current = head; current != nullptr; current = current->next){
        result.push_back(current->data);
    }
    return result;
}

Book* BookList::findById(const string& id){
    const string normalizedId = normalizeIdentifier(id);
    for(BookNode* current = head; current != nullptr; current = current->next){
        if(normalizeIdentifier(current->data.getBookID()) == normalizedId){
            return &current->data;
        }
    }
    return nullptr;
}

const Book* BookList::findById(const string& id) const{
    const string normalizedId = normalizeIdentifier(id);
    for(const BookNode* current = head; current != nullptr; current = current->next){
        if(normalizeIdentifier(current->data.getBookID()) == normalizedId){
            return &current->data;
        }
    }
    return nullptr;
}

bool BookList::addRecord(const Book& book, string& error){
    error.clear();
    if(isWhitespaceOnly(book.getBookID())){
        error = "Mã sách không được để trống.";
        return false;
    }
    if(isWhitespaceOnly(book.getTitle())){
        error = "Tên sách không được để trống.";
        return false;
    }
    if(isWhitespaceOnly(book.getAuthor())){
        error = "Tác giả không được để trống.";
        return false;
    }
    if(isWhitespaceOnly(book.getCategory())){
        error = "Thể loại không được để trống.";
        return false;
    }
    if(book.getBookID().find('|') != string::npos){
        error = "Mã sách không được chứa ký tự '|'.";
        return false;
    }
    if(book.getTitle().find('|') != string::npos){
        error = "Tên sách không được chứa ký tự '|'.";
        return false;
    }
    if(book.getAuthor().find('|') != string::npos){
        error = "Tác giả không được chứa ký tự '|'.";
        return false;
    }
    if(book.getCategory().find('|') != string::npos){
        error = "Thể loại không được chứa ký tự '|'.";
        return false;
    }
    if(book.getQuantity() < 0){
        error = "Tổng số lượng sách không được là số âm.";
        return false;
    }
    if(book.getQuantity() == 0){
        error = "Tổng số lượng sách phải lớn hơn 0 khi thêm mới.";
        return false;
    }
    if(book.getAvailableQuantity() < 0){
        error = "Số lượng sách còn lại không được là số âm.";
        return false;
    }
    if(book.getAvailableQuantity() > book.getQuantity()){
        error = "Số lượng sách còn lại không được lớn hơn tổng số lượng.";
        return false;
    }
    if(book.getAvailableQuantity() != book.getQuantity()){
        error = "Số lượng còn lại phải bằng tổng số lượng khi thêm sách mới.";
        return false;
    }
    if(findById(book.getBookID()) != nullptr){
        error = "Mã sách đã tồn tại.";
        return false;
    }

    insertLast(book);
    return true;
}

bool BookList::updateRecord(const string& id, const Book& book, string& error){
    error.clear();
    Book* existing = findById(id);
    if(existing == nullptr){
        error = "Không tìm thấy sách cần cập nhật.";
        return false;
    }
    if(isWhitespaceOnly(book.getBookID())){
        error = "Mã sách không được để trống.";
        return false;
    }
    if(isWhitespaceOnly(book.getTitle())){
        error = "Tên sách không được để trống.";
        return false;
    }
    if(isWhitespaceOnly(book.getAuthor())){
        error = "Tác giả không được để trống.";
        return false;
    }
    if(isWhitespaceOnly(book.getCategory())){
        error = "Thể loại không được để trống.";
        return false;
    }
    if(book.getBookID().find('|') != string::npos){
        error = "Mã sách không được chứa ký tự '|'.";
        return false;
    }
    if(book.getTitle().find('|') != string::npos){
        error = "Tên sách không được chứa ký tự '|'.";
        return false;
    }
    if(book.getAuthor().find('|') != string::npos){
        error = "Tác giả không được chứa ký tự '|'.";
        return false;
    }
    if(book.getCategory().find('|') != string::npos){
        error = "Thể loại không được chứa ký tự '|'.";
        return false;
    }
    if(normalizeIdentifier(existing->getBookID()) != normalizeIdentifier(book.getBookID())){
        error = "Không thể thay đổi mã sách khi sách có liên kết phiếu mượn.";
        return false;
    }
    if(book.getQuantity() < 0){
        error = "Tổng số lượng sách không được là số âm.";
        return false;
    }
    if(book.getAvailableQuantity() < 0){
        error = "Số lượng sách còn lại không được là số âm.";
        return false;
    }
    if(book.getAvailableQuantity() > book.getQuantity()){
        error = "Số lượng sách còn lại không được lớn hơn tổng số lượng.";
        return false;
    }
    const int adjustedAvailable = existing->getAvailableQuantity()
        + (book.getQuantity() - existing->getQuantity());
    if(book.getAvailableQuantity() != adjustedAvailable ||
       adjustedAvailable < 0 || adjustedAvailable > book.getQuantity()){
        error = "Số lượng còn lại phải thay đổi cùng theo tổng số lượng.";
        return false;
    }
    for(BookNode* current = head; current != nullptr; current = current->next){
        if(&current->data != existing &&
           normalizeIdentifier(current->data.getBookID()) == normalizeIdentifier(book.getBookID())){
            error = "Mã sách đã tồn tại.";
            return false;
        }
    }

    *existing = book;
    return true;
}

bool BookList::removeRecordById(const string& id){
    const string normalizedId = normalizeIdentifier(id);
    BookNode* previous = nullptr;
    BookNode* current = head;
    while(current != nullptr &&
          normalizeIdentifier(current->data.getBookID()) != normalizedId){
        previous = current;
        current = current->next;
    }
    if(current == nullptr){
        return false;
    }
    if(previous == nullptr){
        eraseFirst();
    }else{
        previous->next = current->next;
        if(current == tail){
            tail = previous;
        }
        delete current;
    }
    return true;
}

void BookList::sortByColumn(int column, bool descending){
    if(column < 0 || column >= 6){
        return;
    }

    bool swapped = true;
    while(swapped){
        swapped = false;
        for(BookNode* current = head; current != nullptr && current->next != nullptr; current = current->next){
            const bool shouldSwap = descending
                ? bookComesAfter(current->next->data, current->data, column)
                : bookComesAfter(current->data, current->next->data, column);
            if(shouldSwap){
                Book temporary = current->data;
                current->data = current->next->data;
                current->next->data = temporary;
                swapped = true;
            }
        }
    }
}

bool BookList::saveToFile(const string& filePath, string& error) const{
    error.clear();
    ofstream out(filePath.c_str());
    if(!out){
        error = "Không thể mở tệp để lưu danh sách sách.";
        return false;
    }

    const BookNode* p = head;
    while(p != NULL){
        out << p->data.getBookID() << "|"
            << p->data.getTitle() << "|"
            << p->data.getAuthor() << "|"
            << p->data.getCategory() << "|"
            << p->data.getQuantity() << "|"
            << p->data.getAvailableQuantity() << '\n';
        p = p->next;
    }

    out.flush();
    if(!out){
        error = "Lỗi khi ghi danh sách sách vào tệp.";
        return false;
    }
    return true;
}

bool BookList::loadFromFile(const string& filePath, string& error){
    error.clear();
    ifstream in(filePath.c_str());
    if(!in){
        error = "Không tìm thấy tệp danh sách sách.";
        return false;
    }

    vector<Book> loadedBooks;
    vector<string> bookIDs;
    string line;
    int lineNumber = 0;
    while(getline(in, line)){
        ++lineNumber;
        if(lineNumber == 1){
            stripUtf8Bom(line);
        }
        if(!line.empty() && line.back() == '\r'){
            line.pop_back();
        }
        if(line.empty()){
            continue;
        }

        vector<string> parts = splitDelimitedLine(line, '|');
        for(string& part : parts){
            part = trimWhitespace(part);
        }
        int quantity = 0;
        int availableQuantity = 0;
        bool duplicateId = false;
        if(parts.size() == 6 && !parts[0].empty()){
            const string normalizedId = normalizeIdentifier(parts[0]);
            for(const string& bookId : bookIDs){
                if(bookId == normalizedId){
                    duplicateId = true;
                    break;
                }
            }
        }
        string reason;
        if(parts.size() != 6){
            reason = "cần đúng 6 trường (Mã sách|Tên sách|Tác giả|Thể loại|Tổng số lượng|Số lượng còn lại)";
        }else if(parts[0].empty()){
            reason = "Mã sách không được để trống";
        }else if(parts[1].empty()){
            reason = "Tên sách không được để trống";
        }else if(parts[2].empty()){
            reason = "Tác giả không được để trống";
        }else if(parts[3].empty()){
            reason = "Thể loại không được để trống";
        }else if(!parseInteger(parts[4], quantity)){
            reason = "Tổng số lượng phải là số nguyên";
        }else if(!parseInteger(parts[5], availableQuantity)){
            reason = "Số lượng còn lại phải là số nguyên";
        }else if(quantity < 0){
            reason = "Tổng số lượng không được là số âm";
        }else if(availableQuantity < 0){
            reason = "Số lượng còn lại không được là số âm";
        }else if(availableQuantity > quantity){
            reason = "Số lượng còn lại không được lớn hơn tổng số lượng";
        }else if(duplicateId){
            reason = "Mã sách bị trùng";
        }
        if(!reason.empty()){
            error = "Dữ liệu sách tại dòng " + to_string(lineNumber) + ": " + reason
                + "; danh sách cũ được giữ nguyên.";
            return false;
        }
        bookIDs.push_back(normalizeIdentifier(parts[0]));

        Book book;
        book.setBookID(parts[0]);
        book.setTitle(parts[1]);
        book.setAuthor(parts[2]);
        book.setCategory(parts[3]);
        book.setQuantity(quantity);
        book.setAvailableQuantity(availableQuantity);

        loadedBooks.push_back(book);
    }

    if(in.bad()){
        error = "Lỗi khi đọc tệp sách; danh sách cũ được giữ nguyên.";
        return false;
    }

    clear();
    for(const Book& book : loadedBooks){
        insertLast(book);
    }

    return true;
}
