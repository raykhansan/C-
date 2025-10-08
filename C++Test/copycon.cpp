#include <iostream>
#include <iostream>
using namespace std;
class Person{
public:
    string name;
    int age;
    // Parameterized constructor
    Person(string x,int y){
        name=x;
        age=y;
    }
    // Copy constructor
    Person(const Person &p){
        name=p.name;
        age=p.age;
    }
    void display(){
        cout<< "Name is :"<<","<<name<<"Age:"<<age<<endl;
    }
};

int main() {
    Person person1("BEE",20);
    Person person2=person1;
//normal constructor
    person1.display();
//Copy constructor
    person2.display();
    return 0;
}
