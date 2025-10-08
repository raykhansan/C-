#include <iostream>
#include <string>
using namespace std;

class Node{
public:
    int data;
    Node* next;
};
//#int a=null,

//Node ->next->Node-next
//normal pointer stored address of variables
void print(Node* node){
    while(node!=NULL){
        cout<<node->data<<" ";
        node=node->next;
    }
}
int main(){
    Node* head=NULL;
    Node* second= NuLL;
    Node* third= NuLL;

    head=new Node();
   second=new Node();
  third=new Node();

  head->data=1;
head->data= second;

   second->data=2;
    second->data= third;

  third->data=3;
    third->data=NULL;

print(head);
    return 0;
}
