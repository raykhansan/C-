#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include "string"

using namespace std;

struct User{
    int id;
    string name;
    string email;
};
struct Node{
    User user;
    Node* left= nullptr;
    Node* right=nullptr;
    Node(const User& u){
        user=u;
    }
};



Node* insert(Node* root,const User& user){
    if(!root){
        return new Node(user);
    }
    if(user.id < root->user.id){
        root->left= insert(root->left,user);
    }
    else if(user.id > root->user.id){
        root->right= insert(root->right,user);
    }
    return root;//all return
}


// Search for a value in BST
Node* search(Node* root, const string& email) {//refence
    if (root == nullptr)
        return nullptr;
    if (root->user.email == email)
        return root;
    else if (email < root->user.email)
        return search(root->left, email);
    else
        return search(root->right, email);
}


Node* searchById(Node* root, int id) {
    if (root == nullptr)
        return nullptr;
    if (root->user.id == id)
        return root;
    else if (id < root->user.id)
        return searchById(root->left, id);
    else
        return searchById(root->right, id);
}
Node* findMin(Node* root) {
    while (root && root->left!= nullptr){
        root = root->left;}
    return root;
}




Node* removeById(Node* root, int id) {
    if (!root) return nullptr;
    if (id < root->user.id)
        root->left = removeById(root->left, id);
    else if (id > root->user.id)
        root->right = removeById(root->right, id);
    else { // Case 1 & 2: Node with 0 or 1 child

        if (!root->left) {
            Node* rightChild = root->right;
            delete root;
            return rightChild;
        }
        else if (!root->right) {
            Node* leftChild = root->left;
            delete root;
            return leftChild;
        }
        else {     // Case 3: Node with 2 children
            Node* minNode = findMin(root->right);
            root->user = minNode->user;//overwrite
            root->right = removeById(root->right, minNode->user.id);
        }
    }
    return root;
}

// Inorder traversal
void inorder(Node* root) {
    if (!root) return;
    inorder(root->left);
    cout << "ID: " << root->user.id << ", Name: " << root->user.name << ", Email: " << root->user.email << endl;
    inorder(root->right);
}

void preorder(Node* root){
    if(!root) return;
    cout << "ID: " << root->user.id << ", Name: " << root->user.name << ", Email: " << root->user.email << endl;
    preorder(root->left);
    preorder(root->right);
}
void postorder(Node* root){
    if(!root) return;
    postorder(root->left);
    postorder(root->right);
    cout << "ID: " << root->user.id << ", Name: " << root->user.name << ", Email: " << root->user.email << endl;
}

void shuffle(vector<int>& arr) {
    for (int i = arr.size() - 1; i > 0; --i) {
        int j = rand() % (i + 1);
        swap(arr[i], arr[j]);
    }
}


bool isValidEmailContent(const std::string& email) {
    bool hasLower = false;

    // Allowed special characters for email local part and domain
    string allowedSpecials = "@._-+";

    for (char c : email) {
        if (islower(c)) {
            hasLower = true;
        }

        if (isspace(c)) {
            return false;  // no spaces allowed
        }

        if (!isalnum(c) && allowedSpecials.find(c) == std::string::npos) {
            return false;  // disallow characters not in the allowed list
        }
    }

    return hasLower;
}
// Check if email ends with a valid domain
bool isValidDomain(const string& email) {
    string domains[] = { "@gmail.com", "@yahoo.com", "@icloud.com", "@outlook.com" };
    for (const string& domain : domains) {
        if (email.ends_with(domain)) {
            return true;
        }
    }
    return false;
}

int main() {
    srand(time(0));

    vector<int> ids;
    for (int i = 1; i <= 100; ++i) {
        ids.push_back(i);
    }

    shuffle(ids);

    int index = 0;
    Node* root = nullptr;

    while (true) {
        cout << "\n--- Menu ---\n";
        cout << "1. Insert user\n";
        cout << "2. Search by email\n";
        cout << "3. Show All Traversal\n";
        cout << "4. Update user by id\n";
        cout << "5. Delete user by id\n";
        cout << "6. Exit\n";
        cout << "Enter your choice: ";
        int choice;
        cin >> choice;
        if (cin.fail()) {
            cin.clear();
            cin.ignore();
            cout << "Invalid input.\n";
            continue;
        }
        switch (choice) {
            case 1:
                if(index>=100){
                    cout << "Maximum user limit (100) reached.\n";
                    break;
                }

                else {
                    User user;
                    user.id=ids[index++];



                    cin.ignore();
                    cout << "Enter name: ";
                    getline(cin,user.name);

                    bool emailTaken;
                    do {
                        cout << "Enter email: ";
                        getline(cin, user.email);
                        emailTaken = false;

                        if (!isValidEmailContent(user.email) ||!isValidDomain(user.email)) {
                            cout << "Invalid email format or domain.\n";
                            continue;
                        }

                        if (search(root, user.email)) {
                            cout << "This email is already registered.\n";
                            emailTaken = true;
                        }

                    } while (!isValidEmailContent(user.email)  ||!isValidDomain(user.email)|| emailTaken);

                    root = insert(root, user);
                    cout << "User inserted.\n";
                }
                break;
            case 2: {
                string email;
                cout << "Enter email to search: ";
                cin >> email;

                Node* result = search(root, email);
                if (result) {
                    cout << "User Found:\n";
                    cout << "ID: " << result->user.id << ", Name: " << result->user.name << ", Email: " << result->user.email << endl;
                } else {
                    cout << "Email not found.\n";
                }

                break;
            }

            case 3:
                cout << "\n Traversal (sorted by id):\n";
                cout << "\nInorder Traversal:\n";
                inorder(root);
                cout << "\nPreorder Traversal:\n";
                preorder(root);
                cout << "\nPostorder Traversal:\n";
                postorder(root);
                break;

            case 4: {
                int id;
                cout << "Enter user ID to update: ";
                cin >> id;
                cin.ignore();



                Node* found = searchById(root, id);
                if (!found) {
                    cout << "User not found.\n";
                    break;
                }



                cout << "Current Name: " << found->user.name << "\nEnter new name: ";
                string newName;
                getline(cin, newName);
                if (!newName.empty()) found->user.name = newName;

                cout << "Current Email: " << found->user.email << "\nEnter new email (or press enter to skip): ";
                string newEmail;
                getline(cin, newEmail);
                if (!newEmail.empty()) {
                    if (!isValidEmailContent(newEmail) || !isValidDomain(newEmail)) {
                        cout << "Invalid email format or domain. Update aborted.\n";
                        break;
                    }


                    // Check if email already taken by another user
                    Node* emailCheck = search(root, newEmail);
                    if (emailCheck && emailCheck != found) {
                        cout << "Email already taken. Update aborted.\n";
                        break;
                    }
                    found->user.email = newEmail;
                }
                cout << "User updated.\n";
                break;
            }


            case 5: {
                int id;
                cout << "Enter user ID to delete: ";
                cin >> id;
                cin.ignore();

                Node* found = searchById(root, id);
                if (!found) {
                    cout << "User not found.\n";
                    break;
                }
                root = removeById(root, id);
                cout << "User deleted.\n";
                break;
            }


            case 6:
                cout << "Exiting...\n";
                return 0;

            default:
                cout << "Invalid choice. Please try again.\n";
        }
    }


    return 0;
}
