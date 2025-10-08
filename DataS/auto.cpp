#include <iostream>
#include <vector>

using namespace std;

int main() {
    // Initialize a vector of integers
    vector<int> numbers = {1, 2, 3, 4, 5};

    // Loop to double each number in the vector
    for (auto& num : numbers) {
        num *= 2;  // Doubling each number in the vector
        cout << num << " ";
    }

//    // Loop to print the modified numbers
//    for (auto num : numbers) {
//        cout << num << " ";  // Prints: 2 4 6 8 10
//    }
    cout << endl;

    return 0;
}
