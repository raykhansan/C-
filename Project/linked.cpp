#include <iostream>
#include <string>
using namespace std;

class Node {
public:
    int data;
    Node* next;
};

// Function to print the linked list
void print(Node* node) {
    while (node != NULL) {
        cout << node->data << " ";
        node = node->next;
    }
    cout << endl;
}

// Insert at the beginning
void push(Node** head_ref, int newData) {
    Node* new_node = new Node();
    new_node->data = newData;
    new_node->next = *head_ref;
    *head_ref = new_node;
}

// Append at the end
void append(Node** head_ref, int newData) {
    Node* newNode = new Node();
    newNode->data = newData;
    newNode->next = NULL;

    if (*head_ref == NULL) {
        *head_ref = newNode;
        return;
    }

    Node* last = *head_ref;
    while (last->next != NULL) {
        last = last->next;
    }

    last->next = newNode;
}

int main() {
    // Creating initial list: 1 -> 2 -> 3
    Node* head = new Node();
    Node* second = new Node();
    Node* third = new Node();

    head->data = 1;
    head->next = second;

    second->data = 2;
    second->next = third;

    third->data = 3;
    third->next = NULL;

    cout << "Before push:" << endl;
    print(head);

    // Push at the beginning
    push(&head, 100);
    cout << "After push 100:" << endl;
    print(head);

    push(&head, 200);
    cout << "After push 200:" << endl;
    print(head);

    // Append at the end
    append(&head, 300);
    cout << "After append 300:" << endl;
    print(head);

    return 0;
}
