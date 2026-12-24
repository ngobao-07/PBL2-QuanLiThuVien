#pragma once
#include <string>
#include <vector>
#include "Book.h"
#include "LinkedList.h"
using namespace std;

using BookNode = LinkedListNode<Book>;

class BookList : public LinkedList<Book>{
    public:
       vector<Book> records() const;
       Book* findById(const string& id);
       const Book* findById(const string& id) const;
       bool addRecord(const Book& book, string& error);
       bool updateRecord(const string& id, const Book& book, string& error);
       bool removeRecordById(const string& id);
       bool loadFromFile(const string& filePath, string& error);
       bool saveToFile(const string& filePath, string& error) const;
       void sortByColumn(int column, bool descending = false);

};
