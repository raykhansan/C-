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
//bool search(Node* head,int key){
//Node* current_node=head;//indirect
//
//    while (current_node != NULL){//check null==flase
//        if(current_node->data==key){//first data=100check==key?
//            return true;//found true
//        }
//        current_node=current_node->next;//change location//update
//    }
//    return false;//up is not true
//}
bool search(Node* head,int key){
    Node* current_node=head;
    while (current_node!=NULL){
        if(current_node->data==key){
            return true;
        }
        current_node=current_node->next;

    }
    return false;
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
    push(&head, 12);
    cout << "After push 12:" << endl;
    print(head);

    push(&head, 200);
    cout << "After push 200:" << endl;
    print(head);

    // Append at the end
    append(&head, 300);
    cout << "After append 300:" << endl;
    print(head);
int key=12;
    int check=search(head,key);
    if(check==true){
        cout<<"We found data:"<<key<<endl;
    }
    else{
        cout<<"We not found data:"<<key<<endl;
    }
    return 0;
}
