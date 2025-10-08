#include <iostream>
using namespace std;


struct Node{
    int data;
    Node* left;
    Node* right;

    Node(int val){
        data=val;
        left=right= nullptr;
    }
};
Node* insert(Node* root,int key){
    if(root== nullptr)
        return new Node(key);

    if(key<root->data)
        root->left= insert(root->left,key);
                else if(key > root->data)
                    root->right= insert(root->right,key);
    return root;
}

void preorder(Node* root){
    if(root== nullptr)
        return;
    cout<<root->data<<"->";
    preorder(root->left);
    preorder(root->right);
}
int main(){
    Node* root = nullptr;
    root = insert(root, 50);
    insert(root, 30);
    insert(root, 70);
    insert(root, 20);
    insert(root, 40);
    insert(root, 60);
    insert(root, 80);

    cout << "Preorder Traversal: ";
    preorder(root);  // Output: 50 30 20 40 70 60 80
    return 0;
}
