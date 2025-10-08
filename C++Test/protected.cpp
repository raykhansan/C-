#include <iostream>
using namespace std;
class Parent{
protected:
    int data;
};
class Child:public Parent{
public:
    void setData(int d){
        data=d;
    }
    void print(){
        cout<<"protected data is :"<<data<<endl;
    }
};
int main() {
    int proData;
    Child child;
    cout<<"please enter data";
    cin>>proData;
    child.setData(proData);
    child.print();

    return 0;
}

