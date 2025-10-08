#include <iostream>
#include <string>
using namespace std;
class Car{
public:
    string band;
    int year;
    // Parameterized constructor
    Car(string x,int y){
        band=x;
        year=y;
    }
    void display(){
        cout<< "Band:"<<band<<","<<"Year:"<<year;
    }
};
int main() {
Car car("BMW",2025);
car.display();

    return 0;
}
