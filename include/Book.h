#pragma once

#include <string>

using namespace std;

class Book{
    private:
       string bookID;
       string title;
       string author;
       string category;
       int quantity;
       int availableQuantity;
    public:
       Book();
       string getBookID() const;
       string getTitle() const;
       string getAuthor() const;
       string getCategory() const;
       int getQuantity() const;
       int getAvailableQuantity() const;
       void setBookID(const string& id);
       void setTitle(const string& value);
       void setAuthor(const string& value);
       void setCategory(const string& value);
       void setQuantity(int value);
       void setAvailableQuantity(int value);
};
