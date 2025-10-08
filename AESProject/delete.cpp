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
    Node* NIL; // Sentinel node

    void initializeNIL() {
        NIL = new Node(0);
        NIL->color = BLACK;
        NIL->left = NIL->right = NIL->parent = nullptr;
    }

    void rotateLeft(Node* x) {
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

    void rotateRight(Node* x) {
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

    void fixInsert(Node* pt) {
        Node* parent = NIL;
        Node* grandparent = NIL;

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

    void inorderHelper(Node* node) {
        if (node == NIL) return;
        inorderHelper(node->left);
        cout << node->data << (node->color == RED ? "R " : "B ");
        inorderHelper(node->right);
    }

    Node* minimum(Node* node) {
        while (node->left != NIL)
            node = node->left;
        return node;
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
        Node* sibling;
        while (x != root && x->color == BLACK) {
            if (x == x->parent->left) {
                sibling = x->parent->right;

                // ✅ Case 1: Sibling is RED (Right Sibling)
                if (sibling->color == RED) {
                    sibling->color = BLACK;
                    x->parent->color = RED;
                    rotateLeft(x->parent);
                    sibling = x->parent->right;
                }

                if (sibling->left->color == BLACK && sibling->right->color == BLACK) {
                    // Case 2: Sibling is BLACK and both children are BLACK
                    sibling->color = RED;
                    x = x->parent;
                } else {
                    if (sibling->right->color == BLACK) {
                        // Case 3: Sibling is BLACK, left child is RED, right is BLACK
                        sibling->left->color = BLACK;
                        sibling->color = RED;
                        rotateRight(sibling);
                        sibling = x->parent->right;
                    }

                    // Case 4: Sibling is BLACK and right child is RED
                    sibling->color = x->parent->color;
                    x->parent->color = BLACK;
                    sibling->right->color = BLACK;
                    rotateLeft(x->parent);
                    x = root;
                }
            } else {
                sibling = x->parent->left;

                // ✅ Case 1: Sibling is RED (Left Sibling)
                if (sibling->color == RED) {
                    sibling->color = BLACK;
                    x->parent->color = RED;
                    rotateRight(x->parent);
                    sibling = x->parent->left;
                }

                if (sibling->left->color == BLACK && sibling->right->color == BLACK) {
                    // Case 2: Sibling is BLACK and both children are BLACK
                    sibling->color = RED;
                    x = x->parent;
                } else {
                    if (sibling->left->color == BLACK) {
                        // Case 3: Sibling is BLACK, right child is RED, left is BLACK
                        sibling->right->color = BLACK;
                        sibling->color = RED;
                        rotateLeft(sibling);
                        sibling = x->parent->left;
                    }

                    // Case 4: Sibling is BLACK and left child is RED
                    sibling->color = x->parent->color;
                    x->parent->color = BLACK;
                    sibling->left->color = BLACK;
                    rotateRight(x->parent);
                    x = root;
                }
            }
        }

        // Final Step: Set x to BLACK
        x->color = BLACK;
    }


    void deleteNodeHelper(Node* node, int key) {
        Node* z = NIL;
        Node* x, *y;
        while (node != NIL) {
            if (node->data == key)
                z = node;
            if (key < node->data)
                node = node->left;
            else
                node = node->right;
        }

        if (z == NIL) {
            cout << "Key " << key << " not found\n";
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

public:
    RedBlackTree() {
        initializeNIL();
        root = NIL;
    }

    void insert(int data) {
        Node* pt = new Node(data);
        pt->left = pt->right = pt->parent = NIL;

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
};
int main() {
    RedBlackTree tree;


    tree.insert(20);
    tree.insert(10);
    tree.insert(30);
    tree.insert(5);
    tree.insert(15);
    tree.insert(25);
    tree.insert(35);


    tree.deleteNode(15);

    tree.inorder();

    tree.deleteNode(5);
    cout << "After deleting 5:\n";
    tree.inorder();

    tree.deleteNode(20);
    cout << "After deleting 20:\n";
    tree.inorder();

    return 0;
}
