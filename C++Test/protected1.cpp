#include <iostream>
using namespace std;

class Base{
protected:
    int protectedVar;

};

class Derived : public Base{
public:
    void accessProtected(int p){
        protectedVar=p;
    }
    void show(){
        cout<<"protected is"<<protectedVar;
    }
};

int main() {
   Derived d;
   int proProtected;
   cout<<"Enter data";
   cin>>proProtected;
   d.accessProtected(proProtected);// OK: access from derived class
    d.show();
   // cout << d.protectedVar; // ❌ Error: can't access protected member directly
    return 0;
}
