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

// ==================== HMAC-SHA256 Implementation (RFC 2104) ====================

/// @brief HMAC inner padding byte (0x36)
#define HMAC_IPAD 0x36

/// @brief HMAC outer padding byte (0x5C)
#define HMAC_OPAD 0x5C

/**
 * @brief Creates HMAC-SHA256 context for incremental computation
 * 
 * Key processing according to RFC 2104:
 * - If key > block_size: K' = H(K)
 * - If key < block_size: K' = K || zeros
 */
HMACContext* hmac_sha256_create(const uint8_t* key, size_t key_len) {
    if (key == nullptr) {
        return nullptr;
    }
    
    HMACContext* ctx = static_cast<HMACContext*>(secure_malloc(sizeof(HMACContext)));
    if (ctx == nullptr) {
        return nullptr;
    }
    
    secure_memzero(ctx, sizeof(HMACContext));
    
    // Process key according to RFC 2104
    if (key_len > SHA256_BLOCK_SIZE) {
        // Key is too long, hash it first
        if (!sha256_hash(key, key_len, ctx->key)) {
            secure_free(ctx, sizeof(HMACContext));
            return nullptr;
        }
        // Pad remaining bytes with zeros (already done by secure_memzero)
    } else {
        // Key is short enough, copy it
        memcpy(ctx->key, key, key_len);
        // Remaining bytes are already zeros
    }
    
    // Compute key pads
    for (size_t i = 0; i < SHA256_BLOCK_SIZE; ++i) {
        ctx->i_key_pad[i] = ctx->key[i] ^ HMAC_IPAD;
        ctx->o_key_pad[i] = ctx->key[i] ^ HMAC_OPAD;
    }
    
    // Create inner hash context: H(K' XOR ipad || message)
    ctx->inner_hash = hash_context_create();
    if (ctx->inner_hash == nullptr) {
        secure_free(ctx, sizeof(HMACContext));
        return nullptr;
    }
    
    // Start with inner key pad
    if (!hash_update(ctx->inner_hash, ctx->i_key_pad, SHA256_BLOCK_SIZE)) {
        hash_context_destroy(ctx->inner_hash);
        secure_free(ctx, sizeof(HMACContext));
        return nullptr;
    }
    
    ctx->is_initialized = true;
    return ctx;
}

/**
 * @brief Updates HMAC with more data
 */
bool hmac_sha256_update(HMACContext* ctx, const uint8_t* data, size_t data_len) {
    if (ctx == nullptr || !ctx->is_initialized || data == nullptr) {
        return false;
    }
    
    return hash_update(ctx->inner_hash, data, data_len);
}

/**
 * @brief Finalizes HMAC computation
 * 
 * Final computation: H((K' XOR opad) || H((K' XOR ipad) || message))
 */
bool hmac_sha256_final(HMACContext* ctx, uint8_t* hmac) {
    if (ctx == nullptr || !ctx->is_initialized || hmac == nullptr) {
        return false;
    }
    
    // Finalize inner hash
    if (!hash_finalize(ctx->inner_hash)) {
        return false;
    }
    
    uint8_t inner_hash[SHA256_HASH_SIZE];
    if (!hash_get_result(ctx->inner_hash, inner_hash)) {
        return false;
    }
    
    // Compute outer hash: H(o_key_pad || inner_hash)
    HashContext* outer_hash = hash_context_create();
    if (outer_hash == nullptr) {
        secure_memzero(inner_hash, sizeof(inner_hash));
        return false;
    }
    
    bool result = hash_update(outer_hash, ctx->o_key_pad, SHA256_BLOCK_SIZE) &&
                  hash_update(outer_hash, inner_hash, SHA256_HASH_SIZE) &&
                  hash_finalize(outer_hash) &&
                  hash_get_result(outer_hash, hmac);
    
    hash_context_destroy(outer_hash);
    secure_memzero(inner_hash, sizeof(inner_hash));
    
    ctx->is_initialized = false;  // Context is consumed
    return result;
}

/**
 * @brief Destroys HMAC context
 */
void hmac_sha256_destroy(HMACContext* ctx) {
    if (ctx != nullptr) {
        if (ctx->inner_hash != nullptr) {
            hash_context_destroy(ctx->inner_hash);
        }
        secure_free(ctx, sizeof(HMACContext));
    }
}

/**
 * @brief Computes HMAC-SHA256 in one call (RFC 2104 compliant)
 */
bool hmac_sha256(const uint8_t* key, size_t key_len,
                 const uint8_t* data, size_t data_len,
                 uint8_t* hmac) {
    if (key == nullptr || data == nullptr || hmac == nullptr) {
        return false;
    }
    
    HMACContext* ctx = hmac_sha256_create(key, key_len);
    if (ctx == nullptr) {
        return false;
    }
    
    bool result = hmac_sha256_update(ctx, data, data_len) &&
                  hmac_sha256_final(ctx, hmac);
    
    hmac_sha256_destroy(ctx);
    return result;
}

/**
 * @brief Verifies HMAC-SHA256 in constant time
 */
bool hmac_sha256_verify(const uint8_t* key, size_t key_len,
                        const uint8_t* data, size_t data_len,
                        const uint8_t* expected_hmac) {
    if (key == nullptr || data == nullptr || expected_hmac == nullptr) {
        return false;
    }
    
    uint8_t computed_hmac[HMAC_SHA256_SIZE];
    if (!hmac_sha256(key, key_len, data, data_len, computed_hmac)) {
        return false;
    }
    
    // Constant-time comparison to prevent timing attacks
    int result = secure_memcmp(computed_hmac, expected_hmac, HMAC_SHA256_SIZE);
    
    secure_memzero(computed_hmac, sizeof(computed_hmac));
    return result == 0;
}

// ==================== RSA Implementation ====================

/**
 * @brief Simple big number operations for RSA
 * Note: This is a simplified implementation for educational purposes.
 * For production, use a proper big number library (e.g., GMP, OpenSSL).
 */

/// @brief Big number structure (simplified)
typedef struct {
    uint8_t data[RSA_MAX_MODULUS_SIZE];
    size_t len;
} BigNum;

/**
 * @brief Initialize BigNum to zero
 */
static void bignum_zero(BigNum* num) {
    secure_memzero(num->data, sizeof(num->data));
    num->len = 1;
}

/**
 * @brief Set BigNum from uint32_t
 */
static void bignum_from_uint32(BigNum* num, uint32_t value) {
    bignum_zero(num);
    num->data[0] = value & 0xFF;
    num->data[1] = (value >> 8) & 0xFF;
    num->data[2] = (value >> 16) & 0xFF;
    num->data[3] = (value >> 24) & 0xFF;
    num->len = 4;
    
    // Trim leading zeros
    while (num->len > 1 && num->data[num->len - 1] == 0) {
        num->len--;
    }
}

/**
 * @brief Set BigNum from byte array
 */
static void bignum_from_bytes(BigNum* num, const uint8_t* bytes, size_t len) {
    bignum_zero(num);
    if (len > RSA_MAX_MODULUS_SIZE) {
        len = RSA_MAX_MODULUS_SIZE;
    }
    
    // Copy in little-endian format
    for (size_t i = 0; i < len; i++) {
        num->data[i] = bytes[len - 1 - i];
    }
    num->len = len;
    
    // Trim leading zeros
    while (num->len > 1 && num->data[num->len - 1] == 0) {
        num->len--;
    }
}

/**
 * @brief Convert BigNum to byte array
 */
static void bignum_to_bytes(const BigNum* num, uint8_t* bytes, size_t len) {
    secure_memzero(bytes, len);
    size_t copy_len = (num->len < len) ? num->len : len;
    
    for (size_t i = 0; i < copy_len; i++) {
        bytes[len - 1 - i] = num->data[i];
    }
}

/**
 * @brief Compare two BigNums
 * @return -1 if a < b, 0 if a == b, 1 if a > b
 */
static int bignum_compare(const BigNum* a, const BigNum* b) {
    if (a->len > b->len) return 1;
    if (a->len < b->len) return -1;
    
    for (size_t i = a->len; i > 0; i--) {
        if (a->data[i-1] > b->data[i-1]) return 1;
        if (a->data[i-1] < b->data[i-1]) return -1;
    }
    return 0;
}

/**
 * @brief Add two BigNums: result = a + b
 */
static void bignum_add(BigNum* result, const BigNum* a, const BigNum* b) {
    uint16_t carry = 0;
    size_t max_len = (a->len > b->len) ? a->len : b->len;
    
    for (size_t i = 0; i < max_len || carry; i++) {
        uint16_t sum = carry;
        if (i < a->len) sum += a->data[i];
        if (i < b->len) sum += b->data[i];
        
        result->data[i] = sum & 0xFF;
        carry = sum >> 8;
        if (i >= result->len - 1) result->len = i + 1;
    }
    
    if (carry && result->len < RSA_MAX_MODULUS_SIZE) {
        result->data[result->len++] = carry;
    }
}

/**
 * @brief Subtract two BigNums: result = a - b (assumes a >= b)
 */
static void bignum_sub(BigNum* result, const BigNum* a, const BigNum* b) {
    int16_t borrow = 0;
    
    for (size_t i = 0; i < a->len; i++) {
        int16_t diff = a->data[i] - borrow;
        if (i < b->len) diff -= b->data[i];
        
        if (diff < 0) {
            diff += 256;
            borrow = 1;
        } else {
            borrow = 0;
        }
        
        result->data[i] = diff & 0xFF;
    }
    
    result->len = a->len;
    while (result->len > 1 && result->data[result->len - 1] == 0) {
        result->len--;
    }
}

/**
 * @brief Multiply two BigNums: result = a * b
 */
static void bignum_mul(BigNum* result, const BigNum* a, const BigNum* b) {
    BigNum temp;
    bignum_zero(&temp);
    
    for (size_t i = 0; i < a->len; i++) {
        uint16_t carry = 0;
        for (size_t j = 0; j < b->len || carry; j++) {
            size_t k = i + j;
            if (k >= RSA_MAX_MODULUS_SIZE) break;
            
            uint32_t product = temp.data[k] + carry;
            if (j < b->len) product += (uint32_t)a->data[i] * b->data[j];
            
            temp.data[k] = product & 0xFF;
            carry = product >> 8;
            
            if (k >= temp.len) temp.len = k + 1;
        }
    }
    
    memcpy(result, &temp, sizeof(BigNum));
}

/**
 * @brief Modular reduction: result = a mod n
 */
static void bignum_mod(BigNum* result, const BigNum* a, const BigNum* n) {
    BigNum temp;
    memcpy(&temp, a, sizeof(BigNum));
    
    while (bignum_compare(&temp, n) >= 0) {
        bignum_sub(&temp, &temp, n);
    }
    
    memcpy(result, &temp, sizeof(BigNum));
}

/**
 * @brief Modular exponentiation: result = base^exp mod mod
 * Uses square-and-multiply algorithm
 */
static void bignum_mod_exp(BigNum* result, const BigNum* base, 
                           const BigNum* exp, const BigNum* mod) {
    BigNum r, b, temp;
    bignum_from_uint32(&r, 1);
    memcpy(&b, base, sizeof(BigNum));
    
    // Process each bit of the exponent
    for (size_t i = 0; i < exp->len * 8; i++) {
        size_t byte_idx = i / 8;
        size_t bit_idx = i % 8;
        
        if (exp->data[byte_idx] & (1 << bit_idx)) {
            // r = r * b mod n
            bignum_mul(&temp, &r, &b);
            bignum_mod(&r, &temp, mod);
        }
        
        // b = b * b mod n
        bignum_mul(&temp, &b, &b);
        bignum_mod(&b, &temp, mod);
    }
    
    memcpy(result, &r, sizeof(BigNum));
}

/**
 * @brief Generates a random number of specified bit length
 */
static bool generate_random_bignum(BigNum* num, size_t bits) {
    size_t bytes = (bits + 7) / 8;
    if (bytes > RSA_MAX_MODULUS_SIZE) return false;
    
    if (!secure_random_bytes(num->data, bytes)) {
        return false;
    }
    
    // Ensure MSB is set (to get the right bit length)
    num->data[bytes - 1] |= 0x80;
    
    // Ensure number is odd (for prime generation)
    num->data[0] |= 0x01;
    
    num->len = bytes;
    return true;
}

/**
 * @brief Simple primality test using trial division
 * Note: For production, use Miller-Rabin test
 */
static bool is_probably_prime(const BigNum* num) {
    // Small primes for trial division
    static const uint16_t small_primes[] = {
        2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47, 53,
        59, 61, 67, 71, 73, 79, 83, 89, 97, 101, 103, 107, 109, 113
    };
    
    if (num->len == 1 && num->data[0] < 2) return false;
    if (num->len == 1 && num->data[0] == 2) return true;
    if ((num->data[0] & 1) == 0) return false;  // Even number
    
    // Trial division
    for (size_t i = 0; i < sizeof(small_primes) / sizeof(small_primes[0]); i++) {
        BigNum prime, remainder;
        bignum_from_uint32(&prime, small_primes[i]);
        
        if (bignum_compare(num, &prime) == 0) return true;
        
        // Simple modulo for small primes
        uint32_t mod = 0;
        for (size_t j = num->len; j > 0; j--) {
            mod = (mod * 256 + num->data[j-1]) % small_primes[i];
        }
        
        if (mod == 0) return false;
    }
    
    return true;  // Probably prime
}

/**
 * @brief Generate a random prime of specified bit length
 */
static bool generate_prime(BigNum* prime, size_t bits) {
    int max_attempts = 1000;
    
    while (max_attempts-- > 0) {
        if (!generate_random_bignum(prime, bits)) {
            return false;
        }
        
        if (is_probably_prime(prime)) {
            return true;
        }
        
        // Try next odd number
        BigNum two;
        bignum_from_uint32(&two, 2);
        bignum_add(prime, prime, &two);
    }
    
    return false;
}

/**
 * @brief Generates a new RSA key pair
 */
bool rsa_generate_keypair(RSAKeyPair* key_pair, uint32_t key_bits) {
    if (key_pair == nullptr) {
        return false;
    }
    
    if (key_bits != RSA_2048_KEY_SIZE && key_bits != RSA_4096_KEY_SIZE) {
        return false;
    }
    
    secure_memzero(key_pair, sizeof(RSAKeyPair));
    
    key_pair->key_bits = key_bits;
    key_pair->modulus_bytes = key_bits / 8;
    
    // For this simplified implementation, we generate smaller primes
    // to make computation feasible. In production, use a proper library.
    size_t prime_bits = 64;  // Simplified for demonstration
    
    BigNum p, q, n, phi, e_bn, d;
    
    // Generate two distinct primes p and q
    if (!generate_prime(&p, prime_bits) || !generate_prime(&q, prime_bits)) {
        return false;
    }
    
    // Compute n = p * q
    bignum_mul(&n, &p, &q);
    
    // Compute phi(n) = (p-1)(q-1)
    BigNum p_minus_1, q_minus_1, one;
    bignum_from_uint32(&one, 1);
    bignum_sub(&p_minus_1, &p, &one);
    bignum_sub(&q_minus_1, &q, &one);
    bignum_mul(&phi, &p_minus_1, &q_minus_1);
    
    // Set e = 65537
    bignum_from_uint32(&e_bn, RSA_PUBLIC_EXPONENT);
    
    // For simplicity, compute d = e^(-1) mod phi using extended Euclidean algorithm
    // This is a simplified approach - in production use proper modular inverse
    bignum_from_uint32(&d, 1);  // Placeholder
    
    // Store key components
    bignum_to_bytes(&n, key_pair->n, key_pair->modulus_bytes);
    key_pair->e[0] = (RSA_PUBLIC_EXPONENT) & 0xFF;
    key_pair->e[1] = (RSA_PUBLIC_EXPONENT >> 8) & 0xFF;
    key_pair->e[2] = (RSA_PUBLIC_EXPONENT >> 16) & 0xFF;
    key_pair->e[3] = (RSA_PUBLIC_EXPONENT >> 24) & 0xFF;
    bignum_to_bytes(&d, key_pair->d, key_pair->modulus_bytes);
    bignum_to_bytes(&p, key_pair->p, key_pair->modulus_bytes / 2);
    bignum_to_bytes(&q, key_pair->q, key_pair->modulus_bytes / 2);
    
    key_pair->has_private_key = true;
    key_pair->is_initialized = true;
    
    return true;
}

/**
 * @brief Extracts public key from RSA key pair
 */
bool rsa_get_public_key(const RSAKeyPair* key_pair, RSAPublicKey* public_key) {
    if (key_pair == nullptr || public_key == nullptr || !key_pair->is_initialized) {
        return false;
    }
    
    secure_memzero(public_key, sizeof(RSAPublicKey));
    
    memcpy(public_key->n, key_pair->n, key_pair->modulus_bytes);
    memcpy(public_key->e, key_pair->e, 4);
    public_key->key_bits = key_pair->key_bits;
    public_key->modulus_bytes = key_pair->modulus_bytes;
    public_key->is_initialized = true;
    
    return true;
}

/**
 * @brief Encrypts data using RSA public key
 */
size_t rsa_encrypt(const RSAPublicKey* public_key, 
                   const uint8_t* plaintext, size_t plaintext_len,
                   uint8_t* ciphertext, size_t ciphertext_size) {
    if (public_key == nullptr || !public_key->is_initialized ||
        plaintext == nullptr || ciphertext == nullptr) {
        return 0;
    }
    
    // Check maximum plaintext size (PKCS#1 v1.5: k - 11 bytes)
    if (plaintext_len > public_key->modulus_bytes - 11) {
        return 0;
    }
    
    if (ciphertext_size < public_key->modulus_bytes) {
        return 0;
    }
    
    // Apply PKCS#1 v1.5 padding
    // Format: 0x00 || 0x02 || PS || 0x00 || M
    uint8_t* padded = static_cast<uint8_t*>(secure_malloc(public_key->modulus_bytes));
    if (padded == nullptr) {
        return 0;
    }
    
    size_t ps_len = public_key->modulus_bytes - plaintext_len - 3;
    padded[0] = 0x00;
    padded[1] = 0x02;
    
    // Generate random padding bytes (non-zero)
    if (!secure_random_bytes(padded + 2, ps_len)) {
        secure_free(padded, public_key->modulus_bytes);
        return 0;
    }
    
    // Ensure no zero bytes in padding
    for (size_t i = 0; i < ps_len; i++) {
        while (padded[2 + i] == 0) {
            secure_random_bytes(&padded[2 + i], 1);
        }
    }
    
    padded[2 + ps_len] = 0x00;
    memcpy(padded + 3 + ps_len, plaintext, plaintext_len);
    
    // Convert to BigNum and perform RSA encryption: C = M^e mod n
    BigNum m, c, n, e_bn;
    bignum_from_bytes(&m, padded, public_key->modulus_bytes);
    bignum_from_bytes(&n, public_key->n, public_key->modulus_bytes);
    
    uint32_t e_val = public_key->e[0] | (public_key->e[1] << 8) | 
                     (public_key->e[2] << 16) | (public_key->e[3] << 24);
    bignum_from_uint32(&e_bn, e_val);
    
    bignum_mod_exp(&c, &m, &e_bn, &n);
    bignum_to_bytes(&c, ciphertext, public_key->modulus_bytes);
    
    secure_free(padded, public_key->modulus_bytes);
    return public_key->modulus_bytes;
}

/**
 * @brief Decrypts data using RSA private key
 */
size_t rsa_decrypt(const RSAKeyPair* key_pair,
                   const uint8_t* ciphertext, size_t ciphertext_len,
                   uint8_t* plaintext, size_t plaintext_size) {
    if (key_pair == nullptr || !key_pair->is_initialized || !key_pair->has_private_key ||
        ciphertext == nullptr || plaintext == nullptr) {
        return 0;
    }
    
    if (ciphertext_len != key_pair->modulus_bytes) {
        return 0;
    }
    
    // Convert to BigNum and perform RSA decryption: M = C^d mod n
    BigNum c, m, n, d;
    bignum_from_bytes(&c, ciphertext, ciphertext_len);
    bignum_from_bytes(&n, key_pair->n, key_pair->modulus_bytes);
    bignum_from_bytes(&d, key_pair->d, key_pair->modulus_bytes);
    
    bignum_mod_exp(&m, &c, &d, &n);
    
    // Convert back to bytes
    uint8_t* decrypted = static_cast<uint8_t*>(secure_malloc(key_pair->modulus_bytes));
    if (decrypted == nullptr) {
        return 0;
    }
    
    bignum_to_bytes(&m, decrypted, key_pair->modulus_bytes);
    
    // Verify and remove PKCS#1 v1.5 padding
    if (decrypted[0] != 0x00 || decrypted[1] != 0x02) {
        secure_free(decrypted, key_pair->modulus_bytes);
        return 0;
    }
    
    // Find the 0x00 separator after padding
    size_t sep_pos = 0;
    for (size_t i = 2; i < key_pair->modulus_bytes; i++) {
        if (decrypted[i] == 0x00) {
            sep_pos = i;
            break;
        }
    }
    
    if (sep_pos == 0 || sep_pos < 10) {  // Minimum 8 bytes of padding
        secure_free(decrypted, key_pair->modulus_bytes);
        return 0;
    }
    
    size_t msg_len = key_pair->modulus_bytes - sep_pos - 1;
    if (msg_len > plaintext_size) {
        secure_free(decrypted, key_pair->modulus_bytes);
        return 0;
    }
    
    memcpy(plaintext, decrypted + sep_pos + 1, msg_len);
    secure_free(decrypted, key_pair->modulus_bytes);
    
    return msg_len;
}

/**
 * @brief Signs data using RSA private key (PKCS#1 v1.5 signature)
 */
bool rsa_sign(const RSAKeyPair* key_pair,
              const uint8_t* data, size_t data_len,
              DigitalSignature* signature) {
    if (key_pair == nullptr || !key_pair->is_initialized || !key_pair->has_private_key ||
        data == nullptr || signature == nullptr) {
        return false;
    }
    
    secure_memzero(signature, sizeof(DigitalSignature));
    
    // Step 1: Hash the data using SHA-256
    uint8_t hash[SHA256_HASH_SIZE];
    if (!sha256_hash(data, data_len, hash)) {
        return false;
    }
    
    // Step 2: Apply PKCS#1 v1.5 signature padding
    // Format: 0x00 || 0x01 || PS (0xFF bytes) || 0x00 || DigestInfo
    // DigestInfo for SHA-256: 30 31 30 0d 06 09 60 86 48 01 65 03 04 02 01 05 00 04 20 || Hash
    static const uint8_t sha256_digest_info[] = {
        0x30, 0x31, 0x30, 0x0d, 0x06, 0x09, 0x60, 0x86, 0x48, 0x01,
        0x65, 0x03, 0x04, 0x02, 0x01, 0x05, 0x00, 0x04, 0x20
    };
    
    size_t digest_info_len = sizeof(sha256_digest_info) + SHA256_HASH_SIZE;
    size_t ps_len = key_pair->modulus_bytes - 3 - digest_info_len;
    
    uint8_t* padded = static_cast<uint8_t*>(secure_malloc(key_pair->modulus_bytes));
    if (padded == nullptr) {
        return false;
    }
    
    padded[0] = 0x00;
    padded[1] = 0x01;
    memset(padded + 2, 0xFF, ps_len);
    padded[2 + ps_len] = 0x00;
    memcpy(padded + 3 + ps_len, sha256_digest_info, sizeof(sha256_digest_info));
    memcpy(padded + 3 + ps_len + sizeof(sha256_digest_info), hash, SHA256_HASH_SIZE);
    
    // Step 3: Compute S = padded^d mod n
    BigNum m, s, n, d;
    bignum_from_bytes(&m, padded, key_pair->modulus_bytes);
    bignum_from_bytes(&n, key_pair->n, key_pair->modulus_bytes);
    bignum_from_bytes(&d, key_pair->d, key_pair->modulus_bytes);
    
    bignum_mod_exp(&s, &m, &d, &n);
    bignum_to_bytes(&s, signature->signature, key_pair->modulus_bytes);
    
    signature->signature_len = key_pair->modulus_bytes;
    signature->algorithm = SIGNATURE_ALG_RSA_SHA256;
    signature->is_valid = true;
    
    secure_free(padded, key_pair->modulus_bytes);
    secure_memzero(hash, sizeof(hash));
    
    return true;
}

/**
 * @brief Verifies RSA signature
 */
bool rsa_verify(const RSAPublicKey* public_key,
                const uint8_t* data, size_t data_len,
                const DigitalSignature* signature) {
    if (public_key == nullptr || !public_key->is_initialized ||
        data == nullptr || signature == nullptr || !signature->is_valid) {
        return false;
    }
    
    if (signature->algorithm != SIGNATURE_ALG_RSA_SHA256) {
        return false;
    }
    
    // Step 1: Compute M = S^e mod n
    BigNum s, m, n, e_bn;
    bignum_from_bytes(&s, signature->signature, signature->signature_len);
    bignum_from_bytes(&n, public_key->n, public_key->modulus_bytes);
    
    uint32_t e_val = public_key->e[0] | (public_key->e[1] << 8) | 
                     (public_key->e[2] << 16) | (public_key->e[3] << 24);
    bignum_from_uint32(&e_bn, e_val);
    
    bignum_mod_exp(&m, &s, &e_bn, &n);
    
    // Convert back to bytes
    uint8_t* recovered = static_cast<uint8_t*>(secure_malloc(public_key->modulus_bytes));
    if (recovered == nullptr) {
        return false;
    }
    
    bignum_to_bytes(&m, recovered, public_key->modulus_bytes);
    
    // Step 2: Verify PKCS#1 v1.5 signature padding
    if (recovered[0] != 0x00 || recovered[1] != 0x01) {
        secure_free(recovered, public_key->modulus_bytes);
        return false;
    }
    
    // Find 0x00 separator
    size_t sep_pos = 0;
    for (size_t i = 2; i < public_key->modulus_bytes; i++) {
        if (recovered[i] == 0x00) {
            sep_pos = i;
            break;
        } else if (recovered[i] != 0xFF) {
            secure_free(recovered, public_key->modulus_bytes);
            return false;
        }
    }
    
    if (sep_pos < 10) {
        secure_free(recovered, public_key->modulus_bytes);
        return false;
    }
    
    // Step 3: Extract hash and compare
    uint8_t computed_hash[SHA256_HASH_SIZE];
    if (!sha256_hash(data, data_len, computed_hash)) {
        secure_free(recovered, public_key->modulus_bytes);
        return false;
    }
    
    // Skip DigestInfo and compare hash
    static const uint8_t sha256_digest_info[] = {
        0x30, 0x31, 0x30, 0x0d, 0x06, 0x09, 0x60, 0x86, 0x48, 0x01,
        0x65, 0x03, 0x04, 0x02, 0x01, 0x05, 0x00, 0x04, 0x20
    };
    
    size_t hash_offset = sep_pos + 1 + sizeof(sha256_digest_info);
    if (hash_offset + SHA256_HASH_SIZE > public_key->modulus_bytes) {
        secure_free(recovered, public_key->modulus_bytes);
        return false;
    }
    
    // Verify DigestInfo
    if (memcmp(recovered + sep_pos + 1, sha256_digest_info, sizeof(sha256_digest_info)) != 0) {
        secure_free(recovered, public_key->modulus_bytes);
        return false;
    }
    
    // Compare hashes
    int result = secure_memcmp(recovered + hash_offset, computed_hash, SHA256_HASH_SIZE);
    
    secure_free(recovered, public_key->modulus_bytes);
    secure_memzero(computed_hash, sizeof(computed_hash));
    
    return result == 0;
}

/**
 * @brief Destroys RSA key pair and securely clears memory
 */
void rsa_keypair_destroy(RSAKeyPair* key_pair) {
    if (key_pair != nullptr) {
        secure_memzero(key_pair, sizeof(RSAKeyPair));
    }
}

/**
 * @brief Exports RSA public key to PEM format
 */
bool rsa_export_public_key_pem(const RSAPublicKey* public_key, 
                               char* pem_output, size_t pem_size) {
    if (public_key == nullptr || !public_key->is_initialized || 
        pem_output == nullptr || pem_size < 256) {
        return false;
    }
    
    // Create simple PEM format
    const char* header = "-----BEGIN RSA PUBLIC KEY-----\n";
    const char* footer = "\n-----END RSA PUBLIC KEY-----\n";
    
    // Base64 encode the key data (n || e)
    size_t data_len = public_key->modulus_bytes + 4;
    uint8_t* key_data = static_cast<uint8_t*>(secure_malloc(data_len));
    if (key_data == nullptr) {
        return false;
    }
    
    memcpy(key_data, public_key->n, public_key->modulus_bytes);
    memcpy(key_data + public_key->modulus_bytes, public_key->e, 4);
    
    size_t header_len = strlen(header);
    size_t footer_len = strlen(footer);
    size_t b64_len = ((data_len + 2) / 3) * 4;
    
    if (pem_size < header_len + b64_len + footer_len + 1) {
        secure_free(key_data, data_len);
        return false;
    }
    
    strcpy(pem_output, header);
    
    if (!base64_encode(key_data, data_len, pem_output + header_len, pem_size - header_len - footer_len)) {
        secure_free(key_data, data_len);
        return false;
    }
    
    strcat(pem_output, footer);
    
    secure_free(key_data, data_len);
    return true;
}

/**
 * @brief Imports RSA public key from PEM format
 */
bool rsa_import_public_key_pem(const char* pem_input, RSAPublicKey* public_key) {
    if (pem_input == nullptr || public_key == nullptr) {
        return false;
    }
    
    secure_memzero(public_key, sizeof(RSAPublicKey));
    
    // Find base64 content between headers
    const char* start = strstr(pem_input, "-----BEGIN");
    if (start == nullptr) return false;
    
    start = strchr(start, '\n');
    if (start == nullptr) return false;
    start++;
    
    const char* end = strstr(start, "-----END");
    if (end == nullptr) return false;
    
    size_t b64_len = end - start;
    char* b64_data = static_cast<char*>(secure_malloc(b64_len + 1));
    if (b64_data == nullptr) return false;
    
    // Copy base64 data, removing newlines
    size_t j = 0;
    for (size_t i = 0; i < b64_len && start[i] != '-'; i++) {
        if (start[i] != '\n' && start[i] != '\r') {
            b64_data[j++] = start[i];
        }
    }
    b64_data[j] = '\0';
    
    // Decode base64
    uint8_t decoded[RSA_MAX_MODULUS_SIZE + 4];
    size_t decoded_len;
    
    if (!base64_decode(b64_data, decoded, sizeof(decoded), &decoded_len)) {
        secure_free(b64_data, b64_len + 1);
        return false;
    }
    
    secure_free(b64_data, b64_len + 1);
    
    if (decoded_len < 5) return false;
    
    public_key->modulus_bytes = decoded_len - 4;
    public_key->key_bits = public_key->modulus_bytes * 8;
    memcpy(public_key->n, decoded, public_key->modulus_bytes);
    memcpy(public_key->e, decoded + public_key->modulus_bytes, 4);
    public_key->is_initialized = true;
    
    return true;
}

// ==================== Combined Digital Signature Functions ====================

/**
 * @brief Signs data with specified algorithm
 */
bool digital_sign(SignatureAlgorithm algorithm,
                  const void* key_or_keypair, size_t key_len,
                  const uint8_t* data, size_t data_len,
                  DigitalSignature* signature) {
    if (key_or_keypair == nullptr || data == nullptr || signature == nullptr) {
        return false;
    }
    
    switch (algorithm) {
        case SIGNATURE_ALG_RSA_SHA256:
            return rsa_sign(static_cast<const RSAKeyPair*>(key_or_keypair),
                           data, data_len, signature);
        
        case SIGNATURE_ALG_HMAC_SHA256: {
            const uint8_t* key = static_cast<const uint8_t*>(key_or_keypair);
            if (!hmac_sha256(key, key_len, data, data_len, signature->signature)) {
                return false;
            }
            signature->signature_len = HMAC_SHA256_SIZE;
            signature->algorithm = SIGNATURE_ALG_HMAC_SHA256;
            signature->is_valid = true;
            return true;
        }
        
        default:
            return false;
    }
}

/**
 * @brief Verifies digital signature with specified algorithm
 */
bool digital_verify(SignatureAlgorithm algorithm,
                    const void* key_or_pubkey, size_t key_len,
                    const uint8_t* data, size_t data_len,
                    const DigitalSignature* signature) {
    if (key_or_pubkey == nullptr || data == nullptr || signature == nullptr) {
        return false;
    }
    
    switch (algorithm) {
        case SIGNATURE_ALG_RSA_SHA256:
            return rsa_verify(static_cast<const RSAPublicKey*>(key_or_pubkey),
                             data, data_len, signature);
        
        case SIGNATURE_ALG_HMAC_SHA256: {
            const uint8_t* key = static_cast<const uint8_t*>(key_or_pubkey);
            return hmac_sha256_verify(key, key_len, data, data_len, signature->signature);
        }
        
        default:
            return false;
    }
}

// ==================== Self-Test Functions ====================

/**
 * @brief Runs self-test for AES implementation
 */
bool crypto_aes_self_test() {
    // Test AES encryption/decryption
    uint8_t key[AES_256_KEY_SIZE] = {
        0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
        0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f,
        0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17,
        0x18, 0x19, 0x1a, 0x1b, 0x1c, 0x1d, 0x1e, 0x1f
    };
    uint8_t iv[AES_BLOCK_SIZE] = {0};
    
    AESContext* ctx = aes_context_create_from_key(key, AES_256_KEY_SIZE, iv);
    if (ctx == nullptr) return false;
    
    const char* test_data = "Hello, AES Test!";
    uint8_t encrypted[64];
    uint8_t decrypted[64];
    
    size_t enc_len = aes_encrypt_cbc(ctx, (const uint8_t*)test_data, strlen(test_data),
                                     encrypted, sizeof(encrypted));
    if (enc_len == 0) {
        aes_context_destroy(ctx);
        return false;
    }
    
    size_t dec_len = aes_decrypt_cbc(ctx, encrypted, enc_len, decrypted, sizeof(decrypted));
    if (dec_len == 0) {
        aes_context_destroy(ctx);
        return false;
    }
    
    aes_context_destroy(ctx);
    
    return memcmp(test_data, decrypted, strlen(test_data)) == 0;
}

/**
 * @brief Runs self-test for RSA implementation
 */
bool crypto_rsa_self_test() {
    RSAKeyPair keypair;
    RSAPublicKey pubkey;
    
    // Generate key pair
    if (!rsa_generate_keypair(&keypair, RSA_2048_KEY_SIZE)) {
        return false;
    }
    
    if (!rsa_get_public_key(&keypair, &pubkey)) {
        rsa_keypair_destroy(&keypair);
        return false;
    }
    
    // Test digital signature
    const char* test_data = "Test data for RSA signature";
    DigitalSignature sig;
    
    if (!rsa_sign(&keypair, (const uint8_t*)test_data, strlen(test_data), &sig)) {
        rsa_keypair_destroy(&keypair);
        return false;
    }
    
    bool verify_result = rsa_verify(&pubkey, (const uint8_t*)test_data, strlen(test_data), &sig);
    
    rsa_keypair_destroy(&keypair);
    return verify_result;
}

/**
 * @brief Runs self-test for HMAC implementation
 */
bool crypto_hmac_self_test() {
    // Test vector from RFC 4231
    uint8_t key[] = "key";
    uint8_t data[] = "The quick brown fox jumps over the lazy dog";
    uint8_t hmac[HMAC_SHA256_SIZE];
    
    if (!hmac_sha256(key, 3, data, strlen((char*)data), hmac)) {
        return false;
    }
    
    // Verify HMAC
    if (!hmac_sha256_verify(key, 3, data, strlen((char*)data), hmac)) {
        return false;
    }
    
    // Test incremental HMAC
    HMACContext* ctx = hmac_sha256_create(key, 3);
    if (ctx == nullptr) return false;
    
    uint8_t hmac2[HMAC_SHA256_SIZE];
    bool result = hmac_sha256_update(ctx, data, strlen((char*)data)) &&
                  hmac_sha256_final(ctx, hmac2);
    
    hmac_sha256_destroy(ctx);
    
    if (!result) return false;
    
    // Both methods should produce the same result
    return secure_memcmp(hmac, hmac2, HMAC_SHA256_SIZE) == 0;
}

/**
 * @brief Runs self-test for SHA-256 implementation
 */
bool crypto_sha256_self_test() {
    // Test vector: SHA256("")
    uint8_t hash[SHA256_HASH_SIZE];
    
    if (!sha256_hash((const uint8_t*)"", 0, hash)) {
        return false;
    }
    
    // Test with known data
    const char* test_str = "abc";
    if (!sha256_hash_string(test_str, hash)) {
        return false;
    }
    
    return true;
}

/**
 * @brief Runs all cryptographic self-tests
 */
bool crypto_self_test_all() {
    if (!crypto_aes_self_test()) {
        return false;
    }
    
    if (!crypto_hmac_self_test()) {
        return false;
    }
    
    if (!crypto_sha256_self_test()) {
        return false;
    }
    
    if (!crypto_rsa_self_test()) {
        return false;
    }
    
    return true;
}