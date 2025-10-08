#include <iostream>
#include <fstream>// Required for file handling
using namespace std;
int main(){
    // Create an ofstream object to write to a file
 ofstream outFile("first.txt");
 if(outFile.is_open()){
     outFile<<"Helo First line.";
     outFile<<"Gree Hel";
     cout<<"Create File";
 }
   else
    {
        cout << "Error: Could not open the file for writing." << endl;
    }

}
