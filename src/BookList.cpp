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
    if(book.getBookID().empty() || book.getTitle().empty() ||
       book.getAuthor().empty() || book.getCategory().empty()){
        error = "Vui lòng nhập đầy đủ thông tin sách.";
        return false;
    }
    if(book.getQuantity() < 0 || book.getAvailableQuantity() < 0 ||
       book.getAvailableQuantity() > book.getQuantity()){
        error = "Số lượng sách không hợp lệ.";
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
    if(book.getBookID().empty() || book.getTitle().empty() ||
       book.getAuthor().empty() || book.getCategory().empty()){
        error = "Vui lòng nhập đầy đủ thông tin sách.";
        return false;
    }
    if(book.getQuantity() < 0 || book.getAvailableQuantity() < 0 ||
       book.getAvailableQuantity() > book.getQuantity()){
        error = "Số lượng sách không hợp lệ.";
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

void BookList::sortByColumn(int column){
    if(column < 0 || column >= 6){
        return;
    }

    bool swapped = true;
    while(swapped){
        swapped = false;
        for(BookNode* current = head; current != nullptr && current->next != nullptr; current = current->next){
            if(bookComesAfter(current->data, current->next->data, column)){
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
        error = "Khong the mo file de luu danh sach sach!";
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
        error = "Loi khi ghi danh sach sach vao file!";
        return false;
    }
    return true;
}

bool BookList::loadFromFile(const string& filePath, string& error){
    error.clear();
    ifstream in(filePath.c_str());
    if(!in){
        error = "Khong tim thay file sach!";
        return false;
    }

    vector<Book> loadedBooks;
    vector<string> bookIDs;
    string line;
    int lineNumber = 0;
    while(getline(in, line)){
        ++lineNumber;
        if(line.empty()){
            continue;
        }

        vector<string> parts = splitDelimitedLine(line, '|');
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
        if(parts.size() != 6 ||
           parts[0].empty() || parts[1].empty() || parts[2].empty() || parts[3].empty() ||
           !parseInteger(parts[4], quantity) || !parseInteger(parts[5], availableQuantity) ||
           quantity < 0 || availableQuantity < 0 || availableQuantity > quantity || duplicateId){
            error = "Du lieu sach khong hop le tai dong " + to_string(lineNumber)
                + "; danh sach cu duoc giu nguyen.";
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
        error = "Loi khi doc file sach; danh sach cu duoc giu nguyen.";
        return false;
    }

    clear();
    for(const Book& book : loadedBooks){
        insertLast(book);
    }

    return true;
}
