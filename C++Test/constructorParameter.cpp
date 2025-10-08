#include <iostream>
using namespace std;
class Person{
    string name;
    int age;
public:
    // Parameterized constructor
    Person (string x,int y){
        name=x;
        age=y;
    }
    void  display(){
        cout << name << " is " << age << " years old." << endl;
    }
};


int main() {

Person p1("Alice",34);
p1.display();
    return 0;
}

