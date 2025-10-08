#include <iostream>
#include <stack>
using namespace std;
int main() {
   stack<int> s;
   s.push(10);
   s.push(20);
   s.push(30);
cout<<"top element:"<<s.top()<<endl;
s.pop();//remove 30
if(s.empty()){
    cout<<"Stack is empty.";
}else{
    cout<<"Stack is not empty";
}
    cout << s.empty();
    return 0;
}

