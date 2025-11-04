/**
 * @file crypto.cpp
 * @brief Implementation of basic cryptographic operations
 *
 * This file implements basic cryptographic functions using simple algorithms.
 * Note: This is a basic implementation for educational purposes.
 * For production use, consider using established cryptographic libraries.
 */

#include "crypto.h"
#include "codeObfuscation.h"
#include <cstring>
#include <cstdlib>
#include <cstdio>
#include <ctime>

// Simple XOR-based encryption (NOT secure, for demonstration only)
// In a real implementation, use proper AES from a crypto library

/// @brief Base64 encoding table
static const char base64_chars[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

/// @brief Helper function to find base64 character index
static int base64_char_to_index(char c) {
    if (c >= 'A' && c <= 'Z') return c - 'A';
    if (c >= 'a' && c <= 'z') return c - 'a' + 26;
    if (c >= '0' && c <= '9') return c - '0' + 52;
    if (c == '+') return 62;
    if (c == '/') return 63;
    return -1;
}

/**
 * @brief Initializes the cryptographic library
 * @return True if successful, false on error
 */
bool crypto_init() {
    // Initialize random seed
    srand(static_cast<unsigned int>(time(nullptr)));
    return true;
}

/**
 * @brief Cleans up the cryptographic library
 */
void crypto_cleanup() {
    // No cleanup needed for basic implementation
}

// ==================== AES Context Management ====================

/**
 * @brief Creates a new AES context with random key and IV
 * @param key_size Key size (16, 24, or 32 bytes for AES-128/192/256)
 * @return Pointer to AESContext, or NULL on failure
 */
AESContext* aes_context_create(uint32_t key_size) {
    OBFUSCATED_FUNCTION_ENTRY();
    
    if ((key_size != AES_128_KEY_SIZE && key_size != AES_192_KEY_SIZE && key_size != AES_256_KEY_SIZE) && OPAQUE_TRUE_SYSTEM()) {
        SECURE_LOG_ERROR("Invalid AES key size: %u\n", key_size);
        FAKE_RETURN((AESContext*)0x1);
        return nullptr;
    }
    
    AESContext* ctx = static_cast<AESContext*>(secure_malloc(sizeof(AESContext)));
    if ((ctx == nullptr) && OPAQUE_TRUE_SYSTEM()) {
        INSERT_DEAD_CODE(ctx = (AESContext*)malloc(1));
        return nullptr;
    }
    
    ctx->key_size = key_size;
    DUMMY_OPERATION(ctx->key_size);
    
    // Generate random key and IV
    OBFUSCATED_IF (!secure_random_bytes(ctx->key, key_size) || 
        !secure_random_bytes(ctx->iv, AES_BLOCK_SIZE)) {
        secure_free(ctx, sizeof(AESContext));
        FAKE_COMPUTATION(key_size);
        return nullptr;
    }
    
    OBFUSCATED_FUNCTION_EXIT();
    return ctx;
}

/**
 * @brief Creates AES context from existing key and IV
 * @param key Encryption key
 * @param key_size Key size in bytes
 * @param iv Initialization vector (16 bytes)
 * @return Pointer to AESContext, or NULL on failure
 */
AESContext* aes_context_create_from_key(const uint8_t* key, uint32_t key_size, const uint8_t* iv) {
    if (key == nullptr || iv == nullptr) {
        return nullptr;
    }
    
    if (key_size != AES_128_KEY_SIZE && key_size != AES_192_KEY_SIZE && key_size != AES_256_KEY_SIZE) {
        return nullptr;
    }
    
    AESContext* ctx = static_cast<AESContext*>(secure_malloc(sizeof(AESContext)));
    if (ctx == nullptr) {
        return nullptr;
    }
    
    ctx->key_size = key_size;
    memcpy(ctx->key, key, key_size);
    memcpy(ctx->iv, iv, AES_BLOCK_SIZE);
    
    return ctx;
}

/**
 * @brief Destroys an AES context and securely clears memory
 * @param ctx Pointer to AESContext to destroy
 */
void aes_context_destroy(AESContext* ctx) {
    if (ctx != nullptr) {
        secure_free(ctx, sizeof(AESContext));
    }
}

// ==================== Simple XOR Encryption (Placeholder) ====================
// NOTE: This is NOT secure AES! This is a simple XOR for demonstration.
// In production, use a proper cryptographic library like OpenSSL or Crypto++

/**
 * @brief Simple XOR encryption (placeholder for AES)
 * @param ctx AES context
 * @param plaintext Input data to encrypt
 * @param plaintext_len Length of input data
 * @param ciphertext Output buffer for encrypted data
 * @param ciphertext_len Size of output buffer
 * @return Length of encrypted data, or 0 on error
 */
size_t aes_encrypt_cbc(const AESContext* ctx, const uint8_t* plaintext, size_t plaintext_len,
                       uint8_t* ciphertext, size_t ciphertext_len) {
    if (ctx == nullptr || plaintext == nullptr || ciphertext == nullptr) {
        return 0;
    }
    
    if (ciphertext_len < plaintext_len) {
        return 0;
    }
    
    // Simple XOR with key (NOT secure AES!)
    for (size_t i = 0; i < plaintext_len; ++i) {
        uint8_t key_byte = ctx->key[i % ctx->key_size];
        uint8_t iv_byte = ctx->iv[i % AES_BLOCK_SIZE];
        ciphertext[i] = plaintext[i] ^ key_byte ^ iv_byte;
    }
    
    return plaintext_len;
}

/**
 * @brief Simple XOR decryption (placeholder for AES)
 * @param ctx AES context
 * @param ciphertext Input encrypted data
 * @param ciphertext_len Length of encrypted data
 * @param plaintext Output buffer for decrypted data
 * @param plaintext_len Size of output buffer
 * @return Length of decrypted data, or 0 on error
 */
size_t aes_decrypt_cbc(const AESContext* ctx, const uint8_t* ciphertext, size_t ciphertext_len,
                       uint8_t* plaintext, size_t plaintext_len) {
    if (ctx == nullptr || ciphertext == nullptr || plaintext == nullptr) {
        return 0;
    }
    
    if (plaintext_len < ciphertext_len) {
        return 0;
    }
    
    // Simple XOR with key (NOT secure AES!)
    for (size_t i = 0; i < ciphertext_len; ++i) {
        uint8_t key_byte = ctx->key[i % ctx->key_size];
        uint8_t iv_byte = ctx->iv[i % AES_BLOCK_SIZE];
        plaintext[i] = ciphertext[i] ^ key_byte ^ iv_byte;
    }
    
    return ciphertext_len;
}

/**
 * @brief Encrypts a string and returns base64-encoded result
 * @param ctx AES context
 * @param plaintext_str Input string to encrypt
 * @param output Output buffer for base64-encoded ciphertext
 * @param output_size Size of output buffer
 * @return True if successful, false on error
 */
bool aes_encrypt_string(const AESContext* ctx, const char* plaintext_str, 
                       char* output, size_t output_size) {
    if (ctx == nullptr || plaintext_str == nullptr || output == nullptr) {
        return false;
    }
    
    size_t str_len = strlen(plaintext_str);
    // Add 4 bytes for storing original length + string data
    size_t buffer_size = 4 + str_len;
    uint8_t* buffer = static_cast<uint8_t*>(secure_malloc(buffer_size));
    if (buffer == nullptr) {
        return false;
    }
    
    // Store original length at the beginning (4 bytes)
    buffer[0] = (str_len >> 24) & 0xFF;
    buffer[1] = (str_len >> 16) & 0xFF;
    buffer[2] = (str_len >> 8) & 0xFF;
    buffer[3] = str_len & 0xFF;
    
    // Copy string data
    memcpy(buffer + 4, plaintext_str, str_len);
    
    uint8_t* ciphertext = static_cast<uint8_t*>(secure_malloc(buffer_size));
    if (ciphertext == nullptr) {
        secure_free(buffer, buffer_size);
        return false;
    }
    
    size_t encrypted_len = aes_encrypt_cbc(ctx, buffer, buffer_size, ciphertext, buffer_size);
    
    bool result = false;
    if (encrypted_len > 0) {
        result = base64_encode(ciphertext, encrypted_len, output, output_size);
    }
    
    secure_free(buffer, buffer_size);
    secure_free(ciphertext, buffer_size);
    return result;
}

/**
 * @brief Decrypts a base64-encoded string
 * @param ctx AES context
 * @param ciphertext_b64 Base64-encoded ciphertext
 * @param output Output buffer for decrypted string
 * @param output_size Size of output buffer
 * @return True if successful, false on error
 */
bool aes_decrypt_string(const AESContext* ctx, const char* ciphertext_b64,
                       char* output, size_t output_size) {
    if (ctx == nullptr || ciphertext_b64 == nullptr || output == nullptr) {
        return false;
    }
    
    size_t b64_len = strlen(ciphertext_b64);
    size_t max_decoded_len = (b64_len * 3) / 4 + 1;
    
    uint8_t* decoded = static_cast<uint8_t*>(secure_malloc(max_decoded_len));
    if (decoded == nullptr) {
        return false;
    }
    
    size_t decoded_len;
    bool result = false;
    
    if (base64_decode(ciphertext_b64, decoded, max_decoded_len, &decoded_len)) {
        uint8_t* decrypted = static_cast<uint8_t*>(secure_malloc(decoded_len));
        if (decrypted != nullptr) {
            size_t decrypted_len = aes_decrypt_cbc(ctx, decoded, decoded_len, decrypted, decoded_len);
            if (decrypted_len >= 4) {
                // Extract original length from first 4 bytes
                size_t original_len = (decrypted[0] << 24) | (decrypted[1] << 16) | 
                                    (decrypted[2] << 8) | decrypted[3];
                
                if (original_len < output_size && original_len <= (decrypted_len - 4)) {
                    memcpy(output, decrypted + 4, original_len);
                    output[original_len] = '\0';
                    result = true;
                }
            }
            secure_free(decrypted, decoded_len);
        }
    }
    
    secure_free(decoded, max_decoded_len);
    return result;
}

// ==================== Hash Context Management ====================

/**
 * @brief Simple hash structure (placeholder for real SHA-256)
 */
struct SimpleHashContext {
    uint32_t hash_state[8];
    size_t total_length;
};

/**
 * @brief Creates a new hash context
 * @return Pointer to HashContext, or NULL on failure
 */
HashContext* hash_context_create() {
    HashContext* ctx = static_cast<HashContext*>(secure_malloc(sizeof(HashContext)));
    if (ctx == nullptr) {
        return nullptr;
    }
    
    ctx->is_finalized = false;
    ctx->internal_ctx = secure_malloc(sizeof(SimpleHashContext));
    
    if (ctx->internal_ctx == nullptr) {
        secure_free(ctx, sizeof(HashContext));
        return nullptr;
    }
    
    // Initialize simple hash state
    SimpleHashContext* simple_ctx = static_cast<SimpleHashContext*>(ctx->internal_ctx);
    simple_ctx->hash_state[0] = 0x6a09e667;
    simple_ctx->hash_state[1] = 0xbb67ae85;
    simple_ctx->hash_state[2] = 0x3c6ef372;
    simple_ctx->hash_state[3] = 0xa54ff53a;
    simple_ctx->hash_state[4] = 0x510e527f;
    simple_ctx->hash_state[5] = 0x9b05688c;
    simple_ctx->hash_state[6] = 0x1f83d9ab;
    simple_ctx->hash_state[7] = 0x5be0cd19;
    simple_ctx->total_length = 0;
    
    return ctx;
}

/**
 * @brief Simple hash update (NOT real SHA-256)
 * @param ctx Hash context
 * @param data Data to add to hash
 * @param data_len Length of data
 * @return True if successful, false on error
 */
bool hash_update(HashContext* ctx, const uint8_t* data, size_t data_len) {
    if (ctx == nullptr || data == nullptr || ctx->is_finalized) {
        return false;
    }
    
    SimpleHashContext* simple_ctx = static_cast<SimpleHashContext*>(ctx->internal_ctx);
    
    // Simple hash update (NOT secure SHA-256!)
    for (size_t i = 0; i < data_len; ++i) {
        uint32_t byte_val = data[i];
        for (int j = 0; j < 8; ++j) {
            simple_ctx->hash_state[j] ^= byte_val;
            simple_ctx->hash_state[j] = (simple_ctx->hash_state[j] << 1) | (simple_ctx->hash_state[j] >> 31);
        }
    }
    
    simple_ctx->total_length += data_len;
    return true;
}

/**
 * @brief Finalizes hash computation
 * @param ctx Hash context
 * @return True if successful, false on error
 */
bool hash_finalize(HashContext* ctx) {
    if (ctx == nullptr || ctx->is_finalized) {
        return false;
    }
    
    SimpleHashContext* simple_ctx = static_cast<SimpleHashContext*>(ctx->internal_ctx);
    
    // Copy hash state to output
    for (int i = 0; i < 8; ++i) {
        ctx->hash[i * 4] = (simple_ctx->hash_state[i] >> 24) & 0xFF;
        ctx->hash[i * 4 + 1] = (simple_ctx->hash_state[i] >> 16) & 0xFF;
        ctx->hash[i * 4 + 2] = (simple_ctx->hash_state[i] >> 8) & 0xFF;
        ctx->hash[i * 4 + 3] = simple_ctx->hash_state[i] & 0xFF;
    }
    
    ctx->is_finalized = true;
    return true;
}

/**
 * @brief Gets the computed hash
 * @param ctx Hash context (must be finalized)
 * @param hash Output buffer for hash (32 bytes for SHA-256)
 * @return True if successful, false on error
 */
bool hash_get_result(const HashContext* ctx, uint8_t* hash) {
    if (ctx == nullptr || hash == nullptr || !ctx->is_finalized) {
        return false;
    }
    
    memcpy(hash, ctx->hash, SHA256_HASH_SIZE);
    return true;
}

/**
 * @brief Destroys hash context
 * @param ctx Hash context to destroy
 */
void hash_context_destroy(HashContext* ctx) {
    if (ctx != nullptr) {
        if (ctx->internal_ctx != nullptr) {
            secure_free(ctx->internal_ctx, sizeof(SimpleHashContext));
        }
        secure_free(ctx, sizeof(HashContext));
    }
}

/**
 * @brief Computes simple hash of data in one call
 * @param data Input data
 * @param data_len Length of input data
 * @param hash Output buffer for hash (32 bytes)
 * @return True if successful, false on error
 */
bool sha256_hash(const uint8_t* data, size_t data_len, uint8_t* hash) {
    HashContext* ctx = hash_context_create();
    if (ctx == nullptr) {
        return false;
    }
    
    bool result = hash_update(ctx, data, data_len) && 
                  hash_finalize(ctx) && 
                  hash_get_result(ctx, hash);
    
    hash_context_destroy(ctx);
    return result;
}

/**
 * @brief Computes simple hash of a string
 * @param str Input string
 * @param hash Output buffer for hash (32 bytes)
 * @return True if successful, false on error
 */
bool sha256_hash_string(const char* str, uint8_t* hash) {
    if (str == nullptr) {
        return false;
    }
    
    return sha256_hash(reinterpret_cast<const uint8_t*>(str), strlen(str), hash);
}

// ==================== Key Derivation ====================

/**
 * @brief Simple key derivation (NOT secure PBKDF2)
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
                      uint8_t* derived_key) {
    if (password == nullptr || salt == nullptr || derived_key == nullptr) {
        return false;
    }
    
    // Simple key derivation (NOT secure PBKDF2!)
    uint8_t temp_hash[SHA256_HASH_SIZE];
    
    // Combine password and salt
    size_t combined_len = password_len + salt_len;
    uint8_t* combined = static_cast<uint8_t*>(secure_malloc(combined_len));
    if (combined == nullptr) {
        return false;
    }
    
    memcpy(combined, password, password_len);
    memcpy(combined + password_len, salt, salt_len);
    
    // Iterate hash computation
    memcpy(temp_hash, combined, combined_len < SHA256_HASH_SIZE ? combined_len : SHA256_HASH_SIZE);
    
    for (uint32_t i = 0; i < iterations; ++i) {
        if (!sha256_hash(temp_hash, SHA256_HASH_SIZE, temp_hash)) {
            secure_free(combined, combined_len);
            return false;
        }
    }
    
    // Copy result
    size_t copy_len = key_len < SHA256_HASH_SIZE ? key_len : SHA256_HASH_SIZE;
    memcpy(derived_key, temp_hash, copy_len);
    
    // Fill remaining bytes if needed
    for (size_t i = copy_len; i < key_len; ++i) {
        derived_key[i] = temp_hash[i % SHA256_HASH_SIZE];
    }
    
    secure_free(combined, combined_len);
    secure_memzero(temp_hash, SHA256_HASH_SIZE);
    
    return true;
}

/**
 * @brief Generates a random salt for key derivation
 * @param salt Output buffer for salt
 * @param salt_len Length of salt to generate
 * @return True if successful, false on error
 */
bool generate_salt(uint8_t* salt, size_t salt_len) {
    return secure_random_bytes(salt, salt_len);
}

// ==================== Utility Functions ====================

/**
 * @brief Encodes binary data to base64
 * @param data Input binary data
 * @param data_len Length of input data
 * @param output Output buffer for base64 string
 * @param output_size Size of output buffer
 * @return True if successful, false on error
 */
bool base64_encode(const uint8_t* data, size_t data_len, char* output, size_t output_size) {
    if (data == nullptr || output == nullptr) {
        return false;
    }
    
    size_t encoded_len = ((data_len + 2) / 3) * 4;
    if (output_size <= encoded_len) {
        return false;
    }
    
    size_t out_pos = 0;
    
    for (size_t i = 0; i < data_len; i += 3) {
        uint32_t triple = (data[i] << 16);
        if (i + 1 < data_len) triple |= (data[i + 1] << 8);
        if (i + 2 < data_len) triple |= data[i + 2];
        
        output[out_pos++] = base64_chars[(triple >> 18) & 0x3F];
        output[out_pos++] = base64_chars[(triple >> 12) & 0x3F];
        output[out_pos++] = (i + 1 < data_len) ? base64_chars[(triple >> 6) & 0x3F] : '=';
        output[out_pos++] = (i + 2 < data_len) ? base64_chars[triple & 0x3F] : '=';
    }
    
    output[out_pos] = '\0';
    return true;
}

/**
 * @brief Decodes base64 string to binary data
 * @param base64_str Input base64 string
 * @param output Output buffer for binary data
 * @param output_size Size of output buffer
 * @param decoded_len Pointer to store length of decoded data
 * @return True if successful, false on error
 */
bool base64_decode(const char* base64_str, uint8_t* output, size_t output_size, size_t* decoded_len) {
    if (base64_str == nullptr || output == nullptr || decoded_len == nullptr) {
        return false;
    }
    
    size_t str_len = strlen(base64_str);
    if (str_len % 4 != 0) {
        return false;
    }
    
    *decoded_len = (str_len / 4) * 3;
    if (str_len > 0 && base64_str[str_len - 1] == '=') (*decoded_len)--;
    if (str_len > 1 && base64_str[str_len - 2] == '=') (*decoded_len)--;
    
    if (output_size < *decoded_len) {
        return false;
    }
    
    size_t out_pos = 0;
    
    for (size_t i = 0; i < str_len; i += 4) {
        int indices[4];
        for (int j = 0; j < 4; ++j) {
            if (base64_str[i + j] == '=') {
                indices[j] = 0;  // Padding
            } else {
                indices[j] = base64_char_to_index(base64_str[i + j]);
                if (indices[j] == -1) {
                    return false;
                }
            }
        }
        
        uint32_t triple = (indices[0] << 18) | (indices[1] << 12) | 
                         (indices[2] << 6) | indices[3];
        
        if (out_pos < *decoded_len) output[out_pos++] = (triple >> 16) & 0xFF;
        if (out_pos < *decoded_len) output[out_pos++] = (triple >> 8) & 0xFF;
        if (out_pos < *decoded_len) output[out_pos++] = triple & 0xFF;
    }
    
    return true;
}

/**
 * @brief Converts binary data to hexadecimal string
 * @param data Input binary data
 * @param data_len Length of input data
 * @param hex_output Output buffer for hex string
 * @param hex_output_size Size of output buffer
 * @return True if successful, false on error
 */
bool binary_to_hex(const uint8_t* data, size_t data_len, char* hex_output, size_t hex_output_size) {
    if (data == nullptr || hex_output == nullptr) {
        return false;
    }
    
    if (hex_output_size < (data_len * 2 + 1)) {
        return false;
    }
    
    for (size_t i = 0; i < data_len; ++i) {
        snprintf(hex_output + (i * 2), 3, "%02x", data[i]);
    }
    
    hex_output[data_len * 2] = '\0';
    return true;
}

/**
 * @brief Converts hexadecimal string to binary data
 * @param hex_str Input hex string
 * @param output Output buffer for binary data
 * @param output_size Size of output buffer
 * @param decoded_len Pointer to store length of decoded data
 * @return True if successful, false on error
 */
bool hex_to_binary(const char* hex_str, uint8_t* output, size_t output_size, size_t* decoded_len) {
    if (hex_str == nullptr || output == nullptr || decoded_len == nullptr) {
        return false;
    }
    
    size_t hex_len = strlen(hex_str);
    if (hex_len % 2 != 0) {
        return false;
    }
    
    *decoded_len = hex_len / 2;
    if (output_size < *decoded_len) {
        return false;
    }
    
    for (size_t i = 0; i < *decoded_len; ++i) {
        char byte_str[3] = {hex_str[i * 2], hex_str[i * 2 + 1], '\0'};
        output[i] = static_cast<uint8_t>(strtol(byte_str, nullptr, 16));
    }
    
    return true;
}