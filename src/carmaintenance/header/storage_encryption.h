/**
 * @file storage_encryption.h
 * @brief Storage Encryption - Depolamada Veri Güvenliği
 * 
 * Field-level encryption helpers for sensitive data storage.
 * 
 * @author Kişi-3 (Veri Güvenliği - Depolamada)
 * @date 29 Ekim 2025
 */

#ifndef STORAGE_ENCRYPTION_H
#define STORAGE_ENCRYPTION_H

#include <stdbool.h>
#include <stddef.h>

// Constants
#define PASSWORD_HASH_SIZE 64    // SHA-256 hex output
#define SALT_SIZE 32             // 256-bit salt
#define SALT_HEX_SIZE 65         // Hex representation + null
#define ENCRYPTED_FIELD_MAX 1024 // Max encrypted field size

/**
 * @brief Hash password securely (PBKDF2-HMAC-SHA256)
 * 
 * Uses 100,000 iterations for password hashing.
 * Each password gets unique salt.
 * 
 * @param password Plain text password
 * @param hash_output Output hash (hex string, 65 bytes)
 * @param salt_output Output salt (hex string, 65 bytes)
 * @return true if successful
 * 
 * @security OWASP recommended: PBKDF2 with 100k+ iterations
 * @security Unique salt per password (prevents rainbow tables)
 */
bool hash_password_secure(const char* password, 
                         char* hash_output, 
                         char* salt_output);

/**
 * @brief Verify password against stored hash
 * 
 * @param password Plain text password to verify
 * @param stored_hash Stored hash (hex string)
 * @param stored_salt Stored salt (hex string)
 * @return true if password matches
 * 
 * @security Constant-time comparison (prevents timing attacks)
 */
bool verify_password_secure(const char* password,
                           const char* stored_hash,
                           const char* stored_salt);

/**
 * @brief Encrypt sensitive field (AES-256-GCM stub)
 * 
 * Encrypts a database field value.
 * 
 * @param plaintext Plain text data
 * @param ciphertext_hex Output encrypted data (hex)
 * @param iv_hex Output initialization vector (hex)
 * @return true if successful
 * 
 * @note STUB IMPLEMENTATION - Uses XOR for demonstration
 * @todo Replace with real AES-256-GCM in production
 */
bool encrypt_sensitive_field(const char* plaintext,
                            char* ciphertext_hex,
                            char* iv_hex);

/**
 * @brief Decrypt sensitive field
 * 
 * @param ciphertext_hex Encrypted data (hex)
 * @param iv_hex Initialization vector (hex)
 * @param plaintext Output plain text
 * @return true if successful
 */
bool decrypt_sensitive_field(const char* ciphertext_hex,
                            const char* iv_hex,
                            char* plaintext);

/**
 * @brief Derive encryption key from master key
 * 
 * Uses HKDF to derive table-specific encryption keys.
 * 
 * @param master_key Master encryption key
 * @param context Context string (e.g., "EXPENSES_TABLE")
 * @param derived_key Output derived key (32 bytes)
 * @return true if successful
 */
bool derive_table_key(const unsigned char* master_key,
                     const char* context,
                     unsigned char* derived_key);

#endif // STORAGE_ENCRYPTION_H
