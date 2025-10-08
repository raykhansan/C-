#include <iostream>
using namespace std;
class Car{
private:
    int speed;// private member
public:
    // Parameterized Constructor
    Car(int s) {
        speed = s;
    }
    //getter
    int getSpeed(){
        return speed;
    }
    //setter
    void setSpeed(int s){
        speed=s;
    }
};

int main() {
Car car(10);
cout<<"Speed:"<<car.getSpeed()<<endl;
car.setSpeed(120);
    cout << "New Speed: " << car.getSpeed() << endl;
    return 0;
}
