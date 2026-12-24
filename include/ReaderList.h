#pragma once

#include <string>
#include <vector>
#include "Reader.h"
#include "LinkedList.h"

using namespace std;

using ReaderNode = LinkedListNode<Reader>;

class ReaderList : public LinkedList<Reader>{
    public:
       vector<Reader> records() const;
       Reader* findById(const string& id);
       const Reader* findById(const string& id) const;
       bool addRecord(const Reader& reader, string& error);
       bool updateRecord(const string& id, const Reader& reader, string& error);
       bool removeRecordById(const string& id);
       bool loadFromFile(const string& filePath, string& error);
       bool saveToFile(const string& filePath, string& error) const;
       void sortByColumn(int column, bool descending = false);

};