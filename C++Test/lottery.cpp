#include <iostream>
using namespace std;



int main() {
  int age=0;
  int id=0;
  int money=0;
  int number;
  cout<<"----Welcome to our game----"<<endl;
  cout<<"Enter your age";
    cin>>age;
  cin.ignore();

  if(age>17){
      while (age>17){
          cout<<"Please enter your id:";
          cin>>id;
          while(id==111){
              cout<<"Enter your money must be more thasn 1000Ks:";
              cin>>money;
              while(money>999){
                  cout<<"Enter your number:";
                  cin>>number;
                 if(number ==123){
                     cout<<"Your are win";
                 }else{
                     cout<<"Try Agin"<<endl;
                 }
              }
          }
      }
  }
    return 0;

}

