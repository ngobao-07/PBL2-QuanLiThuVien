#include <fstream>
#include <vector>
#include "../include/ReaderList.h"
#include "../include/DateUtils.h"
#include "../include/DelimitedFileUtils.h"
#include "../include/IdentifierUtils.h"

using namespace std;

namespace{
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
    if(reader.getId().empty() || reader.getName().empty() || reader.getAddress().empty() ||
       reader.getPhoneNumber().empty() || !isValidDate(reader.getBirth())){
        error = "Thong tin doc gia khong hop le.";
        return false;
    }
    if(findById(reader.getId()) != nullptr){
        error = "Ma doc gia da ton tai.";
        return false;
    }
    insertLast(reader);
    return true;
}

bool ReaderList::updateRecord(const string& id, const Reader& reader, string& error){
    error.clear();
    Reader* existing = findById(id);
    if(existing == nullptr){
        error = "Khong tim thay doc gia can cap nhat.";
        return false;
    }
    if(reader.getId().empty() || reader.getName().empty() || reader.getAddress().empty() ||
       reader.getPhoneNumber().empty() || !isValidDate(reader.getBirth())){
        error = "Thong tin doc gia khong hop le.";
        return false;
    }
    for(ReaderNode* current = head; current != nullptr; current = current->next){
        if(&current->data != existing &&
           normalizeIdentifier(current->data.getId()) == normalizeIdentifier(reader.getId())){
            error = "Ma doc gia da ton tai.";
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

void ReaderList::sortByColumn(int column){
    if(column < 0 || column >= 5){
        return;
    }

    bool swapped = true;
    while(swapped){
        swapped = false;
        for(ReaderNode* current = head; current != nullptr && current->next != nullptr; current = current->next){
            if(readerComesAfter(current->data, current->next->data, column)){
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
        error = "Khong the mo file de luu danh sach doc gia!";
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
        error = "Loi khi ghi danh sach doc gia vao file!";
        return false;
    }
    return true;
}

bool ReaderList::loadFromFile(const string& filePath, string& error){
    error.clear();
    ifstream in(filePath.c_str());
    if(!in){
        error = "Khong tim thay file doc gia!";
        return false;
    }

    vector<Reader> loadedReaders;
    vector<string> readerIDs;
    string line;
    int lineNumber = 0;
    while(getline(in, line)){
        ++lineNumber;
        if(line.empty()){
            continue;
        }

        vector<string> parts = splitDelimitedLine(line, '|');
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
        if(parts.size() != 5 ||
           parts[0].empty() || parts[1].empty() || parts[2].empty() ||
           parts[3].empty() || parts[4].empty() || !isValidDate(parts[2]) ||
           duplicateId){
            error = "Du lieu doc gia khong hop le tai dong " + to_string(lineNumber)
                + "; danh sach cu duoc giu nguyen.";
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
        error = "Loi khi doc file doc gia; danh sach cu duoc giu nguyen.";
        return false;
    }

    clear();
    for(const Reader& reader : loadedReaders){
        insertLast(reader);
    }

    return true;
}
