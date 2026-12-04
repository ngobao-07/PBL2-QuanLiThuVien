#include "../include/Book.h"

Book::Book(){
    bookID = "";
    title = "";
    author = "";
    category = "";
    quantity = 0;
    availableQuantity = 0;
}

string Book::getBookID() const{
    return bookID;
}

string Book::getTitle() const{
    return title;
}

string Book::getAuthor() const{
    return author;
}

string Book::getCategory() const{
    return category;
}

int Book::getQuantity() const{
    return quantity;
}

int Book::getAvailableQuantity() const{
    return availableQuantity;
}

void Book::setBookID(const string& id){
    bookID = id;
}

void Book::setTitle(const string& value){
    title = value;
}

void Book::setAuthor(const string& value){
    author = value;
}

void Book::setCategory(const string& value){
    category = value;
}

void Book::setQuantity(int value){
    quantity = value;
}

void Book::setAvailableQuantity(int value){
    availableQuantity = value;
}
