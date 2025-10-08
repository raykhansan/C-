#include <iostream>
using namespace std;

enum Color { RED, BLACK };

struct Node {
    int data;
    bool color;
    Node *left, *right, *parent;

    Node(int data) : data(data), color(RED), left(nullptr), right(nullptr), parent(nullptr) {}
};





class RedBlackTree {
private:
    Node* root;

    void rotateLeft(Node* &x) {
        Node* y = x->right;
        x->right = y->left;
        if (y->left != nullptr) y->left->parent = x;
        y->parent = x->parent;
        if (x->parent == nullptr) root = y;
        else if (x == x->parent->left) x->parent->left = y;
        else x->parent->right = y;
        y->left = x;
        x->parent = y;
    }

    void rightRotate(Node* &root, Node* x) {
        Node* y = x->left;         // y is the left child of x
        x->left = y->right;        // y's right subtree becomes x's left subtree

        if (y->right != nullptr)
            y->right->parent = x;  // Update parent pointer of y's right child

        y->parent = x->parent;     // y takes x's parent

        if (x->parent == nullptr)
            root = y;              // if x was root, now y becomes root
        else if (x == x->parent->left)
            x->parent->left = y;
        else
            x->parent->right = y;

        y->right = x;              // x becomes right child of y
        x->parent = y;
    }
    void insert(Node* &root, int data) {
        // Step 1: Create new node
        Node* pt = new Node(data);
        pt->color = RED;
        pt->left = pt->right = pt->parent = nullptr;

        // Step 2: Standard BST insertion
        Node* y = nullptr;
        Node* x = root;

        while (x != nullptr) {
            y = x;
            if (pt->data < x->data)
                x = x->left;
            else
                x = x->right;
        }

        // Set parent
        pt->parent = y;

        // Insert node
        if (y == nullptr) {
            root = pt; // Tree was empty
        } else if (pt->data < y->data) {
            y->left = pt;
        } else {
            y->right = pt;
        }

        // Step 3: Fix Red-Black Tree violations
        fixInsert(root, pt);
    }


    void fixInsert(Node* &z) {
        while (z->parent && z->parent->color == RED) {
            Node* grandparent = z->parent->parent;
            if (z->parent == grandparent->left) {
                Node* uncle = grandparent->right;
                if (uncle && uncle->color == RED) {
                    z->parent->color = BLACK;
                    uncle->color = BLACK;
                    grandparent->color = RED;
                    z = grandparent;
                } else {
                    if (z == z->parent->right) {
                        z = z->parent;
                        rotateLeft(z);
                    }
                    z->parent->color = BLACK;
                    grandparent->color = RED;
                    rotateRight(grandparent);
                }
            } else {
                Node* uncle = grandparent->left;
                if (uncle && uncle->color == RED) {
                    z->parent->color = BLACK;
                    uncle->color = BLACK;
                    grandparent->color = RED;
                    z = grandparent;
                } else {
                    if (z == z->parent->left) {
                        z = z->parent;
                        rotateRight(z);
                    }
                    z->parent->color = BLACK;
                    grandparent->color = RED;
                    rotateLeft(grandparent);
                }
            }
        }
        root->color = BLACK;
    }

public:
    RedBlackTree() : root(nullptr) {}

    void insert(int data) {
        Node* newNode = new Node(data);
        Node* y = nullptr;
        Node* x = root;

        while (x != nullptr) {
            y = x;
            if (newNode->data < x->data) x = x->left;
            else x = x->right;
        }

        newNode->parent = y;
        if (y == nullptr) root = newNode;
        else if (newNode->data < y->data) y->left = newNode;
        else y->right = newNode;

        fixInsert(newNode);
    }

    void inorderHelper(Node* node) {
        if (node == nullptr) return;
        inorderHelper(node->left);
        cout << node->data << (node->color == RED ? " (R) " : " (B) ");
        inorderHelper(node->right);
    }

    void inorder() {
        inorderHelper(root);
        cout << endl;
    }
};

int main() {
    RedBlackTree rbt;

    int values[] = {10, 20, 30, 15, 25, 5, 1};
    for (int val : values) {
        rbt.insert(val);
    }

    cout << "Inorder Traversal of Red-Black Tree:\n";
    rbt.inorder();

    return 0;
}
