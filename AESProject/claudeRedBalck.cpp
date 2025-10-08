#include <iostream>
#include <queue>
using namespace std;

enum Color { RED, BLACK };

struct Node {
    int data;
    Color color;
    Node* left;
    Node* right;
    Node* parent;

    Node(int data) : data(data), color(RED), left(nullptr), right(nullptr), parent(nullptr) {}
};

class RedBlackTree {
private:
    Node* root;
    Node* NIL; // Sentinel node representing all leaves

public:
    RedBlackTree() {
        NIL = new Node(0);
        NIL->color = BLACK;
        root = NIL;
    }

    // Left Rotation
    void leftRotate(Node* x) {
        Node* y = x->right;        // Set y
        x->right = y->left;        // Turn y's left subtree into x's right subtree

        if (y->left != NIL)
            y->left->parent = x;

        y->parent = x->parent;     // Link x's parent to y

        if (x->parent == NIL)      // x was root
            root = y;
        else if (x == x->parent->left)
            x->parent->left = y;
        else
            x->parent->right = y;

        y->left = x;               // Put x on y's left
        x->parent = y;
    }

    // Right Rotation
    void rightRotate(Node* y) {
        Node* x = y->left;         // Set x
        y->left = x->right;        // Turn x's right subtree into y's left subtree

        if (x->right != NIL)
            x->right->parent = y;

        x->parent = y->parent;     // Link y's parent to x

        if (y->parent == NIL)      // y was root
            root = x;
        else if (y == y->parent->right)
            y->parent->right = x;
        else
            y->parent->left = x;

        x->right = y;              // Put y on x's right
        y->parent = x;
    }

    // Insert a node
    void insert(int data) {
        Node* newNode = new Node(data);
        newNode->left = NIL;
        newNode->right = NIL;

        Node* parent = NIL;
        Node* current = root;

        // Find the correct position for insertion
        while (current != NIL) {
            parent = current;
            if (newNode->data < current->data)
                current = current->left;
            else
                current = current->right;
        }

        newNode->parent = parent;

        if (parent == NIL)         // Tree was empty
            root = newNode;
        else if (newNode->data < parent->data)
            parent->left = newNode;
        else
            parent->right = newNode;

        newNode->color = RED;      // New nodes are always red
        insertFixup(newNode);      // Fix any violations
    }

    // Fix violations after insertion
    void insertFixup(Node* z) {
        while (z->parent->color == RED) {
            if (z->parent == z->parent->parent->left) {
                Node* uncle = z->parent->parent->right;

                // Case 1: Uncle is red
                if (uncle->color == RED) {
                    z->parent->color = BLACK;
                    uncle->color = BLACK;
                    z->parent->parent->color = RED;
                    z = z->parent->parent;
                }
                else {
                    // Case 2: Uncle is black, z is right child
                    if (z == z->parent->right) {
                        z = z->parent;
                        leftRotate(z);
                    }
                    // Case 3: Uncle is black, z is left child
                    z->parent->color = BLACK;
                    z->parent->parent->color = RED;
                    rightRotate(z->parent->parent);
                }
            }
            else {
                // Mirror image of above cases
                Node* uncle = z->parent->parent->left;

                if (uncle->color == RED) {
                    z->parent->color = BLACK;
                    uncle->color = BLACK;
                    z->parent->parent->color = RED;
                    z = z->parent->parent;
                }
                else {
                    if (z == z->parent->left) {
                        z = z->parent;
                        rightRotate(z);
                    }
                    z->parent->color = BLACK;
                    z->parent->parent->color = RED;
                    leftRotate(z->parent->parent);
                }
            }
        }
        root->color = BLACK;       // Root is always black
    }

    // Search for a value
    Node* search(int data) {
        Node* current = root;
        while (current != NIL && current->data != data) {
            if (data < current->data)
                current = current->left;
            else
                current = current->right;
        }
        return current;
    }

    // Print tree (inorder traversal)
    void inorder(Node* node) {
        if (node != NIL) {
            inorder(node->left);
            cout << node->data << "(" << (node->color == RED ? "R" : "B") << ") ";
            inorder(node->right);
        }
    }

    void printInorder() {
        inorder(root);
        cout << endl;
    }

    Node* getRoot() { return root; }
    Node* getNIL() { return NIL; }
};