/**
 * @file password_utils.cpp
 * @brief Simple password hashing implementation
 */

#include "password_utils.h"
#include <sstream>
#include <iomanip>

/**
 * @brief Simple hash function (djb2 algorithm)
 * NOTE: This is NOT cryptographically secure!
 * For production use bcrypt, scrypt, or PBKDF2
 */
std::string simple_hash(const std::string& password) {
    unsigned long hash = 5381;
    
    for (char c : password) {
        hash = ((hash << 5) + hash) + c; // hash * 33 + c
    }
    
    // Convert to hex string
    std::stringstream ss;
    ss << std::hex << std::setfill('0') << std::setw(16) << hash;
    return ss.str();
}

/**
 * @brief Verify password against hash
 */
bool verify_password(const std::string& password, const std::string& hash) {
    return simple_hash(password) == hash;
}
