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

// ==================== RSA Constants ====================

/// @brief RSA key sizes in bits
#define RSA_2048_KEY_SIZE 2048
#define RSA_4096_KEY_SIZE 4096

/// @brief RSA key sizes in bytes
#define RSA_2048_KEY_BYTES 256
#define RSA_4096_KEY_BYTES 512

/// @brief Maximum RSA key component size
#define RSA_MAX_MODULUS_SIZE 512

/// @brief RSA public exponent (65537 = 0x10001)
#define RSA_PUBLIC_EXPONENT 65537

/// @brief Maximum digital signature size
#define MAX_SIGNATURE_SIZE 512

/// @brief SHA-256 block size for HMAC
#define SHA256_BLOCK_SIZE 64

/// @brief HMAC-SHA256 output size
#define HMAC_SHA256_SIZE 32

// ==================== RSA Structures ====================

/**
 * @brief RSA key pair structure for asymmetric encryption and digital signatures
 * 
 * Contains both public and private key components for RSA operations.
 * Implements simplified RSA for educational purposes with key sizes up to 4096 bits.
 * 
 * Key Components:
 * - n: Modulus (public) - n = p * q
 * - e: Public exponent (typically 65537)
 * - d: Private exponent
 * - p, q: Prime factors (private)
 * - dp, dq, qinv: CRT optimization values
 */
typedef struct {
    uint8_t n[RSA_MAX_MODULUS_SIZE];      /**< Modulus (n = p * q) */
    uint8_t e[4];                          /**< Public exponent (usually 65537) */
    uint8_t d[RSA_MAX_MODULUS_SIZE];      /**< Private exponent */
    uint8_t p[RSA_MAX_MODULUS_SIZE / 2];  /**< First prime factor */
    uint8_t q[RSA_MAX_MODULUS_SIZE / 2];  /**< Second prime factor */
    uint8_t dp[RSA_MAX_MODULUS_SIZE / 2]; /**< d mod (p-1) for CRT */
    uint8_t dq[RSA_MAX_MODULUS_SIZE / 2]; /**< d mod (q-1) for CRT */
    uint8_t qinv[RSA_MAX_MODULUS_SIZE / 2]; /**< q^-1 mod p for CRT */
    uint32_t key_bits;                     /**< Key size in bits (2048 or 4096) */
    uint32_t modulus_bytes;               /**< Modulus size in bytes */
    bool has_private_key;                  /**< Whether private key components are present */
    bool is_initialized;                   /**< Whether key is properly initialized */
} RSAKeyPair;

/**
 * @brief RSA public key structure (for encryption and signature verification)
 */
typedef struct {
    uint8_t n[RSA_MAX_MODULUS_SIZE];      /**< Modulus */
    uint8_t e[4];                          /**< Public exponent */
    uint32_t key_bits;                     /**< Key size in bits */
    uint32_t modulus_bytes;               /**< Modulus size in bytes */
    bool is_initialized;                   /**< Whether key is properly initialized */
} RSAPublicKey;

/**
 * @brief Digital signature algorithm enumeration
 */
typedef enum {
    SIGNATURE_ALG_RSA_SHA256 = 1,   /**< RSA with SHA-256 */
    SIGNATURE_ALG_RSA_SHA384 = 2,   /**< RSA with SHA-384 */
    SIGNATURE_ALG_RSA_SHA512 = 3,   /**< RSA with SHA-512 */
    SIGNATURE_ALG_HMAC_SHA256 = 10  /**< HMAC-SHA256 (symmetric) */
} SignatureAlgorithm;

/**
 * @brief Digital signature structure
 * 
 * Contains the signature bytes and metadata about the signature algorithm.
 */
typedef struct {
    uint8_t signature[MAX_SIGNATURE_SIZE]; /**< Signature bytes */
    uint32_t signature_len;                /**< Actual signature length */
    SignatureAlgorithm algorithm;          /**< Signature algorithm used */
    bool is_valid;                         /**< Signature validity flag */
} DigitalSignature;

/**
 * @brief HMAC-SHA256 context for incremental computation
 * 
 * Implements HMAC according to RFC 2104:
 * HMAC(K,m) = H((K' ⊕ opad) || H((K' ⊕ ipad) || m))
 */
typedef struct {
    uint8_t key[SHA256_BLOCK_SIZE];       /**< Padded key (K') */
    uint8_t o_key_pad[SHA256_BLOCK_SIZE]; /**< Outer key pad (K' ⊕ opad) */
    uint8_t i_key_pad[SHA256_BLOCK_SIZE]; /**< Inner key pad (K' ⊕ ipad) */
    HashContext* inner_hash;               /**< Inner hash context */
    bool is_initialized;                   /**< Initialization status */
} HMACContext;

// ==================== RSA Functions ====================

/**
 * @brief Generates a new RSA key pair
 * @param key_pair Pointer to RSAKeyPair structure to store the generated key
 * @param key_bits Key size in bits (2048 or 4096)
 * @return True if successful, false on error
 * 
 * Generates a cryptographically secure RSA key pair using random prime generation.
 * Uses public exponent e = 65537 (0x10001) for efficiency and security.
 */
bool rsa_generate_keypair(RSAKeyPair* key_pair, uint32_t key_bits);

/**
 * @brief Extracts public key from RSA key pair
 * @param key_pair Source RSA key pair
 * @param public_key Destination public key structure
 * @return True if successful, false on error
 */
bool rsa_get_public_key(const RSAKeyPair* key_pair, RSAPublicKey* public_key);

/**
 * @brief Encrypts data using RSA public key (PKCS#1 v1.5 padding)
 * @param public_key RSA public key for encryption
 * @param plaintext Input data to encrypt
 * @param plaintext_len Length of input data (max: modulus_bytes - 11)
 * @param ciphertext Output buffer for encrypted data
 * @param ciphertext_size Size of output buffer (should be >= modulus_bytes)
 * @return Length of encrypted data, or 0 on error
 * 
 * Encryption formula: C = M^e mod n
 * Maximum plaintext size: key_size_bytes - 11 (PKCS#1 v1.5 padding overhead)
 */
size_t rsa_encrypt(const RSAPublicKey* public_key, 
                   const uint8_t* plaintext, size_t plaintext_len,
                   uint8_t* ciphertext, size_t ciphertext_size);

/**
 * @brief Decrypts data using RSA private key
 * @param key_pair RSA key pair with private key
 * @param ciphertext Input encrypted data
 * @param ciphertext_len Length of encrypted data
 * @param plaintext Output buffer for decrypted data
 * @param plaintext_size Size of output buffer
 * @return Length of decrypted data, or 0 on error
 * 
 * Decryption formula: M = C^d mod n
 */
size_t rsa_decrypt(const RSAKeyPair* key_pair,
                   const uint8_t* ciphertext, size_t ciphertext_len,
                   uint8_t* plaintext, size_t plaintext_size);

/**
 * @brief Signs data using RSA private key (PKCS#1 v1.5 signature)
 * @param key_pair RSA key pair with private key
 * @param data Data to sign
 * @param data_len Length of data
 * @param signature Output signature structure
 * @return True if successful, false on error
 * 
 * Signature process:
 * 1. Hash the data using SHA-256
 * 2. Apply PKCS#1 v1.5 signature padding
 * 3. Compute S = padded_hash^d mod n
 */
bool rsa_sign(const RSAKeyPair* key_pair,
              const uint8_t* data, size_t data_len,
              DigitalSignature* signature);

/**
 * @brief Verifies RSA signature
 * @param public_key RSA public key for verification
 * @param data Original data that was signed
 * @param data_len Length of data
 * @param signature Signature to verify
 * @return True if signature is valid, false otherwise
 * 
 * Verification process:
 * 1. Compute M = S^e mod n
 * 2. Verify PKCS#1 v1.5 padding
 * 3. Extract hash and compare with computed hash of data
 */
bool rsa_verify(const RSAPublicKey* public_key,
                const uint8_t* data, size_t data_len,
                const DigitalSignature* signature);

/**
 * @brief Destroys RSA key pair and securely clears memory
 * @param key_pair RSA key pair to destroy
 */
void rsa_keypair_destroy(RSAKeyPair* key_pair);

/**
 * @brief Exports RSA public key to PEM format
 * @param public_key RSA public key to export
 * @param pem_output Output buffer for PEM string
 * @param pem_size Size of output buffer
 * @return True if successful, false on error
 */
bool rsa_export_public_key_pem(const RSAPublicKey* public_key, 
                               char* pem_output, size_t pem_size);

/**
 * @brief Imports RSA public key from PEM format
 * @param pem_input PEM format public key string
 * @param public_key Output RSA public key structure
 * @return True if successful, false on error
 */
bool rsa_import_public_key_pem(const char* pem_input, RSAPublicKey* public_key);

// ==================== HMAC Functions (RFC 2104) ====================

/**
 * @brief Creates HMAC-SHA256 context for incremental computation
 * @param key HMAC key (any length, will be processed)
 * @param key_len Length of key
 * @return Pointer to HMACContext, or NULL on failure
 * 
 * Key processing:
 * - If key > 64 bytes: key = SHA256(key)
 * - If key < 64 bytes: pad with zeros
 */
HMACContext* hmac_sha256_create(const uint8_t* key, size_t key_len);

/**
 * @brief Updates HMAC with more data
 * @param ctx HMAC context
 * @param data Data to add to HMAC
 * @param data_len Length of data
 * @return True if successful, false on error
 */
bool hmac_sha256_update(HMACContext* ctx, const uint8_t* data, size_t data_len);

/**
 * @brief Finalizes HMAC computation and gets result
 * @param ctx HMAC context
 * @param hmac Output buffer for HMAC (32 bytes)
 * @return True if successful, false on error
 */
bool hmac_sha256_final(HMACContext* ctx, uint8_t* hmac);

/**
 * @brief Destroys HMAC context
 * @param ctx HMAC context to destroy
 */
void hmac_sha256_destroy(HMACContext* ctx);

/**
 * @brief Computes HMAC-SHA256 in one call (RFC 2104 compliant)
 * @param key HMAC key
 * @param key_len Length of key
 * @param data Data to compute HMAC for
 * @param data_len Length of data
 * @param hmac Output buffer for HMAC (32 bytes)
 * @return True if successful, false on error
 * 
 * Formula: HMAC(K,m) = H((K' ⊕ opad) || H((K' ⊕ ipad) || m))
 * Where:
 * - K' is the key padded to block size
 * - opad = 0x5c repeated 64 times
 * - ipad = 0x36 repeated 64 times
 */
bool hmac_sha256(const uint8_t* key, size_t key_len,
                 const uint8_t* data, size_t data_len,
                 uint8_t* hmac);

/**
 * @brief Verifies HMAC-SHA256 in constant time
 * @param key HMAC key
 * @param key_len Length of key
 * @param data Data to verify
 * @param data_len Length of data
 * @param expected_hmac Expected HMAC value (32 bytes)
 * @return True if HMAC matches, false otherwise
 * 
 * Uses constant-time comparison to prevent timing attacks.
 */
bool hmac_sha256_verify(const uint8_t* key, size_t key_len,
                        const uint8_t* data, size_t data_len,
                        const uint8_t* expected_hmac);

// ==================== Combined Digital Signature ====================

/**
 * @brief Signs data with specified algorithm
 * @param algorithm Signature algorithm to use
 * @param key_or_keypair RSAKeyPair* for RSA, uint8_t* key for HMAC
 * @param key_len For HMAC only - key length
 * @param data Data to sign
 * @param data_len Length of data
 * @param signature Output signature
 * @return True if successful, false on error
 */
bool digital_sign(SignatureAlgorithm algorithm,
                  const void* key_or_keypair, size_t key_len,
                  const uint8_t* data, size_t data_len,
                  DigitalSignature* signature);

/**
 * @brief Verifies digital signature with specified algorithm
 * @param algorithm Signature algorithm used
 * @param key_or_pubkey RSAPublicKey* for RSA, uint8_t* key for HMAC
 * @param key_len For HMAC only - key length
 * @param data Original data
 * @param data_len Length of data
 * @param signature Signature to verify
 * @return True if signature is valid, false otherwise
 */
bool digital_verify(SignatureAlgorithm algorithm,
                    const void* key_or_pubkey, size_t key_len,
                    const uint8_t* data, size_t data_len,
                    const DigitalSignature* signature);

// ==================== Self-Test Functions ====================

/**
 * @brief Runs self-test for AES implementation
 * @return True if all tests pass, false on failure
 */
bool crypto_aes_self_test();

/**
 * @brief Runs self-test for RSA implementation
 * @return True if all tests pass, false on failure
 */
bool crypto_rsa_self_test();

/**
 * @brief Runs self-test for HMAC implementation
 * @return True if all tests pass, false on failure
 */
bool crypto_hmac_self_test();

/**
 * @brief Runs self-test for SHA-256 implementation
 * @return True if all tests pass, false on failure
 */
bool crypto_sha256_self_test();

/**
 * @brief Runs all cryptographic self-tests
 * @return True if all tests pass, false on failure
 */
bool crypto_self_test_all();

#ifdef __cplusplus
}
#endif

#endif // CRYPTO_H