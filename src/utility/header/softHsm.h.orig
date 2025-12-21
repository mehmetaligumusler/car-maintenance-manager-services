/**
 * @file softHsm.h
 * @brief SoftHSM PKCS#11 Integration Module
 *
 * This module provides integration with SoftHSM for secure key storage
 * and cryptographic operations using the PKCS#11 standard interface.
 *
 * Features:
 * - PKCS#11 session management
 * - Key generation and storage in HSM
 * - Cryptographic operations (encrypt, decrypt, sign, verify)
 * - Key import/export capabilities
 * - Slot and token management
 *
 * Implements requirement PG.3.4: SoftHSM PKCS#11 Integration
 *
 * @note This is an educational implementation demonstrating PKCS#11 concepts.
 *       For production, link against the actual PKCS#11 library.
 */

#ifndef SOFT_HSM_H
#define SOFT_HSM_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ============================================================================
 * PKCS#11 CONSTANTS (Based on OASIS PKCS#11 v2.40)
 * ============================================================================ */

/// Maximum label length for tokens and keys
#define HSM_MAX_LABEL_LEN 32

/// Maximum PIN length
#define HSM_MAX_PIN_LEN 64

/// Maximum key ID length
#define HSM_MAX_KEY_ID_LEN 32

/// Maximum number of slots
#define HSM_MAX_SLOTS 8

/// Maximum number of objects per session
#define HSM_MAX_OBJECTS 64

/// AES key sizes
#define HSM_AES_128_KEY_SIZE 16
#define HSM_AES_256_KEY_SIZE 32

/// RSA key sizes
#define HSM_RSA_2048_KEY_SIZE 256
#define HSM_RSA_4096_KEY_SIZE 512

/// Maximum mechanism info
#define HSM_MAX_MECHANISMS 32

/* ============================================================================
 * PKCS#11 RETURN VALUES (CK_RV)
 * ============================================================================ */

typedef uint32_t HSM_RV;

#define HSM_OK                          0x00000000
#define HSM_CANCEL                      0x00000001
#define HSM_HOST_MEMORY                 0x00000002
#define HSM_SLOT_ID_INVALID             0x00000003
#define HSM_GENERAL_ERROR               0x00000005
#define HSM_FUNCTION_FAILED             0x00000006
#define HSM_ARGUMENTS_BAD               0x00000007
#define HSM_ATTRIBUTE_READ_ONLY         0x00000010
#define HSM_ATTRIBUTE_TYPE_INVALID      0x00000012
#define HSM_ATTRIBUTE_VALUE_INVALID     0x00000013
#define HSM_DATA_INVALID                0x00000020
#define HSM_DATA_LEN_RANGE              0x00000021
#define HSM_DEVICE_ERROR                0x00000030
#define HSM_DEVICE_MEMORY               0x00000031
#define HSM_DEVICE_REMOVED              0x00000032
#define HSM_ENCRYPTED_DATA_INVALID      0x00000040
#define HSM_ENCRYPTED_DATA_LEN_RANGE    0x00000041
#define HSM_KEY_HANDLE_INVALID          0x00000060
#define HSM_KEY_SIZE_RANGE              0x00000062
#define HSM_KEY_TYPE_INCONSISTENT       0x00000063
#define HSM_KEY_FUNCTION_NOT_PERMITTED  0x00000068
#define HSM_MECHANISM_INVALID           0x00000070
#define HSM_MECHANISM_PARAM_INVALID     0x00000071
#define HSM_OBJECT_HANDLE_INVALID       0x00000082
#define HSM_OPERATION_ACTIVE            0x00000090
#define HSM_OPERATION_NOT_INITIALIZED   0x00000091
#define HSM_PIN_INCORRECT               0x000000A0
#define HSM_PIN_INVALID                 0x000000A1
#define HSM_PIN_LEN_RANGE               0x000000A2
#define HSM_PIN_EXPIRED                 0x000000A3
#define HSM_PIN_LOCKED                  0x000000A4
#define HSM_SESSION_CLOSED              0x000000B0
#define HSM_SESSION_COUNT               0x000000B1
#define HSM_SESSION_HANDLE_INVALID      0x000000B3
#define HSM_SESSION_READ_ONLY           0x000000B5
#define HSM_SESSION_EXISTS              0x000000B6
#define HSM_TOKEN_NOT_PRESENT           0x000000E0
#define HSM_TOKEN_NOT_RECOGNIZED        0x000000E1
#define HSM_TOKEN_WRITE_PROTECTED       0x000000E2
#define HSM_USER_ALREADY_LOGGED_IN      0x00000100
#define HSM_USER_NOT_LOGGED_IN          0x00000101
#define HSM_USER_PIN_NOT_INITIALIZED    0x00000102
#define HSM_USER_TYPE_INVALID           0x00000103
#define HSM_WRAPPED_KEY_INVALID         0x00000110
#define HSM_CRYPTOKI_NOT_INITIALIZED    0x00000190
#define HSM_CRYPTOKI_ALREADY_INITIALIZED 0x00000191

/* ============================================================================
 * PKCS#11 OBJECT TYPES
 * ============================================================================ */

typedef uint32_t HSM_OBJECT_CLASS;

#define HSM_OBJ_DATA            0x00000000
#define HSM_OBJ_CERTIFICATE     0x00000001
#define HSM_OBJ_PUBLIC_KEY      0x00000002
#define HSM_OBJ_PRIVATE_KEY     0x00000003
#define HSM_OBJ_SECRET_KEY      0x00000004
#define HSM_OBJ_HW_FEATURE      0x00000005
#define HSM_OBJ_DOMAIN_PARAMS   0x00000006
#define HSM_OBJ_MECHANISM       0x00000007

/* ============================================================================
 * KEY TYPES
 * ============================================================================ */

typedef uint32_t HSM_KEY_TYPE;

#define HSM_KEY_RSA             0x00000000
#define HSM_KEY_DSA             0x00000001
#define HSM_KEY_DH              0x00000002
#define HSM_KEY_ECDSA           0x00000003
#define HSM_KEY_EC              0x00000003
#define HSM_KEY_AES             0x0000001F
#define HSM_KEY_DES3            0x00000015
#define HSM_KEY_GENERIC_SECRET  0x00000010

/* ============================================================================
 * MECHANISM TYPES
 * ============================================================================ */

typedef uint32_t HSM_MECHANISM_TYPE;

#define HSM_MECH_RSA_PKCS_KEY_PAIR_GEN    0x00000000
#define HSM_MECH_RSA_PKCS                  0x00000001
#define HSM_MECH_RSA_PKCS_OAEP            0x00000009
#define HSM_MECH_SHA256_RSA_PKCS          0x00000040
#define HSM_MECH_SHA384_RSA_PKCS          0x00000041
#define HSM_MECH_SHA512_RSA_PKCS          0x00000042
#define HSM_MECH_AES_KEY_GEN              0x00001080
#define HSM_MECH_AES_ECB                  0x00001081
#define HSM_MECH_AES_CBC                  0x00001082
#define HSM_MECH_AES_CBC_PAD              0x00001085
#define HSM_MECH_AES_GCM                  0x00001087
#define HSM_MECH_AES_KEY_WRAP             0x00002109
#define HSM_MECH_SHA256                   0x00000250
#define HSM_MECH_SHA256_HMAC              0x00000251
#define HSM_MECH_SHA384                   0x00000260
#define HSM_MECH_SHA512                   0x00000270
#define HSM_MECH_ECDSA_KEY_PAIR_GEN       0x00001040
#define HSM_MECH_ECDSA                    0x00001041
#define HSM_MECH_ECDSA_SHA256             0x00001044

/* ============================================================================
 * SESSION FLAGS
 * ============================================================================ */

typedef uint32_t HSM_FLAGS;

#define HSM_SESSION_RW_SESSION   0x00000002
#define HSM_SESSION_SERIAL       0x00000004

/* ============================================================================
 * USER TYPES
 * ============================================================================ */

typedef uint32_t HSM_USER_TYPE;

#define HSM_USER_SO     0  // Security Officer
#define HSM_USER_USER   1  // Normal User
#define HSM_USER_CONTEXT_SPECIFIC 2

/* ============================================================================
 * HANDLES AND TYPES
 * ============================================================================ */

typedef uint32_t HSM_SLOT_ID;
typedef uint32_t HSM_SESSION_HANDLE;
typedef uint32_t HSM_OBJECT_HANDLE;

#define HSM_INVALID_HANDLE 0

/* ============================================================================
 * DATA STRUCTURES
 * ============================================================================ */

/**
 * @brief HSM library information
 */
typedef struct {
    uint8_t major;           ///< Major version
    uint8_t minor;           ///< Minor version
    char library_description[64];   ///< Library description
    char manufacturer_id[32];       ///< Manufacturer ID
} HSMInfo;

/**
 * @brief Token information
 */
typedef struct {
    char label[HSM_MAX_LABEL_LEN + 1];           ///< Token label
    char manufacturer_id[32];                     ///< Manufacturer
    char model[16];                               ///< Model name
    char serial_number[16];                       ///< Serial number
    HSM_FLAGS flags;                              ///< Token flags
    uint32_t max_session_count;                   ///< Max sessions
    uint32_t session_count;                       ///< Current sessions
    uint32_t max_rw_session_count;               ///< Max R/W sessions
    uint32_t rw_session_count;                    ///< Current R/W sessions
    uint32_t max_pin_len;                         ///< Max PIN length
    uint32_t min_pin_len;                         ///< Min PIN length
    uint32_t total_public_memory;                 ///< Public memory
    uint32_t free_public_memory;                  ///< Free public memory
    uint32_t total_private_memory;                ///< Private memory
    uint32_t free_private_memory;                 ///< Free private memory
    uint8_t hardware_version_major;              ///< HW version major
    uint8_t hardware_version_minor;              ///< HW version minor
    uint8_t firmware_version_major;              ///< FW version major
    uint8_t firmware_version_minor;              ///< FW version minor
} HSMTokenInfo;

/**
 * @brief Slot information
 */
typedef struct {
    char slot_description[64];     ///< Slot description
    char manufacturer_id[32];      ///< Manufacturer
    HSM_FLAGS flags;               ///< Slot flags
    uint8_t hardware_version_major;
    uint8_t hardware_version_minor;
    uint8_t firmware_version_major;
    uint8_t firmware_version_minor;
    bool token_present;            ///< Token is present
} HSMSlotInfo;

/**
 * @brief Mechanism information
 */
typedef struct {
    HSM_MECHANISM_TYPE mechanism;  ///< Mechanism type
    uint32_t min_key_size;         ///< Minimum key size
    uint32_t max_key_size;         ///< Maximum key size
    HSM_FLAGS flags;               ///< Mechanism flags
} HSMMechanismInfo;

/**
 * @brief Session information
 */
typedef struct {
    HSM_SLOT_ID slot_id;           ///< Slot ID
    HSM_FLAGS state;               ///< Session state
    HSM_FLAGS flags;               ///< Session flags
    uint32_t device_error;         ///< Device error code
} HSMSessionInfo;

/**
 * @brief Key attributes
 */
typedef struct {
    HSM_OBJECT_CLASS obj_class;    ///< Object class
    HSM_KEY_TYPE key_type;         ///< Key type
    char label[HSM_MAX_LABEL_LEN + 1];  ///< Key label
    uint8_t id[HSM_MAX_KEY_ID_LEN];     ///< Key ID
    size_t id_len;                      ///< Key ID length
    uint32_t key_size_bits;        ///< Key size in bits
    bool token;                    ///< Stored on token
    bool private_obj;              ///< Private object
    bool sensitive;                ///< Sensitive key
    bool extractable;              ///< Can be extracted
    bool encrypt;                  ///< Can encrypt
    bool decrypt;                  ///< Can decrypt
    bool sign;                     ///< Can sign
    bool verify;                   ///< Can verify
    bool wrap;                     ///< Can wrap keys
    bool unwrap;                   ///< Can unwrap keys
    bool derive;                   ///< Can derive keys
} HSMKeyAttributes;

/**
 * @brief AES-GCM parameters
 */
typedef struct {
    uint8_t* iv;                   ///< Initialization vector
    size_t iv_len;                 ///< IV length
    uint8_t* aad;                  ///< Additional authenticated data
    size_t aad_len;                ///< AAD length
    size_t tag_bits;               ///< Tag length in bits
} HSMAesGcmParams;

/**
 * @brief RSA-OAEP parameters
 */
typedef struct {
    HSM_MECHANISM_TYPE hash_alg;   ///< Hash algorithm
    HSM_MECHANISM_TYPE mgf;        ///< Mask generation function
    uint8_t* source;               ///< Source data
    size_t source_len;             ///< Source data length
} HSMRsaOaepParams;

/**
 * @brief HSM context (main handle)
 */
typedef struct {
    bool initialized;              ///< Library initialized
    HSM_SLOT_ID active_slot;       ///< Currently active slot
    HSM_SESSION_HANDLE active_session;  ///< Active session
    bool logged_in;                ///< User logged in
    HSM_USER_TYPE user_type;       ///< Logged in user type
    char library_path[256];        ///< Path to PKCS#11 library
    void* library_handle;          ///< Loaded library handle
} HSMContext;

/* ============================================================================
 * INITIALIZATION AND CLEANUP
 * ============================================================================ */

/**
 * @brief Initialize the HSM module
 * @param ctx HSM context to initialize
 * @param library_path Path to PKCS#11 library (NULL for SoftHSM default)
 * @return HSM_OK on success, error code otherwise
 */
HSM_RV hsm_init(HSMContext* ctx, const char* library_path);

/**
 * @brief Finalize the HSM module
 * @param ctx HSM context
 * @return HSM_OK on success, error code otherwise
 */
HSM_RV hsm_finalize(HSMContext* ctx);

/**
 * @brief Get HSM library information
 * @param ctx HSM context
 * @param info Output info structure
 * @return HSM_OK on success, error code otherwise
 */
HSM_RV hsm_get_info(const HSMContext* ctx, HSMInfo* info);

/* ============================================================================
 * SLOT AND TOKEN MANAGEMENT
 * ============================================================================ */

/**
 * @brief Get list of available slots
 * @param ctx HSM context
 * @param slots Output array of slot IDs
 * @param count In: array size, Out: number of slots
 * @param token_present Only list slots with tokens present
 * @return HSM_OK on success, error code otherwise
 */
HSM_RV hsm_get_slot_list(const HSMContext* ctx, HSM_SLOT_ID* slots, 
                         uint32_t* count, bool token_present);

/**
 * @brief Get slot information
 * @param ctx HSM context
 * @param slot_id Slot ID
 * @param info Output slot info
 * @return HSM_OK on success, error code otherwise
 */
HSM_RV hsm_get_slot_info(const HSMContext* ctx, HSM_SLOT_ID slot_id, 
                         HSMSlotInfo* info);

/**
 * @brief Get token information
 * @param ctx HSM context
 * @param slot_id Slot ID
 * @param info Output token info
 * @return HSM_OK on success, error code otherwise
 */
HSM_RV hsm_get_token_info(const HSMContext* ctx, HSM_SLOT_ID slot_id,
                          HSMTokenInfo* info);

/**
 * @brief Initialize a token
 * @param ctx HSM context
 * @param slot_id Slot ID
 * @param so_pin Security Officer PIN
 * @param so_pin_len PIN length
 * @param label Token label (32 bytes, space-padded)
 * @return HSM_OK on success, error code otherwise
 */
HSM_RV hsm_init_token(HSMContext* ctx, HSM_SLOT_ID slot_id,
                      const char* so_pin, size_t so_pin_len,
                      const char* label);

/**
 * @brief Initialize user PIN
 * @param ctx HSM context (must be logged in as SO)
 * @param user_pin New user PIN
 * @param user_pin_len PIN length
 * @return HSM_OK on success, error code otherwise
 */
HSM_RV hsm_init_pin(HSMContext* ctx, const char* user_pin, size_t user_pin_len);

/**
 * @brief Set/Change PIN
 * @param ctx HSM context
 * @param old_pin Old PIN
 * @param old_pin_len Old PIN length
 * @param new_pin New PIN
 * @param new_pin_len New PIN length
 * @return HSM_OK on success, error code otherwise
 */
HSM_RV hsm_set_pin(HSMContext* ctx, const char* old_pin, size_t old_pin_len,
                   const char* new_pin, size_t new_pin_len);

/* ============================================================================
 * SESSION MANAGEMENT
 * ============================================================================ */

/**
 * @brief Open a session
 * @param ctx HSM context
 * @param slot_id Slot ID
 * @param flags Session flags (HSM_SESSION_RW_SESSION for R/W)
 * @param session Output session handle
 * @return HSM_OK on success, error code otherwise
 */
HSM_RV hsm_open_session(HSMContext* ctx, HSM_SLOT_ID slot_id,
                        HSM_FLAGS flags, HSM_SESSION_HANDLE* session);

/**
 * @brief Close a session
 * @param ctx HSM context
 * @param session Session handle
 * @return HSM_OK on success, error code otherwise
 */
HSM_RV hsm_close_session(HSMContext* ctx, HSM_SESSION_HANDLE session);

/**
 * @brief Close all sessions on a slot
 * @param ctx HSM context
 * @param slot_id Slot ID
 * @return HSM_OK on success, error code otherwise
 */
HSM_RV hsm_close_all_sessions(HSMContext* ctx, HSM_SLOT_ID slot_id);

/**
 * @brief Get session information
 * @param ctx HSM context
 * @param session Session handle
 * @param info Output session info
 * @return HSM_OK on success, error code otherwise
 */
HSM_RV hsm_get_session_info(const HSMContext* ctx, HSM_SESSION_HANDLE session,
                            HSMSessionInfo* info);

/**
 * @brief Login to the token
 * @param ctx HSM context
 * @param session Session handle
 * @param user_type User type (HSM_USER_USER or HSM_USER_SO)
 * @param pin User PIN
 * @param pin_len PIN length
 * @return HSM_OK on success, error code otherwise
 */
HSM_RV hsm_login(HSMContext* ctx, HSM_SESSION_HANDLE session,
                 HSM_USER_TYPE user_type, const char* pin, size_t pin_len);

/**
 * @brief Logout from the token
 * @param ctx HSM context
 * @param session Session handle
 * @return HSM_OK on success, error code otherwise
 */
HSM_RV hsm_logout(HSMContext* ctx, HSM_SESSION_HANDLE session);

/* ============================================================================
 * KEY MANAGEMENT
 * ============================================================================ */

/**
 * @brief Generate an AES key
 * @param ctx HSM context
 * @param session Session handle
 * @param attrs Key attributes
 * @param key Output key handle
 * @return HSM_OK on success, error code otherwise
 */
HSM_RV hsm_generate_aes_key(HSMContext* ctx, HSM_SESSION_HANDLE session,
                            const HSMKeyAttributes* attrs, HSM_OBJECT_HANDLE* key);

/**
 * @brief Generate an RSA key pair
 * @param ctx HSM context
 * @param session Session handle
 * @param attrs Key attributes (modulus bits in key_size_bits)
 * @param public_key Output public key handle
 * @param private_key Output private key handle
 * @return HSM_OK on success, error code otherwise
 */
HSM_RV hsm_generate_rsa_keypair(HSMContext* ctx, HSM_SESSION_HANDLE session,
                                 const HSMKeyAttributes* attrs,
                                 HSM_OBJECT_HANDLE* public_key,
                                 HSM_OBJECT_HANDLE* private_key);

/**
 * @brief Generate an EC key pair
 * @param ctx HSM context
 * @param session Session handle
 * @param attrs Key attributes
 * @param curve_oid OID of the curve (e.g., secp256r1)
 * @param oid_len OID length
 * @param public_key Output public key handle
 * @param private_key Output private key handle
 * @return HSM_OK on success, error code otherwise
 */
HSM_RV hsm_generate_ec_keypair(HSMContext* ctx, HSM_SESSION_HANDLE session,
                                const HSMKeyAttributes* attrs,
                                const uint8_t* curve_oid, size_t oid_len,
                                HSM_OBJECT_HANDLE* public_key,
                                HSM_OBJECT_HANDLE* private_key);

/**
 * @brief Find objects by attributes
 * @param ctx HSM context
 * @param session Session handle
 * @param attrs Search attributes
 * @param objects Output object handles
 * @param max_objects Maximum number of objects to return
 * @param found_count Number of objects found
 * @return HSM_OK on success, error code otherwise
 */
HSM_RV hsm_find_objects(HSMContext* ctx, HSM_SESSION_HANDLE session,
                        const HSMKeyAttributes* attrs,
                        HSM_OBJECT_HANDLE* objects, uint32_t max_objects,
                        uint32_t* found_count);

/**
 * @brief Get object attributes
 * @param ctx HSM context
 * @param session Session handle
 * @param object Object handle
 * @param attrs Output attributes
 * @return HSM_OK on success, error code otherwise
 */
HSM_RV hsm_get_object_attrs(HSMContext* ctx, HSM_SESSION_HANDLE session,
                            HSM_OBJECT_HANDLE object, HSMKeyAttributes* attrs);

/**
 * @brief Destroy an object
 * @param ctx HSM context
 * @param session Session handle
 * @param object Object handle
 * @return HSM_OK on success, error code otherwise
 */
HSM_RV hsm_destroy_object(HSMContext* ctx, HSM_SESSION_HANDLE session,
                          HSM_OBJECT_HANDLE object);

/**
 * @brief Import a secret key
 * @param ctx HSM context
 * @param session Session handle
 * @param attrs Key attributes
 * @param key_data Key material
 * @param key_len Key length
 * @param key Output key handle
 * @return HSM_OK on success, error code otherwise
 */
HSM_RV hsm_import_secret_key(HSMContext* ctx, HSM_SESSION_HANDLE session,
                             const HSMKeyAttributes* attrs,
                             const uint8_t* key_data, size_t key_len,
                             HSM_OBJECT_HANDLE* key);

/* ============================================================================
 * ENCRYPTION/DECRYPTION
 * ============================================================================ */

/**
 * @brief Encrypt data using AES-GCM
 * @param ctx HSM context
 * @param session Session handle
 * @param key Key handle
 * @param params GCM parameters
 * @param plaintext Input data
 * @param pt_len Plaintext length
 * @param ciphertext Output buffer
 * @param ct_len In: buffer size, Out: ciphertext length
 * @param tag Output authentication tag
 * @param tag_len Tag length
 * @return HSM_OK on success, error code otherwise
 */
HSM_RV hsm_encrypt_aes_gcm(HSMContext* ctx, HSM_SESSION_HANDLE session,
                           HSM_OBJECT_HANDLE key, const HSMAesGcmParams* params,
                           const uint8_t* plaintext, size_t pt_len,
                           uint8_t* ciphertext, size_t* ct_len,
                           uint8_t* tag, size_t tag_len);

/**
 * @brief Decrypt data using AES-GCM
 * @param ctx HSM context
 * @param session Session handle
 * @param key Key handle
 * @param params GCM parameters
 * @param ciphertext Input data
 * @param ct_len Ciphertext length
 * @param tag Authentication tag
 * @param tag_len Tag length
 * @param plaintext Output buffer
 * @param pt_len In: buffer size, Out: plaintext length
 * @return HSM_OK on success, error code otherwise
 */
HSM_RV hsm_decrypt_aes_gcm(HSMContext* ctx, HSM_SESSION_HANDLE session,
                           HSM_OBJECT_HANDLE key, const HSMAesGcmParams* params,
                           const uint8_t* ciphertext, size_t ct_len,
                           const uint8_t* tag, size_t tag_len,
                           uint8_t* plaintext, size_t* pt_len);

/**
 * @brief Encrypt data using RSA-OAEP
 * @param ctx HSM context
 * @param session Session handle
 * @param key Public key handle
 * @param params OAEP parameters
 * @param plaintext Input data
 * @param pt_len Plaintext length
 * @param ciphertext Output buffer
 * @param ct_len In: buffer size, Out: ciphertext length
 * @return HSM_OK on success, error code otherwise
 */
HSM_RV hsm_encrypt_rsa_oaep(HSMContext* ctx, HSM_SESSION_HANDLE session,
                            HSM_OBJECT_HANDLE key, const HSMRsaOaepParams* params,
                            const uint8_t* plaintext, size_t pt_len,
                            uint8_t* ciphertext, size_t* ct_len);

/**
 * @brief Decrypt data using RSA-OAEP
 * @param ctx HSM context
 * @param session Session handle
 * @param key Private key handle
 * @param params OAEP parameters
 * @param ciphertext Input data
 * @param ct_len Ciphertext length
 * @param plaintext Output buffer
 * @param pt_len In: buffer size, Out: plaintext length
 * @return HSM_OK on success, error code otherwise
 */
HSM_RV hsm_decrypt_rsa_oaep(HSMContext* ctx, HSM_SESSION_HANDLE session,
                            HSM_OBJECT_HANDLE key, const HSMRsaOaepParams* params,
                            const uint8_t* ciphertext, size_t ct_len,
                            uint8_t* plaintext, size_t* pt_len);

/* ============================================================================
 * SIGNING/VERIFICATION
 * ============================================================================ */

/**
 * @brief Sign data using RSA-PKCS#1 v1.5 with SHA-256
 * @param ctx HSM context
 * @param session Session handle
 * @param key Private key handle
 * @param data Data to sign
 * @param data_len Data length
 * @param signature Output signature
 * @param sig_len In: buffer size, Out: signature length
 * @return HSM_OK on success, error code otherwise
 */
HSM_RV hsm_sign_rsa_sha256(HSMContext* ctx, HSM_SESSION_HANDLE session,
                           HSM_OBJECT_HANDLE key,
                           const uint8_t* data, size_t data_len,
                           uint8_t* signature, size_t* sig_len);

/**
 * @brief Verify RSA-PKCS#1 v1.5 with SHA-256 signature
 * @param ctx HSM context
 * @param session Session handle
 * @param key Public key handle
 * @param data Original data
 * @param data_len Data length
 * @param signature Signature to verify
 * @param sig_len Signature length
 * @return HSM_OK if signature is valid, error code otherwise
 */
HSM_RV hsm_verify_rsa_sha256(HSMContext* ctx, HSM_SESSION_HANDLE session,
                             HSM_OBJECT_HANDLE key,
                             const uint8_t* data, size_t data_len,
                             const uint8_t* signature, size_t sig_len);

/**
 * @brief Sign data using ECDSA with SHA-256
 * @param ctx HSM context
 * @param session Session handle
 * @param key Private key handle
 * @param data Data to sign
 * @param data_len Data length
 * @param signature Output signature
 * @param sig_len In: buffer size, Out: signature length
 * @return HSM_OK on success, error code otherwise
 */
HSM_RV hsm_sign_ecdsa_sha256(HSMContext* ctx, HSM_SESSION_HANDLE session,
                             HSM_OBJECT_HANDLE key,
                             const uint8_t* data, size_t data_len,
                             uint8_t* signature, size_t* sig_len);

/**
 * @brief Verify ECDSA with SHA-256 signature
 * @param ctx HSM context
 * @param session Session handle
 * @param key Public key handle
 * @param data Original data
 * @param data_len Data length
 * @param signature Signature to verify
 * @param sig_len Signature length
 * @return HSM_OK if signature is valid, error code otherwise
 */
HSM_RV hsm_verify_ecdsa_sha256(HSMContext* ctx, HSM_SESSION_HANDLE session,
                               HSM_OBJECT_HANDLE key,
                               const uint8_t* data, size_t data_len,
                               const uint8_t* signature, size_t sig_len);

/* ============================================================================
 * DIGEST/HASHING
 * ============================================================================ */

/**
 * @brief Compute SHA-256 hash
 * @param ctx HSM context
 * @param session Session handle
 * @param data Input data
 * @param data_len Data length
 * @param digest Output hash (32 bytes)
 * @return HSM_OK on success, error code otherwise
 */
HSM_RV hsm_digest_sha256(HSMContext* ctx, HSM_SESSION_HANDLE session,
                         const uint8_t* data, size_t data_len,
                         uint8_t* digest);

/**
 * @brief Compute HMAC-SHA256
 * @param ctx HSM context
 * @param session Session handle
 * @param key Key handle
 * @param data Input data
 * @param data_len Data length
 * @param hmac Output HMAC (32 bytes)
 * @return HSM_OK on success, error code otherwise
 */
HSM_RV hsm_hmac_sha256(HSMContext* ctx, HSM_SESSION_HANDLE session,
                       HSM_OBJECT_HANDLE key,
                       const uint8_t* data, size_t data_len,
                       uint8_t* hmac);

/* ============================================================================
 * KEY WRAPPING
 * ============================================================================ */

/**
 * @brief Wrap (export) a key
 * @param ctx HSM context
 * @param session Session handle
 * @param wrapping_key Wrapping key handle
 * @param key_to_wrap Key to wrap
 * @param mechanism Wrapping mechanism
 * @param wrapped_key Output wrapped key
 * @param wrapped_len In: buffer size, Out: wrapped key length
 * @return HSM_OK on success, error code otherwise
 */
HSM_RV hsm_wrap_key(HSMContext* ctx, HSM_SESSION_HANDLE session,
                    HSM_OBJECT_HANDLE wrapping_key, HSM_OBJECT_HANDLE key_to_wrap,
                    HSM_MECHANISM_TYPE mechanism,
                    uint8_t* wrapped_key, size_t* wrapped_len);

/**
 * @brief Unwrap (import) a wrapped key
 * @param ctx HSM context
 * @param session Session handle
 * @param unwrapping_key Unwrapping key handle
 * @param wrapped_key Wrapped key data
 * @param wrapped_len Wrapped key length
 * @param mechanism Unwrapping mechanism
 * @param attrs Attributes for unwrapped key
 * @param key Output key handle
 * @return HSM_OK on success, error code otherwise
 */
HSM_RV hsm_unwrap_key(HSMContext* ctx, HSM_SESSION_HANDLE session,
                      HSM_OBJECT_HANDLE unwrapping_key,
                      const uint8_t* wrapped_key, size_t wrapped_len,
                      HSM_MECHANISM_TYPE mechanism,
                      const HSMKeyAttributes* attrs,
                      HSM_OBJECT_HANDLE* key);

/* ============================================================================
 * RANDOM NUMBER GENERATION
 * ============================================================================ */

/**
 * @brief Generate random bytes from HSM
 * @param ctx HSM context
 * @param session Session handle
 * @param buffer Output buffer
 * @param len Number of bytes to generate
 * @return HSM_OK on success, error code otherwise
 */
HSM_RV hsm_generate_random(HSMContext* ctx, HSM_SESSION_HANDLE session,
                           uint8_t* buffer, size_t len);

/* ============================================================================
 * UTILITY FUNCTIONS
 * ============================================================================ */

/**
 * @brief Get error message for return value
 * @param rv Return value
 * @return Human-readable error message
 */
const char* hsm_error_string(HSM_RV rv);

/**
 * @brief Get mechanism name
 * @param mechanism Mechanism type
 * @return Mechanism name string
 */
const char* hsm_mechanism_name(HSM_MECHANISM_TYPE mechanism);

/**
 * @brief Get key type name
 * @param key_type Key type
 * @return Key type name string
 */
const char* hsm_key_type_name(HSM_KEY_TYPE key_type);

/**
 * @brief Create default key attributes
 * @param attrs Attributes structure to initialize
 */
void hsm_default_key_attrs(HSMKeyAttributes* attrs);

/**
 * @brief Run HSM module self-tests
 * @param ctx HSM context
 * @return HSM_OK if all tests pass, error code otherwise
 */
HSM_RV hsm_self_test(HSMContext* ctx);

#ifdef __cplusplus
}
#endif

#endif // SOFT_HSM_H
