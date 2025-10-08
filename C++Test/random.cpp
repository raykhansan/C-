#include <iostream>
#include <stdlib.h>//standard library
using namespace std;


int main() {

    for (int i=0; i<=5;i++) {
        int random_num = 1+rand() % 5;//1 to 4
        cout << random_num << endl;
    }
    return 0;

}
