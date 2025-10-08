#include <iostream>
using namespace std;
int multi(int a,int b){// Function to multiply two numbers
    return a*b;
}

int main() {
    int number1;
    int number2;
    cout<<"Enter a number a:";
    cin>>number1;
    cout<<"Enter a number b:";
    cin>>number2;
    int result = multi(number1, number2);

    cout<<"procduct"<<result;
    return 0;

}

