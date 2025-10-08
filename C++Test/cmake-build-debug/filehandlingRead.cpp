#include <iostream>
#include <fstream>  // for file handling
#include <string>
using namespace std;

int main() {
  ifstream inFile("output.txt"); // Open the file for reading
    string line;//Declares a string to store each line read from the file.



    if (inFile.is_open()) {//Checks if the file opened successfully.
        while (getline(inFile, line)) {//Reads one line at a time from inFile into line.
            cout << line << endl;  // Print each line from the file
        }
        inFile.close();  // Always close the file after reading
    } else {
        cout << "Error: Unable to open file for reading." << endl;
    }

    return 0;
}

// Created by Shwe Eain Si on 01/05/2025.
//
