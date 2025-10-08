#include <iostream>
using namespace std;
const int SIZE=100;
int main() {
    int choice;
    int count=0;
    int data[SIZE];
   while(true){
       cout<<"CRUD Menu----\n";
       cout<<"1.Create\n";
       cout<<"2.Read\n";
       cout<<"3.Update\n";
       cout<<"4.Delete\n";
       cout<<"5.Exit\n";
       cout<<"Enter your choice(1-5):";
       cin>>choice;
       switch(choice) {
           //Create
           case 1: {
               if (count < SIZE) {
                   int value;
                   cout << "Enter a value to create:";
                   cin >> value;
                   data[count++] = value;
                   cout << "Value added.\n";
               } else {
                   cout << "value is not add";
               }
               break;
           }

               //Read
           case 2: {
               if (count == 0) {
                   cout << "No data avaliable.\n";
               } else {
                   cout << "Data value is exit";
                   for (int i = 0; i < count; i++) {
                       cout << data[i] << "";
                   }
                   cout << endl;
               }
               break;
           }
           case 3:{


           }
       }
   }
    return 0;
}
