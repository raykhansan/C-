#include "iostream"
#include "ctime"
using namespace std;
int main(){
    int symNum;
    int humanNum;
    srand(time(0));
    symNum=rand()%10+1;
    do{
        cout<<"Enter num";
        cin>>humanNum;
    } while (symNum!=humanNum);
    return 0;
}