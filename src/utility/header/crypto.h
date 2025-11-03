/**
 * @file crypto.h
 * @brief Cryptographic operations for data protection
 *
 * This file provides cryptographic functions including AES encryption,
 * hashing, and key derivation for protecting sensitive data.
 */

#ifndef CRYPTO_H
#define CRYPTO_H

#include "commonTypes.h"
#include "secureMemory.h"
#include <cstddef>

#ifdef __cplusplus
extern "C" {
#endif

/// @brief AES key sizes in bytes
#define AES_128_KEY_SIZE 16
#define AES_192_KEY_SIZE 24
#define AES_256_KEY_SIZE 32

/// @brief AES block size in bytes
#define AES_BLOCK_SIZE 16

/// @brief SHA-256 hash size in bytes
#define SHA256_HASH_SIZE 32

/// @brief Maximum salt size for key derivation
#define MAX_SALT_SIZE 32

/// @brief Default iterations for PBKDF2
#define DEFAULT_PBKDF2_ITERATIONS 100000

/**
 * @brief AES encryption/decryption context
 */
typedef struct {
    uint8_t key[AES_256_KEY_SIZE];    /**< Encryption key */
    uint8_t iv[AES_BLOCK_SIZE];       /**< Initialization vector */
    uint32_t key_size;                /**< Key size in bytes */
} AESContext;

/**
 * @brief Hash context for cryptographic hashing
 */
typedef struct {
    uint8_t hash[SHA256_HASH_SIZE];   /**< Computed hash */
    bool is_finalized;                /**< Whether hash is finalized */
    void* internal_ctx;               /**< Internal hash context */
} HashContext;

/**
 * @brief Initializes the cryptographic library
 * @return True if successful, false on error
 */
bool crypto_init();

/**
 * @brief Cleans up the cryptographic library
 */
void crypto_cleanup();

// ==================== AES Encryption/Decryption ====================

/**
 * @brief Creates a new AES context with random key and IV
 * @param key_size Key size (16, 24, or 32 bytes for AES-128/192/256)
 * @return Pointer to AESContext, or NULL on failure
 */
AESContext* aes_context_create(uint32_t key_size);

/**
 * @brief Creates AES context from existing key and IV
 * @param key Encryption key
 * @param key_size Key size in bytes
 * @param iv Initialization vector (16 bytes)
 * @return Pointer to AESContext, or NULL on failure
 */
AESContext* aes_context_create_from_key(const uint8_t* key, uint32_t key_size, const uint8_t* iv);

/**
 * @brief Destroys an AES context and securely clears memory
 * @param ctx Pointer to AESContext to destroy
 */
void aes_context_destroy(AESContext* ctx);

/**
 * @brief Encrypts data using AES-CBC mode
 * @param ctx AES context
 * @param plaintext Input data to encrypt
 * @param plaintext_len Length of input data
 * @param ciphertext Output buffer for encrypted data
 * @param ciphertext_len Size of output buffer (should be >= plaintext_len + padding)
 * @return Length of encrypted data, or 0 on error
 */
size_t aes_encrypt_cbc(const AESContext* ctx, const uint8_t* plaintext, size_t plaintext_len,
                       uint8_t* ciphertext, size_t ciphertext_len);

/**
 * @brief Decrypts data using AES-CBC mode
 * @param ctx AES context
 * @param ciphertext Input encrypted data
 * @param ciphertext_len Length of encrypted data
 * @param plaintext Output buffer for decrypted data
 * @param plaintext_len Size of output buffer
 * @return Length of decrypted data, or 0 on error
 */
size_t aes_decrypt_cbc(const AESContext* ctx, const uint8_t* ciphertext, size_t ciphertext_len,
                       uint8_t* plaintext, size_t plaintext_len);

/**
 * @brief Encrypts a string and returns base64-encoded result
 * @param ctx AES context
 * @param plaintext_str Input string to encrypt
 * @param output Output buffer for base64-encoded ciphertext
 * @param output_size Size of output buffer
 * @return True if successful, false on error
 */
bool aes_encrypt_string(const AESContext* ctx, const char* plaintext_str, 
                       char* output, size_t output_size);

/**
 * @brief Decrypts a base64-encoded string
 * @param ctx AES context
 * @param ciphertext_b64 Base64-encoded ciphertext
 * @param output Output buffer for decrypted string
 * @param output_size Size of output buffer
 * @return True if successful, false on error
 */
bool aes_decrypt_string(const AESContext* ctx, const char* ciphertext_b64,
                       char* output, size_t output_size);

// ==================== Hashing ====================

/**
 * @brief Creates a new hash context
 * @return Pointer to HashContext, or NULL on failure
 */
HashContext* hash_context_create();

/**
 * @brief Updates hash with new data
 * @param ctx Hash context
 * @param data Data to add to hash
 * @param data_len Length of data
 * @return True if successful, false on error
 */
bool hash_update(HashContext* ctx, const uint8_t* data, size_t data_len);

/**
 * @brief Finalizes hash computation
 * @param ctx Hash context
 * @return True if successful, false on error
 */
bool hash_finalize(HashContext* ctx);

/**
 * @brief Gets the computed hash
 * @param ctx Hash context (must be finalized)
 * @param hash Output buffer for hash (32 bytes for SHA-256)
 * @return True if successful, false on error
 */
bool hash_get_result(const HashContext* ctx, uint8_t* hash);

/**
 * @brief Destroys hash context
 * @param ctx Hash context to destroy
 */
void hash_context_destroy(HashContext* ctx);

/**
 * @brief Computes SHA-256 hash of data in one call
 * @param data Input data
 * @param data_len Length of input data
 * @param hash Output buffer for hash (32 bytes)
 * @return True if successful, false on error
 */
bool sha256_hash(const uint8_t* data, size_t data_len, uint8_t* hash);

/**
 * @brief Computes SHA-256 hash of a string
 * @param str Input string
 * @param hash Output buffer for hash (32 bytes)
 * @return True if successful, false on error
 */
bool sha256_hash_string(const char* str, uint8_t* hash);

// ==================== Key Derivation ====================

/**
 * @brief Derives a key from password using PBKDF2-SHA256
 * @param password Input password
 * @param password_len Length of password
 * @param salt Salt for key derivation
 * @param salt_len Length of salt
 * @param iterations Number of iterations
 * @param key_len Desired key length
 * @param derived_key Output buffer for derived key
 * @return True if successful, false on error
 */
bool pbkdf2_derive_key(const char* password, size_t password_len,
                      const uint8_t* salt, size_t salt_len,
                      uint32_t iterations, size_t key_len,
                      uint8_t* derived_key);

/**
 * @brief Generates a random salt for key derivation
 * @param salt Output buffer for salt
 * @param salt_len Length of salt to generate
 * @return True if successful, false on error
 */
bool generate_salt(uint8_t* salt, size_t salt_len);

// ==================== Utility Functions ====================

/**
 * @brief Encodes binary data to base64
 * @param data Input binary data
 * @param data_len Length of input data
 * @param output Output buffer for base64 string
 * @param output_size Size of output buffer
 * @return True if successful, false on error
 */
bool base64_encode(const uint8_t* data, size_t data_len, char* output, size_t output_size);

/**
 * @brief Decodes base64 string to binary data
 * @param base64_str Input base64 string
 * @param output Output buffer for binary data
 * @param output_size Size of output buffer
 * @param decoded_len Pointer to store length of decoded data
 * @return True if successful, false on error
 */
bool base64_decode(const char* base64_str, uint8_t* output, size_t output_size, size_t* decoded_len);

/**
 * @brief Converts binary data to hexadecimal string
 * @param data Input binary data
 * @param data_len Length of input data
 * @param hex_output Output buffer for hex string
 * @param hex_output_size Size of output buffer
 * @return True if successful, false on error
 */
bool binary_to_hex(const uint8_t* data, size_t data_len, char* hex_output, size_t hex_output_size);

/**
 * @brief Converts hexadecimal string to binary data
 * @param hex_str Input hex string
 * @param output Output buffer for binary data
 * @param output_size Size of output buffer
 * @param decoded_len Pointer to store length of decoded data
 * @return True if successful, false on error
 */
bool hex_to_binary(const char* hex_str, uint8_t* output, size_t output_size, size_t* decoded_len);

#ifdef __cplusplus
}
#endif

#endif // CRYPTO_H