#include <iostream>
using namespace std;

int main() {
    int x;

    cout << "Enter numbers (enter 5 to stop): ";
    cin >> x;

    while (x != 5) {//not equal to
        cout << "You entered: " << x << endl;
        cout << "Enter another number: ";
        cin >> x;
    }

    cout << "You entered 5. Loop stopped." << endl;
    return 0;
}
