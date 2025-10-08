#include <iostream>
#include <cstdlib>
#include "ctime"
using namespace std;

int main() {
    srand(time(0));// Set seed to current time
 for(int i=0;i<5;i++){
     cout<<rand()%10<<" ";
 }


    return 0;
}
