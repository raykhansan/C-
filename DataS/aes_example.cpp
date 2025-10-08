// aes_example.cpp
#include <iostream>
#include <string>
#include <cryptopp/aes.h>
#include <cryptopp/filters.h>
#include <cryptopp/modes.h>
#include <cryptopp/hex.h>

using namespace std;
using namespace CryptoPP;

int main() {
    string plaintext = "This is a secret message!";
    string key = "0123456789abcdef"; // 16 bytes (128 bits) AES Key
    string iv = "abcdef9876543210";  // 16 bytes IV (Initialization Vector)

    string ciphertext, decrypted;

    // AES Encryption (CBC mode)
    CBC_Mode<AES>::Encryption encryptor((byte*)key.c_str(), key.size(), (byte*)iv.c_str());
    StringSource(plaintext, true,
                 new StreamTransformationFilter(encryptor,
                                                new StringSink(ciphertext)
                 )
    );

    cout << "Original text: " << plaintext << endl;

    // Encode ciphertext to HEX (for readable display)
    string encodedCipher;
    StringSource(ciphertext, true,
                 new HexEncoder(
                         new StringSink(encodedCipher)
                 )
    );

    cout << "Encrypted (HEX): " << encodedCipher << endl;

    // AES Decryption
    CBC_Mode<AES>::Decryption decryptor((byte*)key.c_str(), key.size(), (byte*)iv.c_str());
    StringSource(ciphertext, true,
                 new StreamTransformationFilter(decryptor,
                                                new StringSink(decrypted)
                 )
    );

    cout << "Decrypted text: " << decrypted << endl;

    return 0;
}
