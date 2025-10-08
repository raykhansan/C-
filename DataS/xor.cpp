#include <iostream>
#include <fstream>
#include <string>
using namespace std;

// XOR Encrypt/Decrypt Function
void xorEncryptDecrypt(const string& inputFile, const string& outputFile, char key) {
    ifstream in(inputFile, ios::binary);    // Open input file for reading
    ofstream out(outputFile, ios::binary);   // Open output file for writing

    if (!in.is_open() || !out.is_open()) {
        cout << "Unable to open file.\n";
        return;
    }

    char ch;
    while (in.get(ch)) {
        char encryptedChar = ch ^ key;  // Encrypt/Decrypt using XOR
        out.put(encryptedChar);
    }

    in.close();
    out.close();

    cout << "Done! Output has been saved to: " << outputFile << endl;
}

int main() {
    int choice;
    string inputFile, outputFile;
    char key;

    cout << "==== File Encrypt / Decrypt Program ====\n";
    cout << "1. Encrypt\n2. Decrypt\nEnter choice (1 or 2): ";
    cin >> choice;

    cout << "Enter input file name: ";
    cin >> inputFile;

    cout << "Enter output file name: ";
    cin >> outputFile;

    cout << "Enter secret key (single character): ";
    cin >> key;

    xorEncryptDecrypt(inputFile, outputFile, key);

    return 0;
}
