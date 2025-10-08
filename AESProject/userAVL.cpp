#include <iostream>
#include <fstream>
#include <string>
#include <algorithm>
using namespace std;

struct User {
    int id;
    string name;
    string email;
};

struct Node {
    User user;
    Node* left;
    Node* right;
    int height;

    Node(User u){
        user=u;
        left=right= nullptr;
        height=1;
    }
};

// Height
int height(Node* node) {
    return node ? node->height : 0;
}


int getBalance(Node* node) {
    return node ? height(node->left) - height(node->right) : 0;
}

void updateHeight(Node* node) {
    node->height = 1 + max(height(node->left), height(node->right));
}


// Rotations
Node* rightRotate(Node* y) {
    Node* x = y->left;
    Node* T2 = x->right;
    x->right = y;
    y->left = T2;
    updateHeight(y);
    updateHeight(x);
    return x;
}

Node* leftRotate(Node* x) {
    Node* y = x->right;
    Node* T2 = y->left;
    y->left = x;
    x->right = T2;
    updateHeight(x);
    updateHeight(y);
    return y;
}



// Insert user by ID
Node* insert(Node* root, User user) {
    if (!root) return new Node(user);
    if (user.id < root->user.id) root->left = insert(root->left, user);
    else if (user.id > root->user.id) root->right = insert(root->right, user);
    else return root;

    updateHeight(root);
    int balance = getBalance(root);

    if (balance > 1 && user.id < root->left->user.id) return rightRotate(root);
    if (balance < -1 && user.id > root->right->user.id) return leftRotate(root);
    if (balance > 1 && user.id > root->left->user.id) {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }
    if (balance < -1 && user.id < root->right->user.id) {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }
    return root;
}







Node* minValueNode(Node* node) {
    while (node->left)
        node = node->left;
    return node;
}


Node* deleteNode(Node* root, int id) {
    if (!root) return root;
    if (id < root->user.id) root->left = deleteNode(root->left, id);
    else if (id > root->user.id) root->right = deleteNode(root->right, id);
    else {
        if (!root->left || !root->right) {
            Node* temp = root->left ? root->left : root->right;
            delete root;
            return temp;
        }
        Node* temp = minValueNode(root->right);
        root->user = temp->user;
        root->right = deleteNode(root->right, temp->user.id);
    }

    updateHeight(root);
    int balance = getBalance(root);

    if (balance > 1 && getBalance(root->left) >= 0) return rightRotate(root);
    if (balance > 1 && getBalance(root->left) < 0) {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }
    if (balance < -1 && getBalance(root->right) <= 0) return leftRotate(root);
    if (balance < -1 && getBalance(root->right) > 0) {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }
    return root;
}

// Search
Node* search(Node* root, int id) {
    if (!root || root->user.id == id) return root;
    return (id < root->user.id) ? search(root->left, id) : search(root->right, id);
}

// Update
Node* updateUser(Node* root, int oldId, User newUser) {
    root = deleteNode(root, oldId);
    root = insert(root, newUser);
    return root;
}

// In-order display
//void inorder(Node* root) {
//    if (!root) return;
//    inorder(root->left);
//    cout << "ID: " << root->user.id
//         << ", Name: " << root->user.name
//         << ", Email: " << root->user.email << endl;
//    inorder(root->right);
//}
void inorder(Node* root) {
    if (!root) return;
    inorder(root->left);
    cout << "INSERT INTO users (id, name, email) VALUES ("
         << root->user.id << ", '" << root->user.name << "', '" << root->user.email << "');" << endl;
    inorder(root->right);
}



// Save to file
void saveToFile(Node* root, ofstream& out) {
    if (!root) return;
    saveToFile(root->left, out);
    out << root->user.id << " " << root->user.name << " " << root->user.email << endl;
    saveToFile(root->right, out);
}

// Load from file
Node* loadFromFile(const string& filename) {
    Node* root = nullptr;
    ifstream in(filename);
    User user;
    while (in >> user.id >> user.name >> user.email)
        root = insert(root, user);
    return root;
}

int main() {
    Node* root = loadFromFile("users.txt");

    int choice;
    while (true) {
        cout << "\nAVL User Menu\n";
        cout << "1. Insert User\n2. Delete User\n3. Update User\n4. Search User\n5. Display All\n6. Save & Exit\nChoose: ";
        cin >> choice;

        int id, oldId;
        string name, email;
        User user;

        switch (choice) {
            case 1:
//                cout << "Enter ID,";
//                cin >> user.id ;
//                cin.ignore();
//                cout<<"name";
//                getline(cin,user.name);
//                cout<<"email";
//                cin>>user.email;
//                root = insert(root, user);
//                root=insert(root,user);
                cout << "Enter ID, Name, Email: ";

                root = insert(root, user);
                break;


            case 2:
                cout << "Enter ID to delete: ";
                cin >> id;
                root = deleteNode(root, id);
                break;
            case 3:
                cout << "Enter old ID: ";
                cin >> oldId;
                cout << "Enter new ID, Name, Email: ";
                cin >> user.id >> user.name >> user.email;
                root = updateUser(root, oldId, user);
                break;
            case 4:
                cout << "Enter ID to search: ";
                cin >> id;
                {
                    Node* result = search(root, id);
                    if (result)
                        cout << "Found: " << result->user.name << " (" << result->user.email << ")\n";
                    else
                        cout << "User not found.\n";
                }
                break;
            case 5:
                inorder(root);
                break;
            case 6:
            {
                ofstream out("users.txt");
                saveToFile(root, out);
                out.close();
                cout << "Saved to users.txt\n";
                exit(0);
            }
        }
    }
}
