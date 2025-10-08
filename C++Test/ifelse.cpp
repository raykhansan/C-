#include <iostream>
using namespace std;
int time=30;
int main() {
    cout << "Enter a number";
    if (time < 10) {
        cout << "Good morning.";
    } else if (time < 20) {
        cout << "Good day.";
    } else {
        cout << "Good evening.";
    }
    return 0;
}

