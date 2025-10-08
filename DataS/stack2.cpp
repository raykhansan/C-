#include <iostream>
#include <stack>
using namespace std;
int main() {
    stack<int> s;
    stack<int> t;
    s.push(10);
    s.push(20);
    s.push(30);

    t.push(30);
    t.push(44);
    cout<<"top element:"<<t.top()<<endl;
    cout<<"top element:"<<s.top()<<endl;
    s.pop();//remove 30
t.pop();
    cout << "After pop, top element: " << s.top() << endl;


    if(s.empty()){
        cout<<"Stack is empty.";
    }else{
        cout<<"Stack is not empty";
    }
    cout << s.empty();


    return 0;
}

