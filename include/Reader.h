#include <string>

using namespace std;

class Reader{
    private:
       string id;
       string name;
       string birth;
       string address;
       string phoneNumber;
    public:
       Reader();
       string getId();
       string getName();
       void input();
       void output();
};