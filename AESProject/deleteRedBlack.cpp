#include <iostream>
using namespace std;

enum Color { RED, BLACK };

struct Node {
    int data;
    Color color;
    Node *left, *right, *parent;

    Node(int data): data(data), color(RED), left(nullptr), right(nullptr), parent(nullptr) {}
};

class RedBlackTree {
    Node* root;

    void rotateLeft(Node* &pt) {
        Node* rightChild = pt->right;
        pt->right = rightChild->left;
        if (pt->right != nullptr) pt->right->parent = pt;
        rightChild->parent = pt->parent;
        if (pt->parent == nullptr) root = rightChild;
        else if (pt == pt->parent->left) pt->parent->left = rightChild;
        else pt->parent->right = rightChild;
        rightChild->left = pt;
        pt->parent = rightChild;
    }

    void rotateRight(Node* &pt) {
        Node* leftChild = pt->left;
        pt->left = leftChild->right;
        if (pt->left != nullptr) pt->left->parent = pt;
        leftChild->parent = pt->parent;
        if (pt->parent == nullptr) root = leftChild;
        else if (pt == pt->parent->left) pt->parent->left = leftChild;
        else pt->parent->right = leftChild;
        leftChild->right = pt;
        pt->parent = leftChild;
    }

    void fixInsert(Node* &pt) {
        Node* parent = nullptr;
        Node* grandparent = nullptr;

        while (pt != root && pt->color == RED && pt->parent->color == RED) {
            parent = pt->parent;
            grandparent = parent->parent;

            if (parent == grandparent->left) {
                Node* uncle = grandparent->right;

                if (uncle && uncle->color == RED) {
                    grandparent->color = RED;
                    parent->color = BLACK;
                    uncle->color = BLACK;
                    pt = grandparent;
                } else {
                    if (pt == parent->right) {
                        rotateLeft(parent);
                        pt = parent;
                        parent = pt->parent;
                    }
                    rotateRight(grandparent);
                    swap(parent->color, grandparent->color);
                    pt = parent;
                }
            } else {
                Node* uncle = grandparent->left;

                if (uncle && uncle->color == RED) {
                    grandparent->color = RED;
                    parent->color = BLACK;
                    uncle->color = BLACK;
                    pt = grandparent;
                } else {
                    if (pt == parent->left) {
                        rotateRight(parent);
                        pt = parent;
                        parent = pt->parent;
                    }
                    rotateLeft(grandparent);
                    swap(parent->color, grandparent->color);
                    pt = parent;
                }
            }
        }
        root->color = BLACK;
    }

    void transplant(Node* u, Node* v) {
        if (u->parent == nullptr) root = v;
        else if (u == u->parent->left) u->parent->left = v;
        else u->parent->right = v;
        if (v != nullptr) v->parent = u->parent;
    }

    Node* minimum(Node* node) {
        while (node->left != nullptr) node = node->left;
        return node;
    }

    Color getColor(Node* node) {
        return node == nullptr ? BLACK : node->color;
    }

    void fixDelete(Node* x) {
        while (x != root && getColor(x) == BLACK) {
            if (x == x->parent->left) {
                Node* w = x->parent->right;

                // Case 3a: Sibling RED
                if (getColor(w) == RED) {
                    w->color = BLACK;
                    x->parent->color = RED;
                    rotateLeft(x->parent);
                    w = x->parent->right;
                }

                // Case 3b: Sibling and both nephews BLACK
                if (getColor(w->left) == BLACK && getColor(w->right) == BLACK) {
                    w->color = RED;
                    x = x->parent; // move double black up
                } else {
                    // Case 3c: Left Red, Right Black
                    if (getColor(w->right) == BLACK) {
                        if (w->left) w->left->color = BLACK;
                        w->color = RED;
                        rotateRight(w);
                        w = x->parent->right;
                    }

                    // Case 3d: Right Red
                    w->color = x->parent->color;
                    x->parent->color = BLACK;
                    if (w->right) w->right->color = BLACK;
                    rotateLeft(x->parent);
                    x = root;
                }
            } else {
                // Mirror image for right child (same logic, flip directions)
                Node* w = x->parent->left;

                if (getColor(w) == RED) {
                    w->color = BLACK;
                    x->parent->color = RED;
                    rotateRight(x->parent);
                    w = x->parent->left;
                }

                if (getColor(w->left) == BLACK && getColor(w->right) == BLACK) {
                    w->color = RED;
                    x = x->parent;
                } else {
                    if (getColor(w->left) == BLACK) {
                        if (w->right) w->right->color = BLACK;
                        w->color = RED;
                        rotateLeft(w);
                        w = x->parent->left;
                    }

                    w->color = x->parent->color;
                    x->parent->color = BLACK;
                    if (w->left) w->left->color = BLACK;
                    rotateRight(x->parent);
                    x = root;
                }
            }
        }

        if (x) x->color = BLACK;
    }

public:
    RedBlackTree() : root(nullptr) {}

    void insert(int data) {
        Node* pt = new Node(data);
        Node* parent = nullptr;
        Node* current = root;

        while (current != nullptr) {
            parent = current;
            if (pt->data < current->data)
                current = current->left;
            else
                current = current->right;
        }

        pt->parent = parent;
        if (parent == nullptr)
            root = pt;
        else if (pt->data < parent->data)
            parent->left = pt;
        else
            parent->right = pt;

        fixInsert(pt);
    }

    void inorderHelper(Node* root) {
        if (root == nullptr)
            return;
        inorderHelper(root->left);
        cout << root->data << (root->color == RED ? "R " : "B ");
        inorderHelper(root->right);
    }

    void inorder() {
        inorderHelper(root);
        cout << endl;
    }

    void deleteValue(int data) {
        deleteNode(data);
    }

    void deleteNode(int data) {
        Node* node = root;
        Node* z = nullptr;
        while (node != nullptr) {
            if (node->data == data) z = node;
            if (data < node->data) node = node->left;
            else node = node->right;
        }
        if (z == nullptr) return;

        Node* y = z;
        Node* x;
        Color yOriginalColor = y->color;

        if (z->left == nullptr) {
            x = z->right;
            transplant(z, z->right);
        } else if (z->right == nullptr) {
            x = z->left;
            transplant(z, z->left);
        } else {
            y = minimum(z->right);
            yOriginalColor = y->color;
            x = y->right;
            if (y->parent == z) {
                if (x) x->parent = y;
            } else {
                transplant(y, y->right);
                y->right = z->right;
                y->right->parent = y;
            }
            transplant(z, y);
            y->left = z->left;
            y->left->parent = y;
            y->color = z->color;
        }
        delete z;
        if (yOriginalColor == BLACK)
            fixDelete(x);
    }
};

int main() {
    RedBlackTree tree;

    tree.insert(20);
    tree.insert(10);
    tree.insert(30);
    tree.insert(25);
    tree.insert(40);
    cout << "Inorder before deletion:\n";
    tree.inorder();

    tree.deleteValue(20);

    cout << "Inorder after deletion:\n";
    tree.inorder();

    return 0;
}
