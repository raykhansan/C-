#include <iostream>
#include <string>
using namespace std;

// Base class
class Animal{
public:
    void animalSound(){
        cout<<"Animal sonund";
    }
};

// Derived class
class Pig:public Animal{
public:
    void animalSound(){
        cout<<"pe pe";
    }
};

// Derived class
class Dog : public Animal {
public:
    void animalSound() {
        cout << "The dog says: bow wow \n";
    }
};

int main() {
    Animal myAnimal;
    Pig myPig;
    Dog myDog;

    myAnimal.animalSound();
    myPig.animalSound();
    myDog.animalSound();
    return 0;
}
