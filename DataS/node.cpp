#include "iostream"

using namespace std;

class Node{
public:
int data;
Node* next;
};
void print(Node* node){
    while (node != NULL){
        cout<<node->data<<" ";
node =node->next;//second,third
    }
}
//no normal pointer data ->next store
//normal stored address of variable
//Node ->next->Node ->next->Node ->next->
int main(){


    Node* head = new Node();
    Node* second = new Node();
    Node* third = new Node();

    head->data = 1;
    head->next = second;

    second->data = 2;
    second->next = third;

    third->data = 3;
    third->next = NULL;

    print(head);
    return 0;
}