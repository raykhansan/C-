#include "iostream"
#include "fstream"
#include "string"

using namespace std;
void encryptDecryptFile(const string& inputFile, const string& outputFile, char key)
//
ifstream in(inputFile,ios::binary);
ofstream out(outputFile,ios::binary);
if(in.is_open()) || out.is_open()){
    cout<<"error";
}
char ch;
while

in.close();
out.close();
cout << "Done! Output saved in: " << outputFile << endl;
}
int main(){
    string inputFile,outputFile
    char key;
    int choic;
    cout << "File Encryption/Decryption Program\n";
    cout << "1. Encrypt\n2. Decrypt\nEnter choice: ";
    cin >> choice;
    cout << "Enter input file name: ";
    cin >> inputFile;

    cout << "Enter output file name: ";
    cin >> outputFile;

    cout << "Enter secret key (single character): ";
    cin >> key;
    encryptDecryptFile(inputFile,outputFile,key);
}