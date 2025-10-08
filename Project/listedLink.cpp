#include <iostream>
#include <string>
using namespace std;

class Node {
public:
    int data;
    Node* next;
};

void print(Node* node) {
    while (node != NULL) {
        cout << node->data << " ";
        node = node->next;
    }
    cout << endl;
}
void push(Node** head_ref, int newData) {
    Node* new_node = new Node();
    new_node->data = newData;
    new_node->next = *head_ref;
    *head_ref = new_node;
}



void append(Node** head_ref, int newData) {
    Node* newNode = new Node();//
    Node* last = *head_ref;
    newNode->data = newData;

    newNode->next = NULL;
    if (*head_ref == NULL) {
        *head_ref = newNode;
        return;

    }
    while (last->next != NULL) {
        last = last->next;

    }
    last->next = newNode;
    return;
}

int main() {
    Node* head = NULL;
    Node* second = NULL;
    Node* third = NULL;

    head = new Node();
    second = new Node();
    third = new Node();

    head->data = 1;
    head->next = second; // FIX: use ->next

    second->data = 2;
    second->next = third;

    third->data = 3;
    third->next = NULL;

    cout << "Before push:" << endl;
    print(head);

    push(&head, 100);

    cout << "After push:" << endl; // FIX: label correctly
    print(head);
    push(&head, 200);


    cout << "After push:" << endl; // FIX: label correctly
    print(head);

    append(&head, 300);
    cout << "After append:" << endl; // FIX: label correctly
    print(head);
    return 0;
}
