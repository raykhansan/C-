#include <iostream>
using namespace std;
class Con{
public:
    float x,y;
    Con(float a,float b){
        x=a;
        y=b;
    }
    void display(){
        cout<<x<<"and"<<y;
    }
};




int main() {
   Con con(3.4,34.4);
   con.display();
    return 0;

}
