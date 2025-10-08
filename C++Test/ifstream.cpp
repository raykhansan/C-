#include <iostream>
#include <fstream>  // Required for file handling
#include <string>
using namespace std;

int main() {

  ifstream inFile("myfile.txt");
    string line;
  if(inFile.is_open()){
      while(getline(inFile,line)){
          cout<<line<<endl;
      }
      inFile.close();
  }
  else{
      cout << "Error: Unable to open file for reading." << endl;
  }

    return 0;
}

