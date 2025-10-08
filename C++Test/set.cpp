#include <iostream>
#include <set>
using namespace std;

int main() {
    set<int> s;

    // Insert elements
    s.insert(50);
    s.insert(20);
    s.insert(40);
    s.insert(20); // Duplicate, won't be added

    // Display elements (automatically sorted)
    cout << "Set elements: ";
    for (int val : s) {
        cout << val << " ";
    }
    cout << endl;

    // Search
    if (s.find(40) != s.end())
        cout << "40 is in the set\n";
    else
        cout << "40 is not in the set\n";

    // Erase an element
    s.erase(20);
    cout << "After deleting 20: ";
    for (int val : s) {
        cout << val << " ";
    }
    cout << endl;

    return 0;
}

