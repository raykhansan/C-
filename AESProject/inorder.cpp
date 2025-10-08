#include <iostream>
using namespace std;


struct Node{
    int data;
    Node* left;
    Node* right;
    //constructor
    Node(int val){
        data=val;
        left=right= nullptr;

    }
};
// Insert a node into the BST
Node* insert(Node* root, int key) {
    if (root == nullptr)
        return new Node(key);

    if (key < root->data)
        root->left = insert(root->left, key);
    else if (key > root->data)
        root->right = insert(root->right, key);

    return root;
}

//inorder•	Left → Root → Right
void inorder(Node* root){
    inorder(root->left);
    cout<<root->data<<"->";
    inorder(root->right);
}


int main() {
//// Insert characters

Node* root= nullptr;
   root= insert(root,50);
    insert(root, 30);
    insert(root, 70);
    insert(root, 20);
    insert(root, 40);
    insert(root, 60);
    insert(root, 80);

    cout<<"Inorder travel:";
    inorder(root);
//root = insert(root, 'M');
//insert(root, 'B');
//insert(root, 'Q');
//insert(root, 'A');
//insert(root, 'C');
//insert(root, 'O');
//insert(root, 'Z');
//
//cout << "Inorder Traversal: ";
//inorder(root);  // Should print: A B C M O Q Z
//cout << endl
}