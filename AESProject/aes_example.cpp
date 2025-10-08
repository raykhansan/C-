#include <iostream>   // Input/output (cin, cout)
#include <fstream>    // File handling
#include <string>     // String manipulations
#include "iomanip"

// Crypto++ headers
#include <cryptopp/aes.h>      // AES algorithm
#include <cryptopp/filters.h>  // Filters (encryption/decryption helpers)
#include <cryptopp/modes.h>    // Modes (CBC, ECB, etc.)
#include <cryptopp/hex.h>      // For hex (optional, here used only to print key/IV)
using namespace std;
using namespace CryptoPP;//CryptoPP::AES

void printHex1(const unsigned char* data, size_t size) {
    for (size_t i = 0; i < size; i++) {
        printf("%02x ", data[i]);
    }
    printf("\n");
}
void printHex(const unsigned char* data,size_t size){
    for(size_t i=0;i<size;i++){
        cout<<hex<<setw(2)<<setfill('0')<< static_cast<int>(data[i]) << " ";
    }
    cout<<endl;
}


int main(){

        // === User Input for Key (16 bytes) ===
        unsigned char key[16];
        cout << "Enter a 16-byte key (16 characters): ";
        for (int i = 0; i < 16; ++i) {
            key[i] = cin.get();
        }

        cin.ignore();  // Clear newline leftover



        // === User Input for IV (16 bytes) ===
        unsigned char iv[16];
        cout << "Enter a 16-byte IV (16 characters): ";
        for (int i = 0; i < 16; ++i) {
            iv[i] = cin.get();
        }

        // === Print Key & IV in Hex ===
        cout << "\nKey (Hex): ";
        printHex(key, 16);

        cout << "IV (Hex): ";
        printHex(iv, 16);

    // === STEP 1: Read UserData.txt ===
    ifstream infile("UserData.txt");
    if (!infile) {
        cerr << "Error opening UserData.txt\n";
        return 1;
    }

    string plaintext((istreambuf_iterator<char>(infile)), istreambuf_iterator<char>());
    infile.close();

    cout << "\n--- Original Data (from UserData.txt) ---\n" << plaintext << endl;

    // === STEP 2: Encrypt ===
    string ciphertext;
    CBC_Mode<AES>::Encryption encryptor;
    encryptor.SetKeyWithIV(key, sizeof(key), iv);

    StringSource(plaintext, true,
                 new StreamTransformationFilter(encryptor,
                                                new StringSink(ciphertext)
                 )
    );

    // Write encrypted data to encrypted.txt
    ofstream encfile("UserData.txt", ios::binary);
    encfile.write(ciphertext.data(), ciphertext.size());
    encfile.close();

    cout << "\nEncrypted data saved to encrypted.txt" << endl;

    // === STEP 3: Decrypt ===
    ifstream encin("UserData.txt", ios::binary);
    if (!encin) {
        cerr << "Error opening encrypted.txt\n";
        return 1;
    }

    string encrypted_data((istreambuf_iterator<char>(encin)), istreambuf_iterator<char>());
    encin.close();

    string decryptedtext;
    CBC_Mode<AES>::Decryption decryptor;
    decryptor.SetKeyWithIV(key, sizeof(key), iv);

    StringSource(encrypted_data, true,
                 new StreamTransformationFilter(decryptor,
                                                new StringSink(decryptedtext)
                 )
    );

    // Write decrypted data to decrypted.txt
    ofstream decfile("UserData.txt");
    decfile << decryptedtext;
    decfile.close();

    cout << "Decrypted data saved to decrypted.txt" << endl;

    return 0;
}