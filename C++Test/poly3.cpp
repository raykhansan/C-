#include <iostream>
using namespace std;

class Calculator {
public:
    // Sum of two integers
    int sum(int a, int b) {
        return a + b;
    }

    // Sum of three integers
    int sum(int a, int b, int c) {
        return a + b + c;
    }

    // Sum of two doubles
    double sum(double a, double b) {
        return a + b;
    }
};

int main() {
    Calculator calc;

    cout << "Sum of 5 and 10: " << calc.sum(5, 10) << endl;             // int, int
    cout << "Sum of 1.5 and 2.5: " << calc.sum(1.5, 2.5) << endl;       // double, double
    cout << "Sum of 3, 4, 5: " << calc.sum(3, 4, 5) << endl;            // int, int, int

    return 0;
}
