#include <iostream>
using namespace std;

struct Node {
    int key;
    Node* left;
    Node* right;

    Node(int val) : key(val), left(nullptr), right(nullptr) {}
};


// Perform left rotation
Node* leftRotate(Node* x) {
    Node* y = x->right;
    Node* T2 = y->left;

    // Perform rotation
    y->left = x;
    x->right = T2;

    return y; // New root
}

// Inorder traversal
void inorder(Node* root) {
    if (root) {
        inorder(root->left);
        cout << root->key << " ";
        inorder(root->right);
    }
}

int main() {
    /*
        Original Tree:
             10
               \
                20
                  \
                   30
    */

    Node* root = new Node(10);
    root->right = new Node(20);
    root->right->right = new Node(30);

    cout << "Before rotation (inorder): ";
    inorder(root);
    cout << endl;

    root = leftRotate(root);

    cout << "After left rotation (inorder): ";
    inorder(root);
    cout << endl;

    return 0;
}
