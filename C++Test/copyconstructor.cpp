#include <iostream>
#include <iostream>
using namespace std;
class Person{
public:
   int num1;
   int num2;
    // Parameterized constructor
    Person(int x,int y){
        num1=x;
        num2=y;
    }
    // Copy constructor
    Person(const Person &p){
       num1=p.num1;
       num2=p.num2+10;
    }
    void display(){
        cout<< "num1 :"<<","<<num1<<"num2:"<<num2<<endl;
    }
};

int main() {
Person person1( 10, 20);
Person person2=person1;
Person person3=person2;
//normal constructor
person1.display();
//Copy constructor
person2.display();
person3.display();
    return 0;
}
