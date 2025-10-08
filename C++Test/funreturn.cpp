#include <iostream>
using namespace std;
int power(){
    int base=2,power=4,result=1;
    for (int (i) = 1; (i) <=power ; ++(i)) {
        result*=base;
    }
    return result;
}
int main() {
    int res=power();
    cout<<"the return value is"<<res;

    return 0;//16
}

