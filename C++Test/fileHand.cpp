#include <iostream>
#include <fstream>  // Required for file handling
using namespace std;
int main(){
    ofstream outFile("output.txt");
    // Check if file opened successfully
    if(outFile.is_open()){
        outFile << "Hello from C++ file writing!" << endl;
        outFile << "Writing another line to the file." << endl;
        outFile << "12345" << endl;
        outFile<<"Hello Wrold"<<endl;
        outFile.close();
    }else{
        cout << "Error: Could not open the file for writing." << endl;
    }
    return 0;
}