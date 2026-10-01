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
       string getSlipID();
       string getBookID();
       string getReaderID();
       string getStatus();
       void input();
       void output();
};