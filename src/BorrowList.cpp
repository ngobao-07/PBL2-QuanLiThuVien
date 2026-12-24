#include "../include/BorrowList.h"
#include <fstream>
#include <vector>
#include "../include/DateUtils.h"
#include "../include/DelimitedFileUtils.h"
#include "../include/IdentifierUtils.h"

using namespace std;

namespace{
    bool borrowComesAfter(const BorrowSlip& left, const BorrowSlip& right, int column){
        string leftValue;
        string rightValue;
        if(column == 0){ leftValue = left.getSlipID(); rightValue = right.getSlipID(); }
        else if(column == 1){ leftValue = left.getReaderID(); rightValue = right.getReaderID(); }
        else if(column == 2){ leftValue = left.getBookID(); rightValue = right.getBookID(); }
        else if(column == 3){ leftValue = left.getBorrowDate(); rightValue = right.getBorrowDate(); }
        else if(column == 4){ leftValue = left.getDueDate(); rightValue = right.getDueDate(); }
        else if(column == 5){ leftValue = left.getReturnDate(); rightValue = right.getReturnDate(); }
        else { leftValue = left.getStatus(); rightValue = right.getStatus(); }

        if(column >= 3 && column <= 5){
            const string leftDate = leftValue.size() == 10
                ? leftValue.substr(6, 4) + leftValue.substr(3, 2) + leftValue.substr(0, 2)
                : leftValue;
            const string rightDate = rightValue.size() == 10
                ? rightValue.substr(6, 4) + rightValue.substr(3, 2) + rightValue.substr(0, 2)
                : rightValue;
            return leftDate > rightDate;
        }
        return normalizeIdentifier(leftValue) > normalizeIdentifier(rightValue);
    }
}

vector<BorrowSlip> BorrowList::records() const{
    vector<BorrowSlip> result;
    for(const BorrowNode* current = head; current != nullptr; current = current->next){
        result.push_back(current->data);
    }
    return result;
}

BorrowSlip* BorrowList::findById(const string& id){
    const string normalizedId = normalizeIdentifier(id);
    for(BorrowNode* current = head; current != nullptr; current = current->next){
        if(normalizeIdentifier(current->data.getSlipID()) == normalizedId){
            return &current->data;
        }
    }
    return nullptr;
}

const BorrowSlip* BorrowList::findById(const string& id) const{
    const string normalizedId = normalizeIdentifier(id);
    for(const BorrowNode* current = head; current != nullptr; current = current->next){
        if(normalizeIdentifier(current->data.getSlipID()) == normalizedId){
            return &current->data;
        }
    }
    return nullptr;
}

bool BorrowList::addRecord(const BorrowSlip& slip, string& error){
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
    if(isWhitespaceOnly(slip.getBorrowDate())){
        error = "Ngày mượn không được để trống.";
        return false;
    }
    if(!isValidDate(slip.getBorrowDate())){
        error = "Ngày mượn không hợp lệ; định dạng phải là dd-MM-yyyy và ngày phải tồn tại.";
        return false;
    }
    if(isWhitespaceOnly(slip.getDueDate())){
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
    if(!slip.getReturnDate().empty() && !isValidDate(slip.getReturnDate())){
        error = "Ngày trả không hợp lệ; định dạng phải là dd-MM-yyyy và ngày phải tồn tại.";
        return false;
    }
    if(!slip.getReturnDate().empty() && isDateBefore(slip.getReturnDate(), slip.getBorrowDate())){
        error = "Ngày trả không được trước ngày mượn.";
        return false;
    }
    if(slip.getStatus() != "Dang Muon" && slip.getStatus() != "Da Tra"){
        error = "Trạng thái phiếu chỉ được là 'Đang mượn' hoặc 'Đã trả'.";
        return false;
    }
    if(slip.getStatus() == "Dang Muon" && !slip.getReturnDate().empty()){
        error = "Phiếu 'Đang mượn' không được có ngày trả.";
        return false;
    }
    if(slip.getStatus() == "Da Tra" && slip.getReturnDate().empty()){
        error = "Phiếu 'Đã trả' phải có ngày trả.";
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
    if(slip.getBorrowDate().find('|') != string::npos ||
       slip.getDueDate().find('|') != string::npos ||
       slip.getReturnDate().find('|') != string::npos ||
       slip.getStatus().find('|') != string::npos){
        error = "Các trường ngày và trạng thái không được chứa ký tự '|'.";
        return false;
    }
    if(findById(slip.getSlipID()) != nullptr){
        error = "Mã phiếu mượn đã tồn tại.";
        return false;
    }
    insertLast(slip);
    return true;
}

bool BorrowList::removeRecordById(const string& id){
    const string normalizedId = normalizeIdentifier(id);
    BorrowNode* previous = nullptr;
    BorrowNode* current = head;
    while(current != nullptr &&
          normalizeIdentifier(current->data.getSlipID()) != normalizedId){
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

void BorrowList::sortByColumn(int column, bool descending){
    if(column < 0 || column >= 7){
        return;
    }

    bool swapped = true;
    while(swapped){
        swapped = false;
        for(BorrowNode* current = head; current != nullptr && current->next != nullptr; current = current->next){
            const bool shouldSwap = descending
                ? borrowComesAfter(current->next->data, current->data, column)
                : borrowComesAfter(current->data, current->next->data, column);
            if(shouldSwap){
                BorrowSlip temporary = current->data;
                current->data = current->next->data;
                current->next->data = temporary;
                swapped = true;
            }
        }
    }
}

bool BorrowList::saveToFile(const string& filePath, string& error) const{
    error.clear();
    ofstream out(filePath.c_str());
    if(!out){
        error = "Không thể mở tệp để lưu danh sách phiếu mượn.";
        return false;
    }

    const BorrowNode* p = head;
    while(p != NULL){
        out << p->data.getSlipID() << "|"
            << p->data.getReaderID() << "|"
            << p->data.getBookID() << "|"
            << p->data.getBorrowDate() << "|"
            << p->data.getDueDate() << "|"
            << p->data.getReturnDate() << "|"
            << p->data.getStatus() << '\n';
        p = p->next;
    }

    out.flush();
    if(!out){
        error = "Lỗi khi ghi danh sách phiếu mượn vào tệp.";
        return false;
    }
    return true;
}

bool BorrowList::loadFromFile(const string& filePath, string& error){
    error.clear();
    ifstream in(filePath.c_str());
    if(!in){
        error = "Không tìm thấy tệp danh sách phiếu mượn.";
        return false;
    }

    vector<BorrowSlip> loadedSlips;
    vector<string> slipIDs;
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
        if(parts.size() == 7 && !parts[0].empty()){
            const string normalizedId = normalizeIdentifier(parts[0]);
            for(const string& slipId : slipIDs){
                if(slipId == normalizedId){
                    duplicateId = true;
                    break;
                }
            }
        }
        string reason;
        if(parts.size() != 7){
            reason = "cần đúng 7 trường (Mã phiếu|Mã độc giả|Mã sách|Ngày mượn|Hạn trả|Ngày trả|Trạng thái)";
        }else if(parts[0].empty()){
            reason = "Mã phiếu mượn không được để trống";
        }else if(parts[1].empty()){
            reason = "Mã độc giả không được để trống";
        }else if(parts[2].empty()){
            reason = "Mã sách không được để trống";
        }else if(parts[3].empty()){
            reason = "Ngày mượn không được để trống";
        }else if(!isValidDate(parts[3])){
            reason = "Ngày mượn không hợp lệ; định dạng phải là dd-MM-yyyy và ngày phải tồn tại";
        }else if(parts[4].empty()){
            reason = "Hạn trả không được để trống";
        }else if(!isValidDate(parts[4])){
            reason = "Hạn trả không hợp lệ; định dạng phải là dd-MM-yyyy và ngày phải tồn tại";
        }else if(isDateBefore(parts[4], parts[3])){
            reason = "Hạn trả không được trước ngày mượn";
        }else if(!parts[5].empty() && !isValidDate(parts[5])){
            reason = "Ngày trả không hợp lệ; định dạng phải là dd-MM-yyyy và ngày phải tồn tại";
        }else if(!parts[5].empty() && isDateBefore(parts[5], parts[3])){
            reason = "Ngày trả không được trước ngày mượn";
        }else if(parts[6] != "Dang Muon" && parts[6] != "Da Tra"){
            reason = "Trạng thái chỉ được là 'Đang mượn' hoặc 'Đã trả'";
        }else if(parts[6] == "Dang Muon" && !parts[5].empty()){
            reason = "Phiếu 'Đang mượn' không được có ngày trả";
        }else if(parts[6] == "Da Tra" && parts[5].empty()){
            reason = "Phiếu 'Đã trả' phải có ngày trả";
        }else if(duplicateId){
            reason = "Mã phiếu mượn bị trùng";
        }
        if(!reason.empty()){
            error = "Dữ liệu phiếu mượn tại dòng " + to_string(lineNumber) + ": " + reason
                + "; danh sách cũ được giữ nguyên.";
            return false;
        }
        slipIDs.push_back(normalizeIdentifier(parts[0]));

        BorrowSlip slip;
        slip.setSlipID(parts[0]);
        slip.setReaderID(parts[1]);
        slip.setBookID(parts[2]);
        slip.setBorrowDate(parts[3]);
        slip.setDueDate(parts[4]);
        slip.setReturnDate(parts[5]);
        slip.setStatus(parts[6]);

        loadedSlips.push_back(slip);
    }

    if(in.bad()){
        error = "Lỗi khi đọc tệp phiếu mượn; danh sách cũ được giữ nguyên.";
        return false;
    }

    clear();
    for(const BorrowSlip& slip : loadedSlips){
        insertLast(slip);
    }

    return true;
}
