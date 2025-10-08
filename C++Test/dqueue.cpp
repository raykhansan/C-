#include <iostream>
#include <deque>
using namespace std;

int main() {
    deque<int> dq;

    // Insert elements at the back
    dq.push_back(10);  // [10]
    dq.push_back(20);  // [10, 20]
    dq.push_back(30);

    // Insert elements at the front
    dq.push_front(5);  // [5, 10, 20]


    // Print front and back
    cout << "Front element: " << dq.front() << endl;  // 5
    cout << "Back element: " << dq.back() << endl;    // 20

    // Remove elements from the front
    dq.pop_front();     // [10, 20]


    // Remove elements from the back
    dq.pop_back();      // [10]


    // Check if deque is empty
    cout << "Deque size: " << dq.size() << endl;      // 1

    return 0;
}
