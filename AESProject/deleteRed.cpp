#include <iostream>
using namespace std;

enum Color { RED, BLACK };

struct Node {
    int data;
    Color color;
    Node* left;
    Node* right;
    Node* parent;

    Node(int val) : data(val), color(RED), left(nullptr), right(nullptr), parent(nullptr) {}
};

class RedBlackTree {
private:
    Node* root;
    Node* NIL; // Sentinel node representing null

public:
    RedBlackTree() {
        NIL = new Node(0);
        NIL->color = BLACK;
        NIL->left = NIL->right = NIL->parent = NIL;
        root = NIL;
    }

    // Left rotation
    void leftRotate(Node* x) {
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

    // Right rotation
    void rightRotate(Node* y) {
        Node* x = y->left;
        y->left = x->right;

        if (x->right != NIL)
            x->right->parent = y;

        x->parent = y->parent;

        if (y->parent == NIL)
            root = x;
        else if (y == y->parent->right)
            y->parent->right = x;
        else
            y->parent->left = x;

        x->right = y;
        y->parent = x;
    }

    // Find minimum node in subtree
    Node* minimum(Node* node) {
        while (node->left != NIL)
            node = node->left;
        return node;
    }

    // Transplant - replace subtree rooted at u with subtree rooted at v
    void transplant(Node* u, Node* v) {
        if (u->parent == NIL)
            root = v;
        else if (u == u->parent->left)
            u->parent->left = v;
        else
            u->parent->right = v;
        v->parent = u->parent;
    }

    // Delete fix-up to maintain Red-Black properties
    void deleteFixup(Node* x) {
        while (x != root && x->color == BLACK) {
            if (x == x->parent->left) {
                Node* w = x->parent->right; // sibling

                // Case 1: Sibling is RED
                if (w->color == RED) {
                    w->color = BLACK;
                    x->parent->color = RED;
                    leftRotate(x->parent);
                    w = x->parent->right;
                }

                // Case 2: Sibling is BLACK with both children BLACK
                if (w->left->color == BLACK && w->right->color == BLACK) {
                    w->color = RED;
                    x = x->parent;
                }
                else {
                    // Case 3: Sibling is BLACK, left child RED, right child BLACK
                    if (w->right->color == BLACK) {
                        w->left->color = BLACK;
                        w->color = RED;
                        rightRotate(w);
                        w = x->parent->right;
                    }

                    // Case 4: Sibling is BLACK with RED right child
                    w->color = x->parent->color;
                    x->parent->color = BLACK;
                    w->right->color = BLACK;
                    leftRotate(x->parent);
                    x = root; // Terminate loop
                }
            }
            else { // Symmetric cases when x is right child
                Node* w = x->parent->left; // sibling

                // Case 1: Sibling is RED
                if (w->color == RED) {
                    w->color = BLACK;
                    x->parent->color = RED;
                    rightRotate(x->parent);
                    w = x->parent->left;
                }

                // Case 2: Sibling is BLACK with both children BLACK
                if (w->right->color == BLACK && w->left->color == BLACK) {
                    w->color = RED;
                    x = x->parent;
                }
                else {
                    // Case 3: Sibling is BLACK, right child RED, left child BLACK
                    if (w->left->color == BLACK) {
                        w->right->color = BLACK;
                        w->color = RED;
                        leftRotate(w);
                        w = x->parent->left;
                    }

                    // Case 4: Sibling is BLACK with RED left child
                    w->color = x->parent->color;
                    x->parent->color = BLACK;
                    w->left->color = BLACK;
                    rightRotate(x->parent);
                    x = root; // Terminate loop
                }
            }
        }
        x->color = BLACK; // Ensure root is always BLACK
    }

    // Main deletion function
    void deleteNode(Node* z) {
        Node* y = z;          // Node to be actually deleted
        Node* x;              // Replacement node
        Color y_original_color = y->color;

        if (z->left == NIL) {
            // Case 1: z has no left child
            x = z->right;
            transplant(z, z->right);
        }
        else if (z->right == NIL) {
            // Case 2: z has no right child
            x = z->left;
            transplant(z, z->left);
        }
        else {
            // Case 3: z has both children
            y = minimum(z->right);  // Find successor
            y_original_color = y->color;
            x = y->right;

            if (y->parent == z) {
                x->parent = y;
            }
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

        // If deleted node was BLACK, fix violations
        if (y_original_color == BLACK)
            deleteFixup(x);

        delete z;
    }

    // Search for a node
    Node* search(int key) {
        Node* current = root;
        while (current != NIL && key != current->data) {
            if (key < current->data)
                current = current->left;
            else
                current = current->right;
        }
        return current;
    }

    // Public delete interface
    void deleteValue(int key) {
        Node* node = search(key);
        if (node != NIL) {
            deleteNode(node);
            cout << "Deleted " << key << endl;
        } else {
            cout << "Key " << key << " not found" << endl;
        }
    }

    // Insert function (simplified)
    void insert(int key) {
        Node* z = new Node(key);
        z->left = z->right = z->parent = NIL;

        Node* y = NIL;
        Node* x = root;

        while (x != NIL) {
            y = x;
            if (z->data < x->data)
                x = x->left;
            else
                x = x->right;
        }

        z->parent = y;
        if (y == NIL)
            root = z;
        else if (z->data < y->data)
            y->left = z;
        else
            y->right = z;

        insertFixup(z);
    }

    // Insert fixup (simplified)
    void insertFixup(Node* z) {
        while (z->parent->color == RED) {
            if (z->parent == z->parent->parent->left) {
                Node* y = z->parent->parent->right;
                if (y->color == RED) {
                    z->parent->color = BLACK;
                    y->color = BLACK;
                    z->parent->parent->color = RED;
                    z = z->parent->parent;
                }
                else {
                    if (z == z->parent->right) {
                        z = z->parent;
                        leftRotate(z);
                    }
                    z->parent->color = BLACK;
                    z->parent->parent->color = RED;
                    rightRotate(z->parent->parent);
                }
            }
            else {
                Node* y = z->parent->parent->left;
                if (y->color == RED) {
                    z->parent->color = BLACK;
                    y->color = BLACK;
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
        root->color = BLACK;
    }

    // Print tree (inorder)
    void inorderHelper(Node* node) {
        if (node != NIL) {
            inorderHelper(node->left);
            cout << node->data << "(" << (node->color == RED ? "R" : "B") << ") ";
            inorderHelper(node->right);
        }
    }

    void printInorder() {
        cout << "Inorder: ";
        inorderHelper(root);
        cout << endl;
    }

    // Visual tree printing
    void printTreeHelper(Node* node, string indent, bool last) {
        if (node != NIL) {
            cout << indent;
            if (last) {
                cout << "└── ";
                indent += "    ";
            } else {
                cout << "├── ";
                indent += "│   ";
            }
            cout << node->data << "(" << (node->color == RED ? "R" : "B") << ")" << endl;

            if (node->left != NIL || node->right != NIL) {
                printTreeHelper(node->left, indent, node->right == NIL);
                printTreeHelper(node->right, indent, true);
            }
        }
    }

    void printTree() {
        cout << "\nTree Structure:" << endl;
        if (root != NIL)
            printTreeHelper(root, "", true);
        else
            cout << "Empty tree" << endl;
    }
};

// Demo and test function
int main() {
    RedBlackTree rbt;

    cout << "=== Red-Black Tree Deletion Demo ===" << endl;

    // Insert some values
    cout << "\n1. Inserting values: 20, 10, 30, 5, 15, 25, 35" << endl;

    rbt.insert(10);
    rbt.insert(5);
    rbt.insert(20);
    rbt.insert(30);

    rbt.insert(15);
    rbt.insert(30);
    rbt.insert(12);
    rbt.insert(17);
    rbt.printTree();
    rbt.printInorder();

    // Delete a leaf node
    cout << "\n2. Deleting leaf node 5:" << endl;
    rbt.deleteValue(15);
    rbt.printTree();
    rbt.printInorder();


//
//    // Delete node with two children
//    cout << "\n4. Deleting node with two children 20:" << endl;
//    rbt.deleteValue(20);
//    rbt.printTree();
//    rbt.printInorder();
//
//    // Delete root
//    cout << "\n5. Deleting current root:" << endl;
//    rbt.deleteValue(25);
//    rbt.printTree();
//    rbt.printInorder();

    return 0;
}