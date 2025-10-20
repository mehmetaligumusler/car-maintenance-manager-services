/**
 * @file password_utils.h
 * @brief Simple password hashing utilities
 */

#ifndef PASSWORD_UTILS_H
#define PASSWORD_UTILS_H

#include <string>

/**
 * @brief Simple hash function for passwords (NOT CRYPTOGRAPHICALLY SECURE)
 * This is a basic implementation for educational purposes.
 * For production, use bcrypt, SHA-256, or similar.
 */
std::string simple_hash(const std::string& password);

/**
 * @brief Verify password against hash
 */
bool verify_password(const std::string& password, const std::string& hash);

#endif // PASSWORD_UTILS_H
