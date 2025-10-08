#include <iostream>
using namespace std;

// Define the node structure
struct Node {
    int data;
    Node* left;
    Node* right;

    Node(int val) {
        data = val;
        left = right = nullptr;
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

// Postorder traversal: Left → Right → Root
void postorder(Node* root) {
    if (root == nullptr)
        return;

    postorder(root->left);         // Visit left child
    postorder(root->right);        // Visit right child
    cout << root->data << " ";     // Visit current node (root)
}

int main() {
    Node* root = nullptr;

    // Insert values
    root = insert(root, 50);
    insert(root, 30);
    insert(root, 70);
    insert(root, 20);
    insert(root, 40);
    insert(root, 60);
    insert(root, 80);

    cout << "Postorder Traversal: ";
    postorder(root);//20 40 30 60 80 70 50
    cout << endl;

    return 0;
}
