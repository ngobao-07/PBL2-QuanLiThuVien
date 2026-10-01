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
       string getBookID();
       string getTitle();
       string getAuthor();
       void input();
       void output();
};

