#include <iostream>
#define SIZE 20;//Symbolic Constant
using namespace std;

int main() {
   const float pi=3.14;
   float radius,area;

   cout<<"Please enter radius";
   cin>>radius;
   area=pi*radius*radius;
    cout<<"Area of circle is:"<<area<<endl;
    cout<<"Symbolic Constant is :"<<SIZE;
}