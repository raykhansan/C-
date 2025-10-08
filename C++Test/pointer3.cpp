#include <iostream>
using namespace std;

int main() {
   int x=10;
   int* ptr=&x;

    cout << "Value of x: " << x << endl;            // 42
    cout << "Address of x: " << &x << endl;         // e.g., 0x61ff08
    cout << "Pointer ptr: " << ptr<< endl;         // same as &x
    cout << "Value pointed by ptr: " << *ptr<< endl; // 42
    *ptr = 100;  // changes value of x through pointer
    cout << "New value of x: " << x << endl;        // 100
    return 0;
}
