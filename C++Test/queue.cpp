#include <iostream>
#include <queue>
using namespace std;

int main() {
    queue<int> q;
   queue <int> p;

    q.push(10);
    q.push(20);
    q.push(30);
    p.push(1);
    p.push(2);

    cout << "Front element: " << q.front() << endl;
    cout << "Rear element: " << q.back() << endl;
    cout << "Front element: " << p.front() << endl;
    cout << "Rear element: " << p.back() << endl;

    q.pop();  // removes 10
    p.pop();//rm 1

    cout << "After one pop:\n";
    cout << "Front element: " << q.front() << endl;
    cout << "Rear element: " << q.back() << endl;

    if (q.empty())
        cout << "Queue is empty\n";
    else
        cout << "Queue is not empty\n";

    return 0;
}

