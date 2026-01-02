#include "CaesarCipher.hpp"
#include "CipherMode.hpp"

#include <iostream>
#include <string>
#include <vector>

/** Class to perform Caesar Cipher operations 
 * \file CaesarCipher.cpp
 * \brief Contains the definitions of the CaesarCipher class for numeric input
 * 
 * \param key: The cipher key
*/

CaesarCipher::CaesarCipher(const size_t key) : key_{key}
{
}

/** Class to perform Caesar Cipher operations
 * \file CaesarCipher.cpp
 * \brief Constructor that takes a string key and converts it to size_t
 * 
 * \param keyString The cipher key as a string
 */

CaesarCipher::CaesarCipher(const std::string& keyString)
{
    // Process keyString to key
    int check{0};
    for (const auto& elem : keyString) {
        if (!std::isdigit(elem)) {
            std::cerr
                << "[error] cipher key must be an unsigned long integer for Caesar cipher,\n"
                << "        the supplied key (" << keyString
                << ") could not be successfully converted" << std::endl;
            check = 1;
        }
    }
    if (check == 0) {
        key_ = std::stoul(keyString);
    };
};

/** Member function to apply the Caesar cipher
 * \file CaesarCipher.cpp
 * \brief Apply the Caesar cipher to the input text
 * 
 * \param inputText The text to be encrypted/decrypted
 * \param mode The cipher mode (Encrypt/Decrypt)
 * 
 * \return The encrypted/decrypted text
 */

std::string CaesarCipher::applyCipher(const std::string& inputText,
                                      const CipherMode mode)
{
    // Create the output string and input variables
    std::size_t key = key_;
    std::size_t alphabetSize = alphabetSize_;
    std::vector<char> alphabet = alphabet_;
    std::string outputText;

    // Make sure that the key is in the range 0 - 25
    const std::size_t truncatedKey{key % alphabetSize};

    // Loop over the input text
    char processedChar{'x'};
    for (const auto& origChar : inputText) {
        // For each character in the input text, find the corresponding position in
        // the alphabet by using an indexed loop over the alphabet container
        for (size_t i{0}; i < alphabetSize; ++i) {
            if (origChar == alphabet[i]) {
                // Apply the appropriate shift (depending on whether we're encrypting
                // or decrypting) and determine the new character
                // Can then break out of the loop over the alphabet
                if (mode == CipherMode::Encrypt) {
                    processedChar = alphabet[(i + truncatedKey) % alphabetSize];
                } else {
                    processedChar = alphabet[(i + alphabetSize - truncatedKey) %
                                             alphabetSize];
                }
                break;
            }
        }

        // Add the new character to the output text
        outputText += processedChar;
    }

    return outputText;
}