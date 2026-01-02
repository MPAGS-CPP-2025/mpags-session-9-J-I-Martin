#ifndef MPAGSCIPHER_CAESARCIPHER_HPP
#define MPAGSCIPHER_CAESARCIPHER_HPP

#include "CipherMode.hpp"

#include <iostream>
#include <string>
#include <vector>

/** Class to perform Caesar Cipher operations 
 * \file CaesarCipher.hpp
 * \brief Contains the declarations of the CaesarCipher class
*/

class CaesarCipher {
  public:
    // Member functions
    std::string applyCipher(const std::string& inputText,
                            const CipherMode mode);
    // Constructors
    explicit CaesarCipher(const size_t key_);
    explicit CaesarCipher(const std::string& keyString);

  private:
    size_t key_{0};    ///< The cipher key
    // Create the alphabet container
    const std::vector<char> alphabet_ = {
        'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K', 'L', 'M',
        'N', 'O', 'P', 'Q', 'R', 'S', 'T', 'U', 'V', 'W', 'X', 'Y', 'Z'};
    const std::size_t alphabetSize_{alphabet_.size()};
};

#endif    // MPAGSCIPHER_CAESARCIPHER_HPP