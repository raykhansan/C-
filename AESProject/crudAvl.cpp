#include <iostream>
#include <algorithm>
using namespace std;


struct Node{
    int key;
    Node* left;
    Node* right;
    int height;
    Node(int k){
        key=k;
        left=right=nullptr;
        height=1;
    }
};


int getHeight(Node* node){
    return node ? node->height : 0;
}

int updateHeight(Node* node){
  if(node)
      node->height=1+max(getHeight(node->left), getHeight(node->right));
}

int getBalance(Node* node){
    return node ? getHeight(node->left)- getHeight(node->right) :0;
}
//Node* rightRotate(Node* y) {
//    Node* x = y->left;
//    Node* T2 = x->right;
//    x->right = y;
//    y->left = T2;
//    updateHeight(y);
//    updateHeight(x);
//    return x;
//}



Node* rightRotate(Node* y){
    Node* x=y->left;
    Node* T2=x->right;

    x->right=y;
    y->left=T2;
    updateHeight(y);
    updateHeight(x);
    return x;
}

//rr case
Node* leftRotate(Node* x) {
    Node* y = x->right;
    Node* T2 = y->left;
    y->left = x;
    x->right = T2;
    updateHeight(x);
    updateHeight(y);
    return y;
}



    Node* insert(Node* node,int key){
    if(!node) return new Node(key);
    if(key < node->key)
        node->left= insert(node->left,key);
    else if(key > node->key)
        node->right= insert(node->right,key);

    updateHeight(node);
    int balance = getBalance(node);


    // LL
    if (balance > 1 && key < node->left->key)
        return rightRotate(node);


    // RR
    if (balance < -1 && key > node->right->key)
        return leftRotate(node);

    // LR
    if (balance > 1 && key > node->left->key) {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }
    //LR


    // RL
    if (balance < -1 && key < node->right->key) {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }


    return node;
}


// 🔍 Search operation
bool search(Node* root, int key) {//root
    if (root == nullptr)
        return false;
    if (root->key == key)
        return true;
    if (key < root->key)
        return search(root->left, key);
    else
        return search(root->right, key);
}


// Get minimum value node in a subtree
Node* minValueNode(Node* node) {
    while (node->left)
        node = node->left;
    return node;
}
Node* newInsert(Node* node) {
    while (node->right)
        node = node->right;
    return node;
}

//delete
Node* deleteNode(Node* root, int key) {//root
    if (!root) return root;
    if (key < root->key)
        root->left = deleteNode(root->left, key);
    else if (key > root->key)
        root->right = deleteNode(root->right, key);

    else {// Node with one child or no child
        if (!root->left || !root->right) {
            Node *temp = root->left ? root->left : root->right;
            delete root;
            return temp;
        }else {//2 child
            Node *temp = minValueNode(root->right);
            root->key = temp->key;
            root->right = deleteNode(root->right, temp->key);


        }
    }


    updateHeight(root);
    int balance = getBalance(root);


//llcase(RightRotate)
    if (balance > 1 && getBalance(root->left) >= 0)
        return rightRotate(root);

    //RightLeft Rotation
    if (balance > 1 && getBalance(root->left) < 0) {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }//RR case(LeftRotation)
    if (balance < -1 && getBalance(root->right) <= 0)
        return leftRotate(root);
    //rightLeft Rotation
    if (balance < -1 && getBalance(root->right) > 0) {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

//Node* newNode(Node* root, int key) {//root
//    if (!root) return root;
//    if (key < root->key)
//        root->left = deleteNode(root->left, key);
//    else if (key > root->key)
//        root->right = deleteNode(root->right, key);
//
//    else {// Node with one child or no child
//        if (!root->left || !root->right) {
//            Node *temp = root->left ? root->left : root->right;
//            delete root;
//            return temp;
//        }else {//2 child
//            Node *temp = newInsert(root->left);
//            root->key = temp->key;
//            root->left = newNode(root->left, temp->key);
//
//
//        }
//    }

//
//    updateHeight(root);
//    int balance = getBalance(root);
//
//
////llcase(RightRotate)
//    if (balance > 1 && getBalance(root->left) >= 0)
//        return rightRotate(root);
//
//    //RightLeft Rotation
//    if (balance > 1 && getBalance(root->left) < 0) {
//        root->left = leftRotate(root->left);
//        return rightRotate(root);
//    }//RR case(LeftRotation)
//    if (balance < -1 && getBalance(root->right) <= 0)
//        return leftRotate(root);
//    //rightLeft Rotation
//    if (balance < -1 && getBalance(root->right) > 0) {
//        root->right = rightRotate(root->right);
//        return leftRotate(root);
//    }

//    return root;
//}

//Node* update(Node* root, int oldKey, int newKey) {
//    root = deleteNode(root, oldKey);
//    root = insert(root, newKey);
//    return root;
//}

Node* update(Node* root,int oldKey,int newKey){
    root = deleteNode(root,oldKey);
    root= insert(root,newKey);
    return root;
}

void inorder(Node* root) {
    if (root) {
        inorder(root->left);
        cout << root->key << " ";
        inorder(root->right);
    }
}



Node* insertright(Node* root){
    if(root->left->right!= nullptr && root->left->left!= nullptr){
        Node* temp= newInsert(root->left);
        temp->left=new Node(0);
    }
    return root;
}
// Main Menu
int main() {
    Node* root = nullptr;
    int key;
    for(int i=1;i<=10;i++){
        cout<<"Enter Number";
        cin>>key;
        root=insert(root,key);

        cout << "Inserted: " << key << endl;

    }

    inorder(root);
    cout << endl;
    insertright(root);

//    newNode(root,0);
//    int choice, key, newKey;


//    root= insert(root,5);
//    insert(root,4);
//    insert(root,10);
//    insert(root,11);
//    root->left->left=new Node(25);
//insertleft(root,25);
//    if (search(root, 4)){
//                     cout << "Key " << key << " found in AVL tree.\n";
//        insertleft(root,25);
//
//                    }else
//                        cout << "Key " << key << " not found in AVL tree.\n";
//
//                    return 0;



//    do {
//        cout << "\n--- AVL Tree CRUD Menu ---\n";
//        cout << "1. Create (Insert)\n";
//        cout << "2. Read (Search)\n";
//        cout << "3. Update\n";
//        cout << "4. Delete\n";
//        cout << "5. Display (Inorder)\n";
//        cout << "0. Exit\n";
//        cout << "Select option: ";
//        cin >> choice;
//
//        switch (choice) {
//            case 1:
//                cout << "Enter key to insert: ";
//                cin >> key;
//                root = insert(root, key);
//                break;
//            case 2:
//                cout << "Enter key to search: ";
//                cin >> key;
//                cout << (search(root, key) ? "Found\n" : "Not found\n");
////                if (search(root, key))
////                        cout << "Key " << key << " found in AVL tree.\n";
////                    else
////                        cout << "Key " << key << " not found in AVL tree.\n";
////
////                    return 0;
//
//                break;
//            case 3:
//                cout << "Enter key to update: ";
//                cin >> key;
//                cout << "Enter new key: ";
//                cin >> newKey;
//                root = update(root, key, newKey);
//                break;
//
//
//            case 4:
//                cout << "Enter key to delete: ";
//                cin >> key;
//                root = deleteNode(nullptr, key);
//
//                break;
//            case 5:
//                cout << "Inorder Traversal: ";
//                inorder(root);
//                cout << endl;
//                break;
//            case 0:
//                cout << "Exiting...\n";
//                break;
//            default:
//                cout << "Invalid choice.\n";
//        }
//
//    } while (choice != 0);

     return 0;
}
