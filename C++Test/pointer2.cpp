#include <iostream>
using namespace std;

int main() {
    int n = 10;

    void* p1;       // void pointer
    int* p2 = &n;   // int pointer pointing to n

    p1 = p2;        // assign int pointer to void pointer

    // To modify n, cast p1 back to int* and dereference it
    (*(int*)p1) += 1;

    cout << "Value of n: " << n << endl;  // Output: 11

    return 0;
}
