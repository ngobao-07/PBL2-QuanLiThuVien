#include <fstream>
#include <vector>
#include "../include/ReaderList.h"
#include "../include/DateUtils.h"
#include "../include/DelimitedFileUtils.h"
#include "../include/IdentifierUtils.h"

using namespace std;

namespace{
    bool isValidPhoneNumber(const string& phoneNumber){
        if(phoneNumber.size() != 10 || phoneNumber[0] != '0'){
            return false;
        }
        for(char digit : phoneNumber){
            if(digit < '0' || digit > '9'){
                return false;
            }
        }
        return true;
    }

    bool readerComesAfter(const Reader& left, const Reader& right, int column){
        const string leftValue = column == 0 ? left.getId() :
            column == 1 ? left.getName() :
            column == 2 ? left.getBirth() :
            column == 3 ? left.getAddress() : left.getPhoneNumber();
        const string rightValue = column == 0 ? right.getId() :
            column == 1 ? right.getName() :
            column == 2 ? right.getBirth() :
            column == 3 ? right.getAddress() : right.getPhoneNumber();
        if(column == 2){
            const string leftDate = leftValue.substr(6, 4) + leftValue.substr(3, 2) + leftValue.substr(0, 2);
            const string rightDate = rightValue.substr(6, 4) + rightValue.substr(3, 2) + rightValue.substr(0, 2);
            return leftDate > rightDate;
        }
        return normalizeIdentifier(leftValue) > normalizeIdentifier(rightValue);
    }
}

vector<Reader> ReaderList::records() const{
    vector<Reader> result;
    for(const ReaderNode* current = head; current != nullptr; current = current->next){
        result.push_back(current->data);
    }
    return result;
}

Reader* ReaderList::findById(const string& id){
    const string normalizedId = normalizeIdentifier(id);
    for(ReaderNode* current = head; current != nullptr; current = current->next){
        if(normalizeIdentifier(current->data.getId()) == normalizedId){
            return &current->data;
        }
    }
    return nullptr;
}

const Reader* ReaderList::findById(const string& id) const{
    const string normalizedId = normalizeIdentifier(id);
    for(const ReaderNode* current = head; current != nullptr; current = current->next){
        if(normalizeIdentifier(current->data.getId()) == normalizedId){
            return &current->data;
        }
    }
    return nullptr;
}

bool ReaderList::addRecord(const Reader& reader, string& error){
    error.clear();
    if(isWhitespaceOnly(reader.getId())){
        error = "Mã độc giả không được để trống.";
        return false;
    }
    if(isWhitespaceOnly(reader.getName())){
        error = "Họ và tên độc giả không được để trống.";
        return false;
    }
    if(isWhitespaceOnly(reader.getBirth())){
        error = "Ngày sinh không được để trống.";
        return false;
    }
    if(!isValidDate(reader.getBirth())){
        error = "Ngày sinh không hợp lệ; định dạng phải là dd-MM-yyyy và ngày phải tồn tại.";
        return false;
    }
    if(isDateAfterToday(reader.getBirth())){
        error = "Ngày sinh không được sau ngày hiện tại.";
        return false;
    }
    if(isWhitespaceOnly(reader.getAddress())){
        error = "Địa chỉ không được để trống.";
        return false;
    }
    if(isWhitespaceOnly(reader.getPhoneNumber())){
        error = "Số điện thoại không được để trống.";
        return false;
    }
    if(reader.getId().find('|') != string::npos){
        error = "Mã độc giả không được chứa ký tự '|'.";
        return false;
    }
    if(reader.getName().find('|') != string::npos){
        error = "Họ và tên không được chứa ký tự '|'.";
        return false;
    }
    if(reader.getBirth().find('|') != string::npos){
        error = "Ngày sinh không được chứa ký tự '|'.";
        return false;
    }
    if(reader.getAddress().find('|') != string::npos){
        error = "Địa chỉ không được chứa ký tự '|'.";
        return false;
    }
    if(reader.getPhoneNumber().find('|') != string::npos){
        error = "Số điện thoại không được chứa ký tự '|'.";
        return false;
    }
    if(!isValidPhoneNumber(reader.getPhoneNumber())){
        error = "Số điện thoại phải gồm đúng 10 chữ số và bắt đầu bằng 0.";
        return false;
    }
    if(findById(reader.getId()) != nullptr){
        error = "Mã độc giả đã tồn tại.";
        return false;
    }
    insertLast(reader);
    return true;
}

bool ReaderList::updateRecord(const string& id, const Reader& reader, string& error){
    error.clear();
    Reader* existing = findById(id);
    if(existing == nullptr){
        error = "Không tìm thấy độc giả cần cập nhật.";
        return false;
    }
    if(isWhitespaceOnly(reader.getId())){
        error = "Mã độc giả không được để trống.";
        return false;
    }
    if(isWhitespaceOnly(reader.getName())){
        error = "Họ và tên độc giả không được để trống.";
        return false;
    }
    if(isWhitespaceOnly(reader.getBirth())){
        error = "Ngày sinh không được để trống.";
        return false;
    }
    if(!isValidDate(reader.getBirth())){
        error = "Ngày sinh không hợp lệ; định dạng phải là dd-MM-yyyy và ngày phải tồn tại.";
        return false;
    }
    if(isDateAfterToday(reader.getBirth())){
        error = "Ngày sinh không được sau ngày hiện tại.";
        return false;
    }
    if(isWhitespaceOnly(reader.getAddress())){
        error = "Địa chỉ không được để trống.";
        return false;
    }
    if(isWhitespaceOnly(reader.getPhoneNumber())){
        error = "Số điện thoại không được để trống.";
        return false;
    }
    if(reader.getId().find('|') != string::npos){
        error = "Mã độc giả không được chứa ký tự '|'.";
        return false;
    }
    if(reader.getName().find('|') != string::npos){
        error = "Họ và tên không được chứa ký tự '|'.";
        return false;
    }
    if(reader.getBirth().find('|') != string::npos){
        error = "Ngày sinh không được chứa ký tự '|'.";
        return false;
    }
    if(reader.getAddress().find('|') != string::npos){
        error = "Địa chỉ không được chứa ký tự '|'.";
        return false;
    }
    if(reader.getPhoneNumber().find('|') != string::npos){
        error = "Số điện thoại không được chứa ký tự '|'.";
        return false;
    }
    if(!isValidPhoneNumber(reader.getPhoneNumber())){
        error = "Số điện thoại phải gồm đúng 10 chữ số và bắt đầu bằng 0.";
        return false;
    }
    if(normalizeIdentifier(existing->getId()) != normalizeIdentifier(reader.getId())){
        error = "Không thể thay đổi mã độc giả.";
        return false;
    }
    for(ReaderNode* current = head; current != nullptr; current = current->next){
        if(&current->data != existing &&
           normalizeIdentifier(current->data.getId()) == normalizeIdentifier(reader.getId())){
            error = "Mã độc giả đã tồn tại.";
            return false;
        }
    }
    *existing = reader;
    return true;
}

bool ReaderList::removeRecordById(const string& id){
    const string normalizedId = normalizeIdentifier(id);
    ReaderNode* previous = nullptr;
    ReaderNode* current = head;
    while(current != nullptr &&
          normalizeIdentifier(current->data.getId()) != normalizedId){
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

void ReaderList::sortByColumn(int column, bool descending){
    if(column < 0 || column >= 5){
        return;
    }

    bool swapped = true;
    while(swapped){
        swapped = false;
        for(ReaderNode* current = head; current != nullptr && current->next != nullptr; current = current->next){
            const bool shouldSwap = descending
                ? readerComesAfter(current->next->data, current->data, column)
                : readerComesAfter(current->data, current->next->data, column);
            if(shouldSwap){
                Reader temporary = current->data;
                current->data = current->next->data;
                current->next->data = temporary;
                swapped = true;
            }
        }
    }
}

bool ReaderList::saveToFile(const string& filePath, string& error) const{
    error.clear();
    ofstream out(filePath.c_str());
    if(!out){
        error = "Không thể mở tệp để lưu danh sách độc giả.";
        return false;
    }

    const ReaderNode* p = head;
    while(p != NULL){
        out << p->data.getId() << "|"
            << p->data.getName() << "|"
            << p->data.getBirth() << "|"
            << p->data.getAddress() << "|"
            << p->data.getPhoneNumber() << '\n';
        p = p->next;
    }

    out.flush();
    if(!out){
        error = "Lỗi khi ghi danh sách độc giả vào tệp.";
        return false;
    }
    return true;
}

bool ReaderList::loadFromFile(const string& filePath, string& error){
    error.clear();
    ifstream in(filePath.c_str());
    if(!in){
        error = "Không tìm thấy tệp danh sách độc giả.";
        return false;
    }

    vector<Reader> loadedReaders;
    vector<string> readerIDs;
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
        bool duplicateId = false;
        if(parts.size() == 5 && !parts[0].empty()){
            const string normalizedId = normalizeIdentifier(parts[0]);
            for(const string& readerId : readerIDs){
                if(readerId == normalizedId){
                    duplicateId = true;
                    break;
                }
            }
        }
        string reason;
        if(parts.size() != 5){
            reason = "cần đúng 5 trường (Mã độc giả|Họ tên|Ngày sinh|Địa chỉ|Số điện thoại)";
        }else if(parts[0].empty()){
            reason = "Mã độc giả không được để trống";
        }else if(parts[1].empty()){
            reason = "Họ và tên không được để trống";
        }else if(parts[2].empty()){
            reason = "Ngày sinh không được để trống";
        }else if(!isValidDate(parts[2])){
            reason = "Ngày sinh không hợp lệ; định dạng phải là dd-MM-yyyy và ngày phải tồn tại";
        }else if(isDateAfterToday(parts[2])){
            reason = "Ngày sinh không được sau ngày hiện tại";
        }else if(parts[3].empty()){
            reason = "Địa chỉ không được để trống";
        }else if(parts[4].empty()){
            reason = "Số điện thoại không được để trống";
        }else if(!isValidPhoneNumber(parts[4])){
            reason = "Số điện thoại phải gồm đúng 10 chữ số và bắt đầu bằng 0";
        }else if(duplicateId){
            reason = "Mã độc giả bị trùng";
        }
        if(!reason.empty()){
            error = "Dữ liệu độc giả tại dòng " + to_string(lineNumber) + ": " + reason
                + "; danh sách cũ được giữ nguyên.";
            return false;
        }
        readerIDs.push_back(normalizeIdentifier(parts[0]));

        Reader reader;
        reader.setId(parts[0]);
        reader.setName(parts[1]);
        reader.setBirth(parts[2]);
        reader.setAddress(parts[3]);
        reader.setPhoneNumber(parts[4]);

        loadedReaders.push_back(reader);
    }

    if(in.bad()){
        error = "Lỗi khi đọc tệp độc giả; danh sách cũ được giữ nguyên.";
        return false;
    }

    clear();
    for(const Reader& reader : loadedReaders){
        insertLast(reader);
    }

    return true;
}
