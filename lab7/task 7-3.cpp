#include <iostream>
#include <string>

std::string caesarCipher(const std::string& text, int shift) {
    std::string result = text;
    for (char& c : result) {
        if (std::isalpha(static_cast<unsigned char>(c))) {
            char base = std::isupper(static_cast<unsigned char>(c)) ? 'A' : 'a';
            c = (c - base + shift % 26 + 26) % 26 + base;
        }
    }
    return result;
}

int main() {
    std::string original = "Hello, World!";
    std::string encrypted = caesarCipher(original, 3);
    std::string decrypted = caesarCipher(encrypted, -3);

    std::cout << "Original: " << original << "\n";
    std::cout << "Encrypted: " << encrypted << "\n"; // Khoor, Zruog!
    std::cout << "Decrypted: " << decrypted << "\n"; // Hello, World!

    return 0;
}
