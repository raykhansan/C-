#include <iostream>
#include <string>
#include <cryptopp/aes.h>
#include <cryptopp/filters.h>
#include <cryptopp/modes.h>
#include <cryptopp/hex.h>

using namespace std;
using namespace CryptoPP;

void printHex(const unsigned char* data, size_t size) {
    for (size_t i = 0; i < size; i++) {
        printf("%02x ", data[i]);
    }
    printf("\n");
}

int main() {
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

    // === Ready for encryption/decryption... ===

    return 0;
}
