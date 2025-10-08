#include <iostream>
using namespace std;

enum Color { RED, BLACK };

struct Node {
    int key;
    Color color;
    Node *left, *right, *parent;

    Node(int key = 0, Color color = BLACK)
            : key(key), color(color), left(nullptr), right(nullptr), parent(nullptr) {}
};

class RBTree {
private:
    Node* root;
    Node* NIL;  // sentinel NIL node

    void leftRotate(Node* x) {
        Node* y = x->right;
        x->right = y->left;
        if (y->left != NIL) y->left->parent = x;
        y->parent = x->parent;
        if (x->parent == NIL) root = y;
        else if (x == x->parent->left) x->parent->left = y;
        else x->parent->right = y;
        y->left = x;
        x->parent = y;
    }

    void rightRotate(Node* x) {
        Node* y = x->left;
        x->left = y->right;
        if (y->right != NIL) y->right->parent = x;
        y->parent = x->parent;
        if (x->parent == NIL) root = y;
        else if (x == x->parent->right) x->parent->right = y;
        else x->parent->left = y;
        y->right = x;
        x->parent = y;
    }

    void insertFixup(Node* z) {
        while (z->parent->color == RED) {
            if (z->parent == z->parent->parent->left) {
                Node* y = z->parent->parent->right; // uncle
                if (y->color == RED) {
                    // Case 1: Uncle red
                    z->parent->color = BLACK;
                    y->color = BLACK;
                    z->parent->parent->color = RED;
                    z = z->parent->parent;
                } else {
                    if (z == z->parent->right) {
                        // Case 2: z right child
                        z = z->parent;
                        leftRotate(z);
                    }
                    // Case 3: z left child
                    z->parent->color = BLACK;
                    z->parent->parent->color = RED;
                    rightRotate(z->parent->parent);
                }
            } else {
                // Mirror case
                Node* y = z->parent->parent->left; // uncle
                if (y->color == RED) {
                    // Case 1: Uncle red
                    z->parent->color = BLACK;
                    y->color = BLACK;
                    z->parent->parent->color = RED;
                    z = z->parent->parent;
                } else {
                    if (z == z->parent->left) {
                        // Case 2: z left child
                        z = z->parent;
                        rightRotate(z);
                    }
                    // Case 3: z right child
                    z->parent->color = BLACK;
                    z->parent->parent->color = RED;
                    leftRotate(z->parent->parent);
                }
            }
        }
        root->color = BLACK;
    }

    void transplant(Node* u, Node* v) {
        if (u->parent == NIL) root = v;
        else if (u == u->parent->left) u->parent->left = v;
        else u->parent->right = v;
        v->parent = u->parent;
    }

    Node* minimum(Node* x) {
        while (x->left != NIL) x = x->left;
        return x;
    }

    Color getColor(Node* n) {
        return n == NIL ? BLACK : n->color;
    }

    void deleteFixup(Node* x) {
        while (x != root && getColor(x) == BLACK) {
            if (x == x->parent->left) {
                Node* w = x->parent->right;
                if (getColor(w) == RED) {
                    w->color = BLACK;
                    x->parent->color = RED;
                    leftRotate(x->parent);
                    w = x->parent->right;
                }
                if (getColor(w->left) == BLACK && getColor(w->right) == BLACK) {
                    w->color = RED;
                    x = x->parent;
                } else {
                    if (getColor(w->right) == BLACK) {
                        w->left->color = BLACK;
                        w->color = RED;
                        rightRotate(w);
                        w = x->parent->right;
                    }
                    w->color = x->parent->color;
                    x->parent->color = BLACK;
                    w->right->color = BLACK;
                    leftRotate(x->parent);
                    x = root;
                }
            } else {
                Node* w = x->parent->left;
                if (getColor(w) == RED) {
                    w->color = BLACK;
                    x->parent->color = RED;
                    rightRotate(x->parent);
                    w = x->parent->left;
                }
                if (getColor(w->right) == BLACK && getColor(w->left) == BLACK) {
                    w->color = RED;
                    x = x->parent;
                } else {
                    if (getColor(w->left) == BLACK) {
                        w->right->color = BLACK;
                        w->color = RED;
                        leftRotate(w);
                        w = x->parent->left;
                    }
                    w->color = x->parent->color;
                    x->parent->color = BLACK;
                    w->left->color = BLACK;
                    rightRotate(x->parent);
                    x = root;
                }
            }
        }
        x->color = BLACK;
    }

public:
    RBTree() {
        NIL = new Node();
        NIL->color = BLACK;
        NIL->left = NIL->right = NIL->parent = nullptr;
        root = NIL;
    }

    void insert(int key) {
        Node* z = new Node(key, RED);
        z->left = z->right = z->parent = NIL;

        Node* y = NIL;
        Node* x = root;

        while (x != NIL) {
            y = x;
            if (z->key < x->key) x = x->left;
            else x = x->right;
        }

        z->parent = y;
        if (y == NIL) root = z;
        else if (z->key < y->key) y->left = z;
        else y->right = z;

        insertFixup(z);
    }

    void remove(int key) {
        Node* z = root;
        while (z != NIL) {
            if (z->key == key) break;
            else if (key < z->key) z = z->left;
            else z = z->right;
        }

        if (z == NIL) {
            cout << "Key not found\n";
            return;
        }

        Node* y = z;
        Color yOriginalColor = y->color;
        Node* x;

        if (z->left == NIL) {
            x = z->right;
            transplant(z, z->right);
        } else if (z->right == NIL) {
            x = z->left;
            transplant(z, z->left);
        } else {
            y = minimum(z->right);
            yOriginalColor = y->color;
            x = y->right;
            if (y->parent == z) {
                x->parent = y;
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
        if (yOriginalColor == BLACK) {
            deleteFixup(x);
        }
    }

    void inorderHelper(Node* node) {
        if (node != NIL) {
            inorderHelper(node->left);
            cout << node->key << "(" << (node->color == RED ? "R" : "B") << ") ";
            inorderHelper(node->right);
        }
    }

    void print() {
        inorderHelper(root);
        cout << "\n";
    }
};

int main() {
    RBTree tree;
////case 4
//    tree.insert(10);
//    tree.insert(5);
//    tree.insert(15);
//    tree.insert(18);
//
//
//
//    cout << "Tree after insertions:\n";
//    tree.print();
//
//    tree.remove(5);
//    cout << "Tree after deleting 15:\n";
//    tree.print();

    //case 1
    tree.insert(10);
    tree.insert(5);
    tree.insert(20);
    tree.insert(15);
    tree.insert(25);
    tree.insert(30);

    tree.remove(5); // This will cause sibling 20 to be RED


    cout << "Tree after deleting 5:\n";
    tree.print();

    return 0;
}
