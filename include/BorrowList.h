#pragma once

#include <string>
#include <vector>
#include "BorrowSlip.h"
#include "LinkedList.h"
using namespace std;

using BorrowNode = LinkedListNode<BorrowSlip>;

class BorrowList : public LinkedList<BorrowSlip>{
    public:
       vector<BorrowSlip> records() const;
       BorrowSlip* findById(const string& id);
       const BorrowSlip* findById(const string& id) const;
       bool addRecord(const BorrowSlip& slip, string& error);
       bool removeRecordById(const string& id);
       bool loadFromFile(const string& filePath, string& error);
       bool saveToFile(const string& filePath, string& error) const;
       void sortByColumn(int column, bool descending = false);

};