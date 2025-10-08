#include <iostream>
#include <queue>
using namespace std;

int main() {
    queue<int> q;

    q.push(10);
    q.push(20);
    q.push(30);



    cout << "Front element: " << q.front() << endl;
    cout << "Rear element: " << q.back() << endl;


    q.pop();  // removes 10


    cout << "After one pop:\n";
    cout << "Front element: " << q.front() << endl;
    cout << "Rear element: " << q.back() << endl;

    if (q.empty())
        cout << "Queue is empty\n";
    else
        cout << "Queue is not empty\n";

    return 0;
}

