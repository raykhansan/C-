#include <iostream>
#include <fstream>  // Required for file handling
#include <string>
using namespace std;

int main(){



    ofstream outFile("data.txt");
    if(outFile.is_open()){
        outFile<<"helo";
    }
    else{
        cout<<"error";
    }


    ifstream inFile("data.txt");
    string line;
    if(inFile.is_open()){
        while (getline(inFile,line)){
            cout<<line;
        }
        inFile.close();
    }
    return 0;
}
