#include <iostream>
#include <fstream>
using namespace std;
int main() {
    fstream file;
    // Open file for both writing and reading
    file.open("sample.txt", ios::in | ios::out | ios::trunc);
    if(!file){
        cout << "Error opening file." << endl;
    }

        // Write to the file
        file<<"Line 1:Hello ,C++ file handling!"<<endl;
        file << "Line 2: This is a test." << endl;
    // Move the file pointer to the beginning before reading
    file.seekg(0);
        // Read from the file
        string line;
        cout << "\nReading from file:\n";
        while(getline(file,line)) {
            cout << line << endl;

        }
    file.close();
    return 0;
}