#include <iostream>
#include <string>
using namespace std;

int main() {
    //data type,variable name,size
    string cars[5] = {"Volvo", "BMW", "Ford", "Mazda", "Tesla"};
    int num[5]={1,2,3,4};
  cout << num[4]<<"\n";
    for (int i = 0; i < 5; i++) {
            cout<< cars[i]<<"\n";
    }


    return 0;
}
