#include <iostream>
using namespace std;

void passByValue(int &x) {
    x = x + 10;
    cout << "Inside passByValue: " << x << endl;//15
}

int main() {
    int a = 5;
    passByValue(a);
    cout << "After passByValue: " << a << endl; // a is still 5
    return 0;
}
