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
       string getBirth();
       string getAddress();
       string getPhoneNumber();
       void setId(const string& value);
       void setName(const string& value);
       void setBirth(const string& value);
       void setAddress(const string& value);
       void setPhoneNumber(const string& value);
       void input();
       void output();
};