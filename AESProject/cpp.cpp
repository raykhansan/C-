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
    string key = "0123456789abcdef"; // 16 bytes (AES-128)
    string iv = "abcdef9876543210";  // 16 bytes (IV)

    string ciphertext, decrypted;

    // Encrypt
    CBC_Mode<AES>::Encryption encryptor((CryptoPP::byte*)key.c_str(), key.size(), (CryptoPP::byte*)iv.c_str());
    StringSource(plaintext, true,
                 new StreamTransformationFilter(encryptor, new StringSink(ciphertext))
    );

    // Display encrypted (HEX encoded)
    string encoded;
    StringSource(ciphertext, true, new HexEncoder(new StringSink(encoded)));
    cout << "Encrypted (HEX): " << encoded << endl;

    // Decrypt
    CBC_Mode<AES>::Decryption decryptor((CryptoPP::byte*)key.c_str(), key.size(), (CryptoPP::byte*)iv.c_str());
    StringSource(ciphertext, true,
                 new StreamTransformationFilter(decryptor, new StringSink(decrypted))
    );

    cout << "Decrypted text: " << decrypted << endl;
    return 0;
}
