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
       string getCategory();
       int getQuantity();
       int getAvailableQuantity();
       void setBookID(const string& id);
       void setTitle(const string& value);
       void setAuthor(const string& value);
       void setCategory(const string& value);
       void setQuantity(int value);
       void setAvailableQuantity(int value);
       void input();
       void output();
};

