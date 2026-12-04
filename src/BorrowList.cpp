#include "../include/BorrowList.h"
#include <fstream>
#include <vector>
#include "../include/DateUtils.h"
#include "../include/DelimitedFileUtils.h"
#include "../include/IdentifierUtils.h"

using namespace std;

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
    if(slip.getSlipID().empty() || slip.getReaderID().empty() || slip.getBookID().empty() ||
       !isValidDate(slip.getBorrowDate()) || !isValidDate(slip.getDueDate()) ||
       isDateBefore(slip.getDueDate(), slip.getBorrowDate()) ||
       (!slip.getReturnDate().empty() &&
        (!isValidDate(slip.getReturnDate()) || isDateBefore(slip.getReturnDate(), slip.getBorrowDate()))) ||
       !((slip.getStatus() == "Dang Muon" && slip.getReturnDate().empty()) ||
         (slip.getStatus() == "Da Tra" && !slip.getReturnDate().empty()))){
        error = "Thong tin phieu muon khong hop le.";
        return false;
    }
    if(findById(slip.getSlipID()) != nullptr){
        error = "Ma phieu muon da ton tai.";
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

bool BorrowList::saveToFile(const string& filePath, string& error) const{
    error.clear();
    ofstream out(filePath.c_str());
    if(!out){
        error = "Khong the mo file de luu danh sach phieu muon!";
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
        error = "Loi khi ghi danh sach phieu muon vao file!";
        return false;
    }
    return true;
}

bool BorrowList::loadFromFile(const string& filePath, string& error){
    error.clear();
    ifstream in(filePath.c_str());
    if(!in){
        error = "Khong tim thay file phieu muon!";
        return false;
    }

    vector<BorrowSlip> loadedSlips;
    vector<string> slipIDs;
    string line;
    int lineNumber = 0;
    while(getline(in, line)){
        ++lineNumber;
        if(line.empty()){
            continue;
        }

        vector<string> parts = splitDelimitedLine(line, '|');
        const bool validDates = parts.size() == 7 &&
            isValidDate(parts[3]) &&
            isValidDate(parts[4]) &&
            (parts[5].empty() || isValidDate(parts[5])) &&
            !isDateBefore(parts[4], parts[3]) &&
            (parts[5].empty() || !isDateBefore(parts[5], parts[3]));
        const bool validStatus = parts.size() == 7 &&
            ((parts[6] == "Dang Muon" && parts[5].empty()) ||
             (parts[6] == "Da Tra" && !parts[5].empty()));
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
        if(parts.size() != 7 ||
           parts[0].empty() || parts[1].empty() || parts[2].empty() ||
           !validDates || !validStatus || duplicateId){
            error = "Du lieu phieu muon khong hop le tai dong " + to_string(lineNumber)
                + "; danh sach cu duoc giu nguyen.";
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
        error = "Loi khi doc file phieu muon; danh sach cu duoc giu nguyen.";
        return false;
    }

    clear();
    for(const BorrowSlip& slip : loadedSlips){
        insertLast(slip);
    }

    return true;
}
