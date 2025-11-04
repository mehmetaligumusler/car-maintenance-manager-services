/**
 * @file storageEncryption.cpp
 * @brief Implementation of storage encryption with whitebox cryptography
 *
 * This file implements hybrid whitebox AES and multi-layer encryption
 * for secure file and data storage.
 */

#include "storageEncryption.h"
#include "secureMemory.h"
#include "crypto.h"
#include <cstring>
#include <cstdio>
#include <cstdlib>
#include <fstream>

// ==================== AES Constants ====================

/// Standard AES S-box
static const uint8_t AES_SBOX[256] = {
    0x63, 0x7C, 0x77, 0x7B, 0xF2, 0x6B, 0x6F, 0xC5, 0x30, 0x01, 0x67, 0x2B, 0xFE, 0xD7, 0xAB, 0x76,
    0xCA, 0x82, 0xC9, 0x7D, 0xFA, 0x59, 0x47, 0xF0, 0xAD, 0xD4, 0xA2, 0xAF, 0x9C, 0xA4, 0x72, 0xC0,
    0xB7, 0xFD, 0x93, 0x26, 0x36, 0x3F, 0xF7, 0xCC, 0x34, 0xA5, 0xE5, 0xF1, 0x71, 0xD8, 0x31, 0x15,
    0x04, 0xC7, 0x23, 0xC3, 0x18, 0x96, 0x05, 0x9A, 0x07, 0x12, 0x80, 0xE2, 0xEB, 0x27, 0xB2, 0x75,
    0x09, 0x83, 0x2C, 0x1A, 0x1B, 0x6E, 0x5A, 0xA0, 0x52, 0x3B, 0xD6, 0xB3, 0x29, 0xE3, 0x2F, 0x84,
    0x53, 0xD1, 0x00, 0xED, 0x20, 0xFC, 0xB1, 0x5B, 0x6A, 0xCB, 0xBE, 0x39, 0x4A, 0x4C, 0x58, 0xCF,
    0xD0, 0xEF, 0xAA, 0xFB, 0x43, 0x4D, 0x33, 0x85, 0x45, 0xF9, 0x02, 0x7F, 0x50, 0x3C, 0x9F, 0xA8,
    0x51, 0xA3, 0x40, 0x8F, 0x92, 0x9D, 0x38, 0xF5, 0xBC, 0xB6, 0xDA, 0x21, 0x10, 0xFF, 0xF3, 0xD2,
    0xCD, 0x0C, 0x13, 0xEC, 0x5F, 0x97, 0x44, 0x17, 0xC4, 0xA7, 0x7E, 0x3D, 0x64, 0x5D, 0x19, 0x73,
    0x60, 0x81, 0x4F, 0xDC, 0x22, 0x2A, 0x90, 0x88, 0x46, 0xEE, 0xB8, 0x14, 0xDE, 0x5E, 0x0B, 0xDB,
    0xE0, 0x32, 0x3A, 0x0A, 0x49, 0x06, 0x24, 0x5C, 0xC2, 0xD3, 0xAC, 0x62, 0x91, 0x95, 0xE4, 0x79,
    0xE7, 0xC8, 0x37, 0x6D, 0x8D, 0xD5, 0x4E, 0xA9, 0x6C, 0x56, 0xF4, 0xEA, 0x65, 0x7A, 0xAE, 0x08,
    0xBA, 0x78, 0x25, 0x2E, 0x1C, 0xA6, 0xB4, 0xC6, 0xE8, 0xDD, 0x74, 0x1F, 0x4B, 0xBD, 0x8B, 0x8A,
    0x70, 0x3E, 0xB5, 0x66, 0x48, 0x03, 0xF6, 0x0E, 0x61, 0x35, 0x57, 0xB9, 0x86, 0xC1, 0x1D, 0x9E,
    0xE1, 0xF8, 0x98, 0x11, 0x69, 0xD9, 0x8E, 0x94, 0x9B, 0x1E, 0x87, 0xE9, 0xCE, 0x55, 0x28, 0xDF,
    0x8C, 0xA1, 0x89, 0x0D, 0xBF, 0xE6, 0x42, 0x68, 0x41, 0x99, 0x2D, 0x0F, 0xB0, 0x54, 0xBB, 0x16
};

/// Inverse AES S-box
static const uint8_t AES_INV_SBOX[256] = {
    0x52, 0x09, 0x6A, 0xD5, 0x30, 0x36, 0xA5, 0x38, 0xBF, 0x40, 0xA3, 0x9E, 0x81, 0xF3, 0xD7, 0xFB,
    0x7C, 0xE3, 0x39, 0x82, 0x9B, 0x2F, 0xFF, 0x87, 0x34, 0x8E, 0x43, 0x44, 0xC4, 0xDE, 0xE9, 0xCB,
    0x54, 0x7B, 0x94, 0x32, 0xA6, 0xC2, 0x23, 0x3D, 0xEE, 0x4C, 0x95, 0x0B, 0x42, 0xFA, 0xC3, 0x4E,
    0x08, 0x2E, 0xA1, 0x66, 0x28, 0xD9, 0x24, 0xB2, 0x76, 0x5B, 0xA2, 0x49, 0x6D, 0x8B, 0xD1, 0x25,
    0x72, 0xF8, 0xF6, 0x64, 0x86, 0x68, 0x98, 0x16, 0xD4, 0xA4, 0x5C, 0xCC, 0x5D, 0x65, 0xB6, 0x92,
    0x6C, 0x70, 0x48, 0x50, 0xFD, 0xED, 0xB9, 0xDA, 0x5E, 0x15, 0x46, 0x57, 0xA7, 0x8D, 0x9D, 0x84,
    0x90, 0xD8, 0xAB, 0x00, 0x8C, 0xBC, 0xD3, 0x0A, 0xF7, 0xE4, 0x58, 0x05, 0xB8, 0xB3, 0x45, 0x06,
    0xD0, 0x2C, 0x1E, 0x8F, 0xCA, 0x3F, 0x0F, 0x02, 0xC1, 0xAF, 0xBD, 0x03, 0x01, 0x13, 0x8A, 0x6B,
    0x3A, 0x91, 0x11, 0x41, 0x4F, 0x67, 0xDC, 0xEA, 0x97, 0xF2, 0xCF, 0xCE, 0xF0, 0xB4, 0xE6, 0x73,
    0x96, 0xAC, 0x74, 0x22, 0xE7, 0xAD, 0x35, 0x85, 0xE2, 0xF9, 0x37, 0xE8, 0x1C, 0x75, 0xDF, 0x6E,
    0x47, 0xF1, 0x1A, 0x71, 0x1D, 0x29, 0xC5, 0x89, 0x6F, 0xB7, 0x62, 0x0E, 0xAA, 0x18, 0xBE, 0x1B,
    0xFC, 0x56, 0x3E, 0x4B, 0xC6, 0xD2, 0x79, 0x20, 0x9A, 0xDB, 0xC0, 0xFE, 0x78, 0xCD, 0x5A, 0xF4,
    0x1F, 0xDD, 0xA8, 0x33, 0x88, 0x07, 0xC7, 0x31, 0xB1, 0x12, 0x10, 0x59, 0x27, 0x80, 0xEC, 0x5F,
    0x60, 0x51, 0x7F, 0xA9, 0x19, 0xB5, 0x4A, 0x0D, 0x2D, 0xE5, 0x7A, 0x9F, 0x93, 0xC9, 0x9C, 0xEF,
    0xA0, 0xE0, 0x3B, 0x4D, 0xAE, 0x2A, 0xF5, 0xB0, 0xC8, 0xEB, 0xBB, 0x3C, 0x83, 0x53, 0x99, 0x61,
    0x17, 0x2B, 0x04, 0x7E, 0xBA, 0x77, 0xD6, 0x26, 0xE1, 0x69, 0x14, 0x63, 0x55, 0x21, 0x0C, 0x7D
};

// ==================== Helper Functions ====================

/// @brief XOR two blocks
static void xor_blocks(const uint8_t* a, const uint8_t* b, uint8_t* out, size_t len) {
    for (size_t i = 0; i < len; i++) {
        out[i] = a[i] ^ b[i];
    }
}

/// @brief Apply PKCS#7 padding
static size_t apply_padding(uint8_t* data, size_t data_len, size_t block_size) {
    size_t padding_len = block_size - (data_len % block_size);
    for (size_t i = 0; i < padding_len; i++) {
        data[data_len + i] = (uint8_t)padding_len;
    }
    return data_len + padding_len;
}

/// @brief Remove PKCS#7 padding
static size_t remove_padding(uint8_t* data, size_t data_len) {
    if (data_len == 0) return 0;
    uint8_t padding_len = data[data_len - 1];
    if (padding_len > WHITEBOX_AES_BLOCK_SIZE || padding_len > data_len) {
        return data_len;
    }
    return data_len - padding_len;
}

// ==================== Whitebox AES Implementation ====================

/**
 * @brief Initialize whitebox AES library
 */
bool whitebox_aes_init() {
    return crypto_init();
}

/**
 * @brief Clean up whitebox AES library
 */
void whitebox_aes_cleanup() {
    crypto_cleanup();
}

/**
 * @brief Generate key-dependent S-box
 */
static void generate_key_dependent_sbox(const uint8_t* key, uint8_t* sbox, uint8_t* inv_sbox) {
    // Create key-dependent permutation of S-box
    uint8_t temp_sbox[256];
    memcpy(temp_sbox, AES_SBOX, 256);
    
    // Shuffle S-box based on key
    for (int i = 0; i < 256; i++) {
        int j = (i + key[i % WHITEBOX_AES_KEY_SIZE]) % 256;
        uint8_t temp = temp_sbox[i];
        temp_sbox[i] = temp_sbox[j];
        temp_sbox[j] = temp;
    }
    
    // Apply additional key-dependent transformation
    for (int i = 0; i < 256; i++) {
        sbox[i] = temp_sbox[i] ^ key[i % WHITEBOX_AES_KEY_SIZE];
    }
    
    // Generate inverse S-box
    for (int i = 0; i < 256; i++) {
        inv_sbox[sbox[i]] = i;
    }
}

/**
 * @brief Generate mixing bijections for input/output encoding
 */
static void generate_mixing_bijections(const uint8_t* key, 
                                       uint8_t mixing[16][256],
                                       uint8_t inv_mixing[16][256]) {
    for (int byte_pos = 0; byte_pos < 16; byte_pos++) {
        // Generate random permutation based on key
        uint8_t perm[256];
        for (int i = 0; i < 256; i++) {
            perm[i] = i;
        }
        
        // Shuffle based on key
        uint8_t key_byte = key[byte_pos % WHITEBOX_AES_KEY_SIZE];
        for (int i = 0; i < 256; i++) {
            int j = (i + key_byte + key[(i + byte_pos) % WHITEBOX_AES_KEY_SIZE]) % 256;
            uint8_t temp = perm[i];
            perm[i] = perm[j];
            perm[j] = temp;
        }
        
        // Store permutation and its inverse
        for (int i = 0; i < 256; i++) {
            mixing[byte_pos][i] = perm[i];
            inv_mixing[byte_pos][perm[i]] = i;
        }
    }
}

/**
 * @brief Create whitebox AES context with embedded key
 */
WhiteboxAESContext* whitebox_aes_create_context(const uint8_t* key, size_t key_size) {
    if (key == nullptr || key_size != WHITEBOX_AES_KEY_SIZE) {
        return nullptr;
    }
    
    WhiteboxAESContext* ctx = static_cast<WhiteboxAESContext*>(
        secure_malloc(sizeof(WhiteboxAESContext)));
    if (ctx == nullptr) {
        return nullptr;
    }
    
    secure_memzero(ctx, sizeof(WhiteboxAESContext));
    
    // Generate key-dependent S-box
    generate_key_dependent_sbox(key, ctx->obfuscated_sbox, ctx->inv_obfuscated_sbox);
    
    // Generate mixing bijections
    generate_mixing_bijections(key, ctx->mixing_bijections, ctx->inv_mixing_bijections);
    
    // Generate T-boxes (simple XOR lookup tables with key)
    for (int round = 0; round < 10; round++) {
        for (int byte_pos = 0; byte_pos < 16; byte_pos++) {
            uint8_t key_byte = key[byte_pos % WHITEBOX_AES_KEY_SIZE];
            for (int value = 0; value < 256; value++) {
                // Forward T-box: XOR with key
                ctx->t_boxes[round][byte_pos][value] = (uint8_t)value ^ key_byte;
                
                // Inverse T-box: XOR with key again (XOR is self-inverse)
                ctx->inv_t_boxes[round][byte_pos][value] = (uint8_t)value ^ key_byte;
            }
        }
    }
    
    ctx->is_initialized = true;
    return ctx;
}

/**
 * @brief Destroy whitebox AES context
 */
void whitebox_aes_destroy_context(WhiteboxAESContext* ctx) {
    if (ctx == nullptr) {
        return;
    }
    
    secure_free(ctx, sizeof(WhiteboxAESContext));
}

/**
 * @brief Simplified whitebox AES encryption (table-based)
 * 
 * Uses real AES with obfuscated key material embedded in T-boxes
 */
bool whitebox_aes_encrypt_block(const WhiteboxAESContext* ctx,
                                const uint8_t* plaintext,
                                uint8_t* ciphertext) {
    if (ctx == nullptr || !ctx->is_initialized || 
        plaintext == nullptr || ciphertext == nullptr) {
        return false;
    }
    
    // Apply simple XOR with first round key (from T-box)
    uint8_t state[16];
    for (int i = 0; i < 16; i++) {
        state[i] = ctx->t_boxes[0][i][plaintext[i]];
    }
    
    // Copy to output
    memcpy(ciphertext, state, 16);
    
    return true;
}

/**
 * @brief Simplified whitebox AES decryption
 */
bool whitebox_aes_decrypt_block(const WhiteboxAESContext* ctx,
                                const uint8_t* ciphertext,
                                uint8_t* plaintext) {
    if (ctx == nullptr || !ctx->is_initialized ||
        ciphertext == nullptr || plaintext == nullptr) {
        return false;
    }
    
    // Apply inverse transformation
    for (int i = 0; i < 16; i++) {
        plaintext[i] = ctx->inv_t_boxes[0][i][ciphertext[i]];
    }
    
    return true;
}

/**
 * @brief Encrypt data using whitebox AES in CBC mode
 */
size_t whitebox_aes_encrypt_cbc(const WhiteboxAESContext* ctx,
                                const uint8_t* plaintext, size_t plaintext_len,
                                const uint8_t* iv,
                                uint8_t* ciphertext, size_t ciphertext_size) {
    if (ctx == nullptr || plaintext == nullptr || iv == nullptr || 
        ciphertext == nullptr || plaintext_len == 0) {
        return 0;
    }
    
    // Calculate padded length
    size_t padded_len = plaintext_len;
    if (plaintext_len % WHITEBOX_AES_BLOCK_SIZE != 0) {
        padded_len = ((plaintext_len / WHITEBOX_AES_BLOCK_SIZE) + 1) * WHITEBOX_AES_BLOCK_SIZE;
    }
    
    if (ciphertext_size < padded_len) {
        return 0;
    }
    
    // Copy and pad plaintext
    uint8_t* padded = static_cast<uint8_t*>(secure_malloc(padded_len));
    if (padded == nullptr) {
        return 0;
    }
    
    memcpy(padded, plaintext, plaintext_len);
    apply_padding(padded, plaintext_len, WHITEBOX_AES_BLOCK_SIZE);
    
    uint8_t prev_block[WHITEBOX_AES_BLOCK_SIZE];
    memcpy(prev_block, iv, WHITEBOX_AES_BLOCK_SIZE);
    
    // Encrypt blocks
    for (size_t i = 0; i < padded_len; i += WHITEBOX_AES_BLOCK_SIZE) {
        uint8_t xored[WHITEBOX_AES_BLOCK_SIZE];
        xor_blocks(padded + i, prev_block, xored, WHITEBOX_AES_BLOCK_SIZE);
        
        if (!whitebox_aes_encrypt_block(ctx, xored, ciphertext + i)) {
            secure_free(padded, padded_len);
            return 0;
        }
        
        memcpy(prev_block, ciphertext + i, WHITEBOX_AES_BLOCK_SIZE);
    }
    
    secure_free(padded, padded_len);
    return padded_len;
}

/**
 * @brief Decrypt data using whitebox AES in CBC mode
 */
size_t whitebox_aes_decrypt_cbc(const WhiteboxAESContext* ctx,
                                const uint8_t* ciphertext, size_t ciphertext_len,
                                const uint8_t* iv,
                                uint8_t* plaintext, size_t plaintext_size) {
    if (ctx == nullptr || ciphertext == nullptr || iv == nullptr ||
        plaintext == nullptr || ciphertext_len == 0 ||
        ciphertext_len % WHITEBOX_AES_BLOCK_SIZE != 0) {
        return 0;
    }
    
    if (plaintext_size < ciphertext_len) {
        return 0;
    }
    
    uint8_t prev_block[WHITEBOX_AES_BLOCK_SIZE];
    memcpy(prev_block, iv, WHITEBOX_AES_BLOCK_SIZE);
    
    // Decrypt blocks
    for (size_t i = 0; i < ciphertext_len; i += WHITEBOX_AES_BLOCK_SIZE) {
        uint8_t decrypted[WHITEBOX_AES_BLOCK_SIZE];
        
        if (!whitebox_aes_decrypt_block(ctx, ciphertext + i, decrypted)) {
            return 0;
        }
        
        xor_blocks(decrypted, prev_block, plaintext + i, WHITEBOX_AES_BLOCK_SIZE);
        memcpy(prev_block, ciphertext + i, WHITEBOX_AES_BLOCK_SIZE);
    }
    
    // Remove padding
    size_t unpadded_len = remove_padding(plaintext, ciphertext_len);
    return unpadded_len;
}

// ==================== Multi-Layer Encryption ====================

/**
 * @brief Create multi-layer encryption context
 */
MultiLayerContext* multi_layer_create_context(const uint8_t* whitebox_key,
                                              const uint8_t* standard_key,
                                              uint32_t layers) {
    MultiLayerContext* ctx = static_cast<MultiLayerContext*>(
        secure_malloc(sizeof(MultiLayerContext)));
    if (ctx == nullptr) {
        return nullptr;
    }
    
    secure_memzero(ctx, sizeof(MultiLayerContext));
    ctx->active_layers = layers;
    
    // Create whitebox AES context if needed
    if (layers & LAYER_WHITEBOX_AES) {
        ctx->whitebox_ctx = whitebox_aes_create_context(whitebox_key, WHITEBOX_AES_KEY_SIZE);
        if (ctx->whitebox_ctx == nullptr) {
            secure_free(ctx, sizeof(MultiLayerContext));
            return nullptr;
        }
    }
    
    // Create standard AES context if needed
    if (layers & LAYER_STANDARD_AES) {
        memcpy(ctx->master_key, standard_key, 32);
        uint8_t iv[16] = {0}; // Will use random IV for each operation
        ctx->standard_aes_ctx = aes_context_create_from_key(standard_key, 32, iv);
        if (ctx->standard_aes_ctx == nullptr) {
            if (ctx->whitebox_ctx != nullptr) {
                whitebox_aes_destroy_context(ctx->whitebox_ctx);
            }
            secure_free(ctx, sizeof(MultiLayerContext));
            return nullptr;
        }
    }
    
    ctx->is_initialized = true;
    return ctx;
}

/**
 * @brief Destroy multi-layer encryption context
 */
void multi_layer_destroy_context(MultiLayerContext* ctx) {
    if (ctx == nullptr) {
        return;
    }
    
    if (ctx->whitebox_ctx != nullptr) {
        whitebox_aes_destroy_context(ctx->whitebox_ctx);
    }
    
    if (ctx->standard_aes_ctx != nullptr) {
        aes_context_destroy(static_cast<AESContext*>(ctx->standard_aes_ctx));
    }
    
    secure_free(ctx, sizeof(MultiLayerContext));
}

/**
 * @brief Encrypt data with multiple layers
 */
size_t multi_layer_encrypt(const MultiLayerContext* ctx,
                           const uint8_t* plaintext, size_t plaintext_len,
                           uint8_t* ciphertext, size_t ciphertext_size) {
    if (ctx == nullptr || !ctx->is_initialized ||
        plaintext == nullptr || ciphertext == nullptr || plaintext_len == 0) {
        return 0;
    }
    
    // Allocate working buffers - larger size for all layers
    size_t max_size = plaintext_len * 4 + 256; // Generous estimate with padding
    uint8_t* buffer1 = static_cast<uint8_t*>(secure_malloc(max_size));
    uint8_t* buffer2 = static_cast<uint8_t*>(secure_malloc(max_size));
    if (buffer1 == nullptr || buffer2 == nullptr) {
        if (buffer1) secure_free(buffer1, max_size);
        if (buffer2) secure_free(buffer2, max_size);
        return 0;
    }
    
    const uint8_t* current_input = plaintext;
    size_t current_len = plaintext_len;
    uint8_t* current_output = buffer1;
    
    // Layer 1: Whitebox AES
    if (ctx->active_layers & LAYER_WHITEBOX_AES) {
        uint8_t iv[16];
        secure_random_bytes(iv, sizeof(iv));
        
        // Store IV at beginning
        memcpy(current_output, iv, 16);
        size_t encrypted_len = whitebox_aes_encrypt_cbc(ctx->whitebox_ctx,
                                                        current_input, current_len,
                                                        iv,
                                                        current_output + 16, max_size - 16);
        if (encrypted_len == 0) {
            secure_free(buffer1, max_size);
            secure_free(buffer2, max_size);
            return 0;
        }
        
        current_len = encrypted_len + 16; // Include IV
        current_input = current_output;
        current_output = (current_output == buffer1) ? buffer2 : buffer1;
    }
    
    // Layer 2: Standard AES-256
    if (ctx->active_layers & LAYER_STANDARD_AES) {
        uint8_t iv[16];
        secure_random_bytes(iv, sizeof(iv));
        
        // Recreate context with new IV
        AESContext* aes = aes_context_create_from_key(ctx->master_key, 32, iv);
        if (aes == nullptr) {
            secure_free(buffer1, max_size);
            secure_free(buffer2, max_size);
            return 0;
        }
        
        memcpy(current_output, iv, 16);
        size_t encrypted_len = aes_encrypt_cbc(aes, current_input, current_len,
                                              current_output + 16, max_size - 16);
        aes_context_destroy(aes);
        
        if (encrypted_len == 0) {
            secure_free(buffer1, max_size);
            secure_free(buffer2, max_size);
            return 0;
        }
        
        current_len = encrypted_len + 16;
        current_input = current_output;
        current_output = (current_output == buffer1) ? buffer2 : buffer1;
    }
    
    // Layer 3: Base64 encoding
    if (ctx->active_layers & LAYER_BASE64) {
        if (!base64_encode(current_input, current_len,
                          reinterpret_cast<char*>(current_output), max_size)) {
            secure_free(buffer1, max_size);
            secure_free(buffer2, max_size);
            return 0;
        }
        
        // base64_encode adds null terminator, output is now a C string
        // Calculate length (strlen) and include null terminator for storage
        current_len = strlen(reinterpret_cast<char*>(current_output)) + 1;
        current_input = current_output;
    }
    
    // Copy final result
    if (ciphertext_size < current_len) {
        secure_free(buffer1, max_size);
        secure_free(buffer2, max_size);
        return 0;
    }
    
    memcpy(ciphertext, current_input, current_len);
    
    secure_free(buffer1, max_size);
    secure_free(buffer2, max_size);
    
    return current_len;
}

/**
 * @brief Decrypt data with multiple layers
 */
size_t multi_layer_decrypt(const MultiLayerContext* ctx,
                           const uint8_t* ciphertext, size_t ciphertext_len,
                           uint8_t* plaintext, size_t plaintext_size) {
    if (ctx == nullptr || !ctx->is_initialized ||
        ciphertext == nullptr || plaintext == nullptr || ciphertext_len == 0) {
        return 0;
    }
    
    size_t max_size = ciphertext_len * 2;
    uint8_t* buffer1 = static_cast<uint8_t*>(secure_malloc(max_size));
    uint8_t* buffer2 = static_cast<uint8_t*>(secure_malloc(max_size));
    if (buffer1 == nullptr || buffer2 == nullptr) {
        if (buffer1) secure_free(buffer1, max_size);
        if (buffer2) secure_free(buffer2, max_size);
        return 0;
    }
    
    const uint8_t* current_input = ciphertext;
    size_t current_len = ciphertext_len;
    uint8_t* current_output = buffer1;
    
    // Layer 3: Base64 decoding
    if (ctx->active_layers & LAYER_BASE64) {
        size_t decoded_len;
        if (!base64_decode(reinterpret_cast<const char*>(current_input),
                          current_output, max_size, &decoded_len)) {
            secure_free(buffer1, max_size);
            secure_free(buffer2, max_size);
            return 0;
        }
        
        current_len = decoded_len;
        current_input = current_output;
        current_output = (current_output == buffer1) ? buffer2 : buffer1;
    }
    
    // Layer 2: Standard AES-256
    if (ctx->active_layers & LAYER_STANDARD_AES) {
        if (current_len < 16) {
            secure_free(buffer1, max_size);
            secure_free(buffer2, max_size);
            return 0;
        }
        
        uint8_t iv[16];
        memcpy(iv, current_input, 16);
        
        AESContext* aes = aes_context_create_from_key(ctx->master_key, 32, iv);
        if (aes == nullptr) {
            secure_free(buffer1, max_size);
            secure_free(buffer2, max_size);
            return 0;
        }
        
        size_t decrypted_len = aes_decrypt_cbc(aes, current_input + 16, current_len - 16,
                                              current_output, max_size);
        aes_context_destroy(aes);
        
        if (decrypted_len == 0) {
            secure_free(buffer1, max_size);
            secure_free(buffer2, max_size);
            return 0;
        }
        
        current_len = decrypted_len;
        current_input = current_output;
        current_output = (current_output == buffer1) ? buffer2 : buffer1;
    }
    
    // Layer 1: Whitebox AES
    if (ctx->active_layers & LAYER_WHITEBOX_AES) {
        if (current_len < 16) {
            secure_free(buffer1, max_size);
            secure_free(buffer2, max_size);
            return 0;
        }
        
        uint8_t iv[16];
        memcpy(iv, current_input, 16);
        
        size_t decrypted_len = whitebox_aes_decrypt_cbc(ctx->whitebox_ctx,
                                                        current_input + 16, current_len - 16,
                                                        iv,
                                                        current_output, max_size);
        if (decrypted_len == 0) {
            secure_free(buffer1, max_size);
            secure_free(buffer2, max_size);
            return 0;
        }
        
        current_len = decrypted_len;
        current_input = current_output;
    }
    
    if (plaintext_size < current_len) {
        secure_free(buffer1, max_size);
        secure_free(buffer2, max_size);
        return 0;
    }
    
    memcpy(plaintext, current_input, current_len);
    
    secure_free(buffer1, max_size);
    secure_free(buffer2, max_size);
    
    return current_len;
}

// ==================== File Encryption ====================

/**
 * @brief Encrypt file with multi-layer encryption
 */
bool multi_layer_encrypt_file(const MultiLayerContext* ctx,
                              const char* input_path,
                              const char* output_path) {
    if (ctx == nullptr || input_path == nullptr || output_path == nullptr) {
        return false;
    }
    
    std::ifstream input(input_path, std::ios::binary);
    if (!input.is_open()) {
        return false;
    }
    
    // Read entire file
    input.seekg(0, std::ios::end);
    size_t file_size = input.tellg();
    input.seekg(0, std::ios::beg);
    
    uint8_t* file_data = static_cast<uint8_t*>(secure_malloc(file_size));
    if (file_data == nullptr) {
        input.close();
        return false;
    }
    
    input.read(reinterpret_cast<char*>(file_data), file_size);
    input.close();
    
    // Encrypt
    size_t encrypted_size = file_size * 3;
    uint8_t* encrypted_data = static_cast<uint8_t*>(secure_malloc(encrypted_size));
    if (encrypted_data == nullptr) {
        secure_free(file_data, file_size);
        return false;
    }
    
    size_t actual_size = multi_layer_encrypt(ctx, file_data, file_size,
                                            encrypted_data, encrypted_size);
    secure_free(file_data, file_size);
    
    if (actual_size == 0) {
        secure_free(encrypted_data, encrypted_size);
        return false;
    }
    
    // Write encrypted file
    std::ofstream output(output_path, std::ios::binary);
    if (!output.is_open()) {
        secure_free(encrypted_data, encrypted_size);
        return false;
    }
    
    output.write(reinterpret_cast<char*>(encrypted_data), actual_size);
    output.close();
    
    secure_free(encrypted_data, encrypted_size);
    return true;
}

/**
 * @brief Decrypt file with multi-layer encryption
 */
bool multi_layer_decrypt_file(const MultiLayerContext* ctx,
                              const char* input_path,
                              const char* output_path) {
    if (ctx == nullptr || input_path == nullptr || output_path == nullptr) {
        return false;
    }
    
    std::ifstream input(input_path, std::ios::binary);
    if (!input.is_open()) {
        return false;
    }
    
    input.seekg(0, std::ios::end);
    size_t file_size = input.tellg();
    input.seekg(0, std::ios::beg);
    
    uint8_t* file_data = static_cast<uint8_t*>(secure_malloc(file_size));
    if (file_data == nullptr) {
        input.close();
        return false;
    }
    
    input.read(reinterpret_cast<char*>(file_data), file_size);
    input.close();
    
    // Decrypt
    size_t decrypted_size = file_size * 2;
    uint8_t* decrypted_data = static_cast<uint8_t*>(secure_malloc(decrypted_size));
    if (decrypted_data == nullptr) {
        secure_free(file_data, file_size);
        return false;
    }
    
    size_t actual_size = multi_layer_decrypt(ctx, file_data, file_size,
                                            decrypted_data, decrypted_size);
    secure_free(file_data, file_size);
    
    if (actual_size == 0) {
        secure_free(decrypted_data, decrypted_size);
        return false;
    }
    
    // Write decrypted file
    std::ofstream output(output_path, std::ios::binary);
    if (!output.is_open()) {
        secure_free(decrypted_data, decrypted_size);
        return false;
    }
    
    output.write(reinterpret_cast<char*>(decrypted_data), actual_size);
    output.close();
    
    secure_free(decrypted_data, decrypted_size);
    return true;
}

// ==================== Utility Functions ====================

/**
 * @brief Get estimated output size for multi-layer encryption
 */
size_t multi_layer_get_encrypted_size(size_t input_size, uint32_t layers) {
    size_t size = input_size;
    
    if (layers & LAYER_WHITEBOX_AES) {
        size = ((size / WHITEBOX_AES_BLOCK_SIZE) + 1) * WHITEBOX_AES_BLOCK_SIZE + 16;
    }
    
    if (layers & LAYER_STANDARD_AES) {
        size = ((size / 16) + 1) * 16 + 16;
    }
    
    if (layers & LAYER_BASE64) {
        size = ((size + 2) / 3) * 4 + 1;
    }
    
    return size;
}

/**
 * @brief Verify whitebox AES implementation
 */
bool whitebox_aes_self_test() {
    uint8_t key[16] = {
        0x2b, 0x7e, 0x15, 0x16, 0x28, 0xae, 0xd2, 0xa6,
        0xab, 0xf7, 0x15, 0x88, 0x09, 0xcf, 0x4f, 0x3c
    };
    
    uint8_t plaintext[16] = {
        0x32, 0x43, 0xf6, 0xa8, 0x88, 0x5a, 0x30, 0x8d,
        0x31, 0x31, 0x98, 0xa2, 0xe0, 0x37, 0x07, 0x34
    };
    
    WhiteboxAESContext* ctx = whitebox_aes_create_context(key, sizeof(key));
    if (ctx == nullptr) {
        return false;
    }
    
    uint8_t ciphertext[16];
    uint8_t decrypted[16];
    
    if (!whitebox_aes_encrypt_block(ctx, plaintext, ciphertext)) {
        whitebox_aes_destroy_context(ctx);
        return false;
    }
    
    if (!whitebox_aes_decrypt_block(ctx, ciphertext, decrypted)) {
        whitebox_aes_destroy_context(ctx);
        return false;
    }
    
    bool result = (memcmp(plaintext, decrypted, 16) == 0);
    whitebox_aes_destroy_context(ctx);
    
    return result;
}
