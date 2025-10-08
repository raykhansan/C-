#include <iostream>
#include <fstream>
using namespace std;

int main() {
    ofstream outFile("myfile.txt",ios::app);
    if(outFile.is_open()){
        outFile<<"This line is added usin ios::app"<<endl;
        outFile.close();cout << "Data appended successfully!" << endl;
    }else{
cout<<"Error opening file." << endl;
    }
    return 0;
}
