/**
 * @file storageEncryption.h
 * @brief Storage encryption with whitebox cryptography and multiple layers
 *
 * This file implements storage security using whitebox AES, standard AES,
 * and multiple encryption layers for file and data protection.
 */

#ifndef STORAGE_ENCRYPTION_H
#define STORAGE_ENCRYPTION_H

#include "commonTypes.h"
#include <cstddef>
#include <cstdint>

#ifdef __cplusplus
extern "C" {
#endif

// ==================== Whitebox AES Constants ====================

#define WHITEBOX_AES_KEY_SIZE 16          ///< Whitebox AES key size (128-bit)
#define WHITEBOX_AES_BLOCK_SIZE 16        ///< Whitebox AES block size
#define WHITEBOX_SBOX_SIZE 256            ///< Size of S-box lookup table
#define WHITEBOX_TABLE_SIZE 256           ///< Size of transformation table

// ==================== Whitebox DES Constants ====================

#define WHITEBOX_DES_KEY_SIZE 8           ///< Whitebox DES key size (64-bit, 56 effective)
#define WHITEBOX_DES_BLOCK_SIZE 8         ///< Whitebox DES block size
#define WHITEBOX_DES_ROUNDS 16            ///< Number of DES rounds

// ==================== Whitebox AES Context ====================

/**
 * @brief Whitebox AES context structure
 *
 * Contains pre-computed lookup tables with embedded key material.
 * The key is obfuscated within the tables, making key extraction difficult.
 */
typedef struct {
  uint8_t t_boxes[10][16][256];         ///< T-boxes for each round (key-dependent)
  uint8_t inv_t_boxes[10][16][256];     ///< Inverse T-boxes for decryption
  uint8_t obfuscated_sbox[256];         ///< Key-dependent S-box
  uint8_t inv_obfuscated_sbox[256];     ///< Inverse S-box for decryption
  uint8_t mixing_bijections[16][256];   ///< Input/output mixing bijections
  uint8_t inv_mixing_bijections[16][256]; ///< Inverse mixing bijections
  bool is_initialized;                   ///< Initialization status
} WhiteboxAESContext;

// ==================== Whitebox DES Context ====================

/**
 * @brief Whitebox DES context structure
 *
 * Contains pre-computed lookup tables with embedded key material for DES.
 * Uses Chow et al.'s whitebox DES construction with external encodings.
 */
typedef struct {
  uint32_t round_tables[16][8][64];     ///< Round lookup tables with embedded subkeys
  uint8_t input_encoding[64][256];      ///< External input encoding bijections
  uint8_t output_encoding[64][256];     ///< External output encoding bijections
  uint8_t inv_input_encoding[64][256];  ///< Inverse input encoding
  uint8_t inv_output_encoding[64][256]; ///< Inverse output encoding
  uint8_t mixing_tables[16][48][256];   ///< Internal mixing bijections
  bool is_initialized;                   ///< Initialization status
} WhiteboxDESContext;

// ==================== Whitebox AES Functions ====================

/**
 * @brief Initialize whitebox AES library
 * @return True if successful, false on error
 */
bool whitebox_aes_init();

/**
 * @brief Clean up whitebox AES library
 */
void whitebox_aes_cleanup();

/**
 * @brief Create whitebox AES context with embedded key
 * @param key Encryption key (16 bytes for AES-128)
 * @param key_size Size of key (must be 16)
 * @return Pointer to WhiteboxAESContext or NULL on error
 *
 * This function generates lookup tables with the key embedded.
 * After this, the key is not stored separately - it's part of the tables.
 */
WhiteboxAESContext *whitebox_aes_create_context(const uint8_t* key, size_t key_size);

/**
 * @brief Destroy whitebox AES context
 * @param ctx Whitebox AES context to destroy
 */
void whitebox_aes_destroy_context(WhiteboxAESContext* ctx);

/**
 * @brief Encrypt single block using whitebox AES
 * @param ctx Whitebox AES context
 * @param plaintext Input plaintext block (16 bytes)
 * @param ciphertext Output ciphertext block (16 bytes)
 * @return True if successful, false on error
 */
bool whitebox_aes_encrypt_block(const WhiteboxAESContext* ctx,
                                const uint8_t *plaintext,
                                uint8_t *ciphertext);

/**
 * @brief Decrypt single block using whitebox AES
 * @param ctx Whitebox AES context
 * @param ciphertext Input ciphertext block (16 bytes)
 * @param plaintext Output plaintext block (16 bytes)
 * @return True if successful, false on error
 */
bool whitebox_aes_decrypt_block(const WhiteboxAESContext* ctx,
                                const uint8_t *ciphertext,
                                uint8_t *plaintext);

/**
 * @brief Encrypt data using whitebox AES in CBC mode
 * @param ctx Whitebox AES context
 * @param plaintext Input plaintext data
 * @param plaintext_len Length of plaintext
 * @param iv Initialization vector (16 bytes)
 * @param ciphertext Output buffer for ciphertext
 * @param ciphertext_size Size of output buffer
 * @return Number of bytes written to ciphertext, 0 on error
 */
size_t whitebox_aes_encrypt_cbc(const WhiteboxAESContext* ctx,
                                const uint8_t *plaintext, size_t plaintext_len,
                                const uint8_t *iv,
                                uint8_t *ciphertext, size_t ciphertext_size);

/**
 * @brief Decrypt data using whitebox AES in CBC mode
 * @param ctx Whitebox AES context
 * @param ciphertext Input ciphertext data
 * @param ciphertext_len Length of ciphertext
 * @param iv Initialization vector (16 bytes)
 * @param plaintext Output buffer for plaintext
 * @param plaintext_size Size of output buffer
 * @return Number of bytes written to plaintext, 0 on error
 */
size_t whitebox_aes_decrypt_cbc(const WhiteboxAESContext* ctx,
                                const uint8_t *ciphertext, size_t ciphertext_len,
                                const uint8_t *iv,
                                uint8_t *plaintext, size_t plaintext_size);

// ==================== Whitebox DES Functions ====================

/**
 * @brief Initialize whitebox DES library
 * @return True if successful, false on error
 */
bool whitebox_des_init(void);

/**
 * @brief Clean up whitebox DES library
 */
void whitebox_des_cleanup(void);

/**
 * @brief Create whitebox DES context with embedded key
 * @param key Encryption key (8 bytes for DES)
 * @param key_size Size of key (must be 8)
 * @return Pointer to WhiteboxDESContext or NULL on error
 *
 * This function generates lookup tables with the key embedded.
 * The key is not stored separately - it's encoded within the tables.
 */
WhiteboxDESContext *whitebox_des_create_context(const uint8_t* key, size_t key_size);

/**
 * @brief Destroy whitebox DES context
 * @param ctx Whitebox DES context to destroy
 */
void whitebox_des_destroy_context(WhiteboxDESContext* ctx);

/**
 * @brief Encrypt single block using whitebox DES
 * @param ctx Whitebox DES context
 * @param plaintext Input plaintext block (8 bytes)
 * @param ciphertext Output ciphertext block (8 bytes)
 * @return True if successful, false on error
 */
bool whitebox_des_encrypt_block(const WhiteboxDESContext* ctx,
                                const uint8_t *plaintext,
                                uint8_t *ciphertext);

/**
 * @brief Decrypt single block using whitebox DES
 * @param ctx Whitebox DES context
 * @param ciphertext Input ciphertext block (8 bytes)
 * @param plaintext Output plaintext block (8 bytes)
 * @return True if successful, false on error
 */
bool whitebox_des_decrypt_block(const WhiteboxDESContext* ctx,
                                const uint8_t *ciphertext,
                                uint8_t *plaintext);

/**
 * @brief Encrypt data using whitebox DES in CBC mode
 * @param ctx Whitebox DES context
 * @param plaintext Input plaintext data
 * @param plaintext_len Length of plaintext
 * @param iv Initialization vector (8 bytes)
 * @param ciphertext Output buffer for ciphertext
 * @param ciphertext_size Size of output buffer
 * @return Number of bytes written to ciphertext, 0 on error
 */
size_t whitebox_des_encrypt_cbc(const WhiteboxDESContext* ctx,
                                const uint8_t *plaintext, size_t plaintext_len,
                                const uint8_t *iv,
                                uint8_t *ciphertext, size_t ciphertext_size);

/**
 * @brief Decrypt data using whitebox DES in CBC mode
 * @param ctx Whitebox DES context
 * @param ciphertext Input ciphertext data
 * @param ciphertext_len Length of ciphertext
 * @param iv Initialization vector (8 bytes)
 * @param plaintext Output buffer for plaintext
 * @param plaintext_size Size of output buffer
 * @return Number of bytes written to plaintext, 0 on error
 */
size_t whitebox_des_decrypt_cbc(const WhiteboxDESContext* ctx,
                                const uint8_t *ciphertext, size_t ciphertext_len,
                                const uint8_t *iv,
                                uint8_t *plaintext, size_t plaintext_size);

/**
 * @brief Verify whitebox DES implementation
 * @return True if implementation is correct, false on error
 */
bool whitebox_des_self_test(void);

// ==================== Multi-Layer Encryption ====================

/**
 * @brief Encryption layer enumeration
 */
typedef enum {
  LAYER_WHITEBOX_AES = 0x01,    ///< Whitebox AES layer
  LAYER_STANDARD_AES = 0x02,    ///< Standard AES-256 layer
  LAYER_BASE64 = 0x04,          ///< Base64 encoding layer
  LAYER_WHITEBOX_DES = 0x08,    ///< Whitebox DES layer (additional)
  LAYER_XOR_OBFUSCATION = 0x10, ///< XOR obfuscation layer
  LAYER_ALL = 0x0F,             ///< All primary layers (AES+DES)
  LAYER_MAXIMUM = 0x1F          ///< All layers including obfuscation
} EncryptionLayer;

/**
 * @brief Multi-layer encryption context
 */
typedef struct {
  WhiteboxAESContext *whitebox_aes_ctx;  ///< Whitebox AES context
  WhiteboxDESContext *whitebox_des_ctx;  ///< Whitebox DES context
  void *standard_aes_ctx;                 ///< Standard AES context (from crypto.h)
  uint32_t active_layers;                 ///< Active encryption layers (bitfield)
  uint8_t master_key[32];                 ///< Master key for standard AES
  uint8_t xor_key[32];                    ///< XOR obfuscation key
  bool is_initialized;                    ///< Initialization status
} MultiLayerContext;

/**
 * @brief Create multi-layer encryption context
 * @param whitebox_key Key for whitebox AES (16 bytes)
 * @param standard_key Key for standard AES (32 bytes)
 * @param layers Active encryption layers (bitfield)
 * @return Pointer to MultiLayerContext or NULL on error
 */
MultiLayerContext *multi_layer_create_context(const uint8_t* whitebox_key,
    const uint8_t *standard_key,
    uint32_t layers);

/**
 * @brief Destroy multi-layer encryption context
 * @param ctx Multi-layer context to destroy
 */
void multi_layer_destroy_context(MultiLayerContext* ctx);

/**
 * @brief Encrypt data with multiple layers
 * @param ctx Multi-layer context
 * @param plaintext Input plaintext data
 * @param plaintext_len Length of plaintext
 * @param ciphertext Output buffer for ciphertext
 * @param ciphertext_size Size of output buffer
 * @return Number of bytes written to ciphertext, 0 on error
 *
 * Encryption order: Whitebox AES → Standard AES → Base64
 */
size_t multi_layer_encrypt(const MultiLayerContext* ctx,
                           const uint8_t *plaintext, size_t plaintext_len,
                           uint8_t *ciphertext, size_t ciphertext_size);

/**
 * @brief Decrypt data with multiple layers
 * @param ctx Multi-layer context
 * @param ciphertext Input ciphertext data
 * @param ciphertext_len Length of ciphertext
 * @param plaintext Output buffer for plaintext
 * @param plaintext_size Size of output buffer
 * @return Number of bytes written to plaintext, 0 on error
 *
 * Decryption order: Base64 → Standard AES → Whitebox AES
 */
size_t multi_layer_decrypt(const MultiLayerContext* ctx,
                           const uint8_t *ciphertext, size_t ciphertext_len,
                           uint8_t *plaintext, size_t plaintext_size);

// ==================== File Encryption ====================

/**
 * @brief Encrypt file with multi-layer encryption
 * @param ctx Multi-layer context
 * @param input_path Path to input file
 * @param output_path Path to output encrypted file
 * @return True if successful, false on error
 */
bool multi_layer_encrypt_file(const MultiLayerContext* ctx,
                              const char *input_path,
                              const char *output_path);

/**
 * @brief Decrypt file with multi-layer encryption
 * @param ctx Multi-layer context
 * @param input_path Path to input encrypted file
 * @param output_path Path to output decrypted file
 * @return True if successful, false on error
 */
bool multi_layer_decrypt_file(const MultiLayerContext* ctx,
                              const char *input_path,
                              const char *output_path);

// ==================== Utility Functions ====================

/**
 * @brief Get estimated output size for multi-layer encryption
 * @param input_size Size of input data
 * @param layers Active encryption layers
 * @return Estimated output size in bytes
 */
size_t multi_layer_get_encrypted_size(size_t input_size, uint32_t layers);

/**
 * @brief Verify whitebox AES implementation
 * @return True if implementation is correct, false on error
 *
 * Runs self-tests to verify whitebox AES correctness
 */
bool whitebox_aes_self_test();

#ifdef __cplusplus
}

#endif

#endif // STORAGE_ENCRYPTION_H
