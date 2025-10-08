#include <iostream>
#include <string>
using namespace std;


class MyClass{
public:
    void realName(string x){
        name =x;

    }
    string fname(){
        return name;
    }
private:
    string name;
};
int main() {
MyClass myObject;
myObject.realName("Shwe Eain Si");
    cout<<myObject.fname();
    return 0;
}
