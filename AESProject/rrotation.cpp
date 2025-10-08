#include <iostream>
using namespace std;

// Node structure
struct Node {
    int key;
    Node* left;
    Node* right;

    Node(int value) {
        key = value;
        left = right = nullptr;
    }
};

// Right Rotation function
Node* rightRotate(Node* y) {
    Node* x = y->left;
    Node* T2 = x->right;

    // Perform rotation
    x->right = y;
    y->left = T2;

    // Return new root
    return x;
}

// Insert into BST
Node* insert(Node* root, int key) {
    if (!root)
        return new Node(key);
    if (key < root->key)
        root->left = insert(root->left, key);
    else
        root->right = insert(root->right, key);
    return root;
}

// In-order traversal
void inOrder(Node* root) {
    if (root) {
        inOrder(root->left);
        cout << root->key << " ";
        inOrder(root->right);
    }
}

int main() {
    // Create an unbalanced tree (Left-Left case)
    Node* root = new Node(30);
    root->left = new Node(20);
    root->left->left = new Node(10);

    cout << "Before right rotation (In-order): ";

    inOrder(root);
    cout << endl;

    // Perform right rotation
    root = rightRotate(root);

    cout << "After right rotation (In-order): ";
    inOrder(root);
    cout << endl;

    return 0;
}
