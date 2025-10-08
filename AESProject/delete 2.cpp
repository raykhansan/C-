#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;

    Node(int value) {
        data = value;
        left = right = nullptr;
    }
};

// Helper to find minimum value node in right subtree
Node* findMin(Node* root) {
    while (root && root->left != nullptr)
        root = root->left;
    return root;
}
Node* findMax(Node* root){
    while (root && root->right != nullptr)
        root=root->right;
    return root;
}
// Delete function
Node* deleteNode(Node* root, int key) {
    if (root == nullptr) return root;

    if (key < root->data) {
        root->left = deleteNode(root->left, key);
    }
    else if (key > root->data) {
        root->right = deleteNode(root->right, key);
    }
    else {
        // Case 1 & 2: Node with 0 or 1 child
        if (root->left == nullptr) {
            Node* temp = root->right;
            delete root;
            return temp;
        }
        else if (root->right == nullptr) {
            Node* temp = root->left;
            delete root;
            return temp;
        }


        // Case 3: Node with 2 children
        Node* temp = findMin(root->right); // Inorder successor
        root->data = temp->data;
        root->right = deleteNode(root->right, temp->data);
    }
    return root;
}

// Inorder traversal
void inorder(Node* root) {
    if (root == nullptr) return;
    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

// Example usage
int main() {

    Node* root = new Node(50);
    root->left = new Node(30);

    root->right = new Node(70);

    root->left->left = new Node(60);
    root->left->right = new Node(65);
    root->right->right = new Node(90);



    cout << "Original Tree (inorder): ";
    inorder(root);
    cout << "\nDeleting 3...\n";

    root = deleteNode(root, 3);

    cout << "Updated Tree (inorder): ";
    inorder(root);
    return 0;
}