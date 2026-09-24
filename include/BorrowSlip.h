#include <string>

using namespace std;

class BorrowSlip{
    private:
       string slipID;
       string bookID;
       string readerID;
       string borrowDate;
       string dueDate;
       string returnDate;
       string status;
    public:
       BorrowSlip();
       void input();
       void output();
};