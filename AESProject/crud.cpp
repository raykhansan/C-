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
    Node* NIL;

    void initializeNIL() {
        NIL = new Node(0);
        NIL->color = BLACK;
        NIL->left = NIL->right = NIL->parent = nullptr;
    }

    void rotateLeft(Node* &x) {
        Node* y = x->right;
        x->right = y->left;
        if (y->left != NIL)
            y->left->parent = x;
        y->parent = x->parent;

        if (x->parent == NIL)
            root = y;
        else if (x == x->parent->left)
            x->parent->left = y;
        else
            x->parent->right = y;

        y->left = x;
        x->parent = y;
    }

    void rotateRight(Node* &x) {
        Node* y = x->left;
        x->left = y->right;
        if (y->right != NIL)
            y->right->parent = x;
        y->parent = x->parent;

        if (x->parent == NIL)
            root = y;
        else if (x == x->parent->right)
            x->parent->right = y;
        else
            x->parent->left = y;

        y->right = x;
        x->parent = y;
    }

    void fixInsert(Node* &pt) {
        Node *parent = NIL, *grandparent = NIL;

        while (pt->parent->color == RED) {
            parent = pt->parent;
            grandparent = parent->parent;

            if (parent == grandparent->left) {
                Node* uncle = grandparent->right;

                if (uncle->color == RED) {
                    parent->color = BLACK;
                    uncle->color = BLACK;
                    grandparent->color = RED;
                    pt = grandparent;
                } else {
                    if (pt == parent->right) {
                        pt = parent;
                        rotateLeft(pt);
                    }
                    parent->color = BLACK;
                    grandparent->color = RED;
                    rotateRight(grandparent);
                }
            } else {
                Node* uncle = grandparent->left;

                if (uncle->color == RED) {
                    parent->color = BLACK;
                    uncle->color = BLACK;
                    grandparent->color = RED;
                    pt = grandparent;
                } else {
                    if (pt == parent->left) {
                        pt = parent;
                        rotateRight(pt);
                    }
                    parent->color = BLACK;
                    grandparent->color = RED;
                    rotateLeft(grandparent);
                }
            }
        }
        root->color = BLACK;
    }

    void transplant(Node* u, Node* v) {
        if (u->parent == NIL)
            root = v;
        else if (u == u->parent->left)
            u->parent->left = v;
        else
            u->parent->right = v;
        v->parent = u->parent;
    }

    void fixDelete(Node* x) {
        while (x != root && x->color == BLACK) {
            if (x == x->parent->left) {
                Node* w = x->parent->right;
                if (w->color == RED) {
                    w->color = BLACK;
                    x->parent->color = RED;
                    rotateLeft(x->parent);
                    w = x->parent->right;
                }
                if (w->left->color == BLACK && w->right->color == BLACK) {
                    w->color = RED;
                    x = x->parent;
                } else {
                    if (w->right->color == BLACK) {
                        w->left->color = BLACK;
                        w->color = RED;
                        rotateRight(w);
                        w = x->parent->right;
                    }
                    w->color = x->parent->color;
                    x->parent->color = BLACK;
                    w->right->color = BLACK;
                    rotateLeft(x->parent);
                    x = root;
                }
            } else {
                Node* w = x->parent->left;
                if (w->color == RED) {
                    w->color = BLACK;
                    x->parent->color = RED;
                    rotateRight(x->parent);
                    w = x->parent->left;
                }
                if (w->right->color == BLACK && w->left->color == BLACK) {
                    w->color = RED;
                    x = x->parent;
                } else {
                    if (w->left->color == BLACK) {
                        w->right->color = BLACK;
                        w->color = RED;
                        rotateLeft(w);
                        w = x->parent->left;
                    }
                    w->color = x->parent->color;
                    x->parent->color = BLACK;
                    w->left->color = BLACK;
                    rotateRight(x->parent);
                    x = root;
                }
            }
        }
        x->color = BLACK;
    }

    void deleteNodeHelper(Node* node, int key) {
        Node* z = NIL;
        Node* x, *y = node;

        while (y != NIL) {
            if (y->data == key)
                z = y;
            if (key < y->data)
                y = y->left;
            else
                y = y->right;
        }

        if (z == NIL) {
            cout << "Key " << key << " not found.\n";
            return;
        }

        y = z;
        bool yOriginalColor = y->color;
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
            if (y->parent == z)
                x->parent = y;
            else {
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

    Node* minimum(Node* node) {
        while (node->left != NIL)
            node = node->left;
        return node;
    }

    void inorderHelper(Node* node) {
        if (node == NIL) return;
        inorderHelper(node->left);
        cout << node->data << (node->color == RED ? "R " : "B ");
        inorderHelper(node->right);
    }

    Node* searchHelper(Node* node, int key) {
        if (node == NIL || key == node->data)
            return node;
        if (key < node->data)
            return searchHelper(node->left, key);
        else
            return searchHelper(node->right, key);
    }


public:
    RedBlackTree() {
        initializeNIL();
        root = NIL;
    }

    void insert(int data) {
        Node* pt = new Node(data);
        pt->parent = pt->left = pt->right = NIL;

        Node* parent = NIL;
        Node* current = root;

        while (current != NIL) {
            parent = current;
            if (pt->data < current->data)
                current = current->left;
            else
                current = current->right;
        }

        pt->parent = parent;
        if (parent == NIL)
            root = pt;
        else if (pt->data < parent->data)
            parent->left = pt;
        else
            parent->right = pt;

        fixInsert(pt);
    }

    void deleteNode(int data) {
        deleteNodeHelper(root, data);
    }

    void inorder() {
        inorderHelper(root);
        cout << endl;
    }

    void update(int oldVal, int newVal) {
        deleteNode(oldVal);
        insert(newVal);
    }

    void search(int key) {
        Node* result = searchHelper(root, key);
        if (result != NIL)
            cout << key << " found (" << (result->color == RED ? "Red" : "Black") << " node)\n";
        else
            cout << key << " not found.\n";
    }
};

int main() {
    RedBlackTree tree;
    int choice, val, newVal;

    while (true) {
        cout << "\n--- Red-Black Tree Menu ---\n";
        cout << "1. Insert\n2. Delete\n3. Update\n4. Search\n5. Inorder Traversal\n0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter number to insert: ";
                cin >> val;
                tree.insert(val);
                break;
            case 2:
                cout << "Enter number to delete: ";
                cin >> val;
                tree.deleteNode(val);
                break;
            case 3:
                cout << "Enter number to update (old new): ";
                cin >> val >> newVal;
                tree.update(val, newVal);
                break;
            case 4:
                cout << "Enter number to search: ";
                cin >> val;
                tree.search(val);
                break;
            case 5:
                cout << "Inorder traversal:\n";
                tree.inorder();
                break;
            case 0:
                return 0;
            default:
                cout << "Invalid option.\n";
        }
    }
}

