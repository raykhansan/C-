#include <iostream>
using namespace std;
#define SIZE 5
class Queue {
private:
    int arr[SIZE];
    int front,rear;
public:
    Queue() {
        front=-1;
     rear=-1;
    }
void enqueue(int value){
        if(rear==SIZE-1){
            cout << "Queue Overflow\n";
            return;
        }
        if(rear==-1){
            front=0;
        }rear++;
       arr[rear=value];
       cout<<value<< " enqueued to queue.\n";
    }


    // Dequeue: Remove element from front
    void dequeue() {
        if (front == -1 || front > rear) {
            cout << "Queue Underflow\n";
            return;
        }
        cout << arr[front] << " dequeued from queue.\n";
        front++;
    }

    void dequeue(){

    }


    // Display queue
    void display() {
        if (front == -1 || front > rear) {
            cout << "Queue is empty\n";
            return;
        }
        cout << "Queue: ";
        for (int i = front; i <= rear; i++) {
            cout << arr[i] << " ";
        }
        cout << endl;
    }
};
int main() {
    Queue q;
    q.enqueue(10); // adds 10
    q.enqueue(20); // adds 20
    q.enqueue(30); // adds 30
    q.enqueue(40);//add 40
    q.display();   // shows: 10 20 30 40

    q.dequeue();   // removes 10
    q.display();   // shows: 20 30

    q.dequeue();   // removes 20
    q.display();   // shows: 30

    q.dequeue();   // removes 30
    q.display();   // shows: empty
}
