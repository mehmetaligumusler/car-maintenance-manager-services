/**
 * @file transport_security.h
 * @brief Transport Security - İletimde Veri Güvenliği
 * 
 * Bu modül, ağ üzerinden veya IPC ile veri iletiminde güvenlik sağlar:
 * - Session key management (oturum anahtarı yönetimi)
 * - HMAC-SHA256 message authentication
 * - Digital signature verification
 * - Message integrity checking
 * - Replay attack prevention
 * 
 * Güvenlik Standartları:
 * - NIST SP 800-38D (AES-GCM)
 * - NIST FIPS 198-1 (HMAC)
 * - RFC 2104 (HMAC)
 * - RFC 5869 (HKDF - Key Derivation)
 * 
 * @author Kişi-3 (Veri Güvenliği - İletimde + Depolamada)
 * @date 29 Ekim 2025
 * @version 1.0
 */

#ifndef TRANSPORT_SECURITY_H
#define TRANSPORT_SECURITY_H

#include <string>
#include <cstdint>
#include <ctime>
#include <vector>

// Platform-specific crypto headers
#ifdef _WIN32
#include <windows.h>
#include <wincrypt.h>
#pragma comment(lib, "advapi32.lib")
#pragma comment(lib, "crypt32.lib")
#else
#include <openssl/hmac.h>
#include <openssl/sha.h>
#include <openssl/evp.h>
#endif

// Constants
#define SESSION_KEY_SIZE 32        // 256-bit AES key
#define HMAC_KEY_SIZE 32           // 256-bit HMAC key
#define HMAC_OUTPUT_SIZE 32        // SHA-256 output
#define NONCE_SIZE 16              // 128-bit nonce for replay protection
#define MAX_MESSAGE_SIZE 65536     // 64 KB max message

/**
 * @struct SessionKey
 * @brief Oturum anahtarı yapısı
 * 
 * Her oturum için unique key pair.
 * Encryption key ve HMAC key ayrı tutulur (key separation principle).
 */
typedef struct {
    unsigned char encryption_key[SESSION_KEY_SIZE];  ///< AES-256 encryption key
    unsigned char hmac_key[HMAC_KEY_SIZE];           ///< HMAC-SHA256 key
    uint64_t session_id;                             ///< Unique session identifier
    time_t created_at;                               ///< Key creation timestamp
    time_t expires_at;                               ///< Key expiration timestamp
    uint32_t sequence_number;                        ///< Message sequence (replay protection)
} SessionKey;

/**
 * @struct SecureMessage
 * @brief Güvenli mesaj paketi
 * 
 * Mesaj formatı:
 * [Header | Nonce | Encrypted Data | HMAC]
 */
typedef struct {
    uint32_t version;                      ///< Protocol version
    uint32_t message_type;                 ///< Message type identifier
    uint64_t session_id;                   ///< Session ID
    uint32_t sequence_number;              ///< Sequence number (replay protection)
    unsigned char nonce[NONCE_SIZE];       ///< Random nonce
    uint32_t data_length;                  ///< Encrypted data length
    unsigned char* encrypted_data;         ///< Encrypted payload
    unsigned char hmac[HMAC_OUTPUT_SIZE];  ///< Message authentication code
} SecureMessage;

// =============================================================================
// SESSION KEY MANAGEMENT
// =============================================================================

/**
 * @brief Generate a new session key pair
 * 
 * Uses cryptographically secure random number generator (CSPRNG).
 * 
 * @param key Output session key structure
 * @param session_lifetime_seconds Session validity duration
 * @return true if successful, false otherwise
 * 
 * @security Uses Windows CryptGenRandom or /dev/urandom (Linux)
 * @security Key separation: encryption_key != hmac_key
 */
bool generate_session_key(SessionKey* key, uint32_t session_lifetime_seconds);

/**
 * @brief Derive session keys from master secret
 * 
 * Uses HKDF (HMAC-based Key Derivation Function) per RFC 5869.
 * 
 * @param master_secret Master secret (e.g., from password hash)
 * @param master_secret_len Master secret length
 * @param salt Random salt
 * @param salt_len Salt length
 * @param info Context/application info
 * @param info_len Info length
 * @param key Output session key
 * @return true if successful
 * 
 * @security Prevents rainbow table attacks
 */
bool derive_session_key_hkdf(
    const unsigned char* master_secret, size_t master_secret_len,
    const unsigned char* salt, size_t salt_len,
    const unsigned char* info, size_t info_len,
    SessionKey* key
);

/**
 * @brief Validate session key
 * 
 * Checks expiration and sequence number overflow.
 * 
 * @param key Session key to validate
 * @return true if valid, false if expired
 */
bool is_session_key_valid(const SessionKey* key);

/**
 * @brief Rotate session key (refresh before expiration)
 * 
 * @param old_key Current key
 * @param new_key Output new key
 * @return true if successful
 */
bool rotate_session_key(const SessionKey* old_key, SessionKey* new_key);

/**
 * @brief Securely destroy session key
 * 
 * Wipes keys from memory using secure_wipe().
 * 
 * @param key Session key to destroy
 */
void destroy_session_key(SessionKey* key);

// =============================================================================
// HMAC MESSAGE AUTHENTICATION
// =============================================================================

/**
 * @brief Compute HMAC-SHA256
 * 
 * Message authentication code for integrity verification.
 * 
 * @param key HMAC key
 * @param key_len Key length (should be HMAC_KEY_SIZE)
 * @param message Input message
 * @param message_len Message length
 * @param output HMAC output (HMAC_OUTPUT_SIZE bytes)
 * @return true if successful
 * 
 * @example
 * unsigned char hmac[HMAC_OUTPUT_SIZE];
 * compute_hmac_sha256(session_key.hmac_key, HMAC_KEY_SIZE,
 *                     message, msg_len, hmac);
 */
bool compute_hmac_sha256(
    const unsigned char* key, size_t key_len,
    const unsigned char* message, size_t message_len,
    unsigned char* output
);

/**
 * @brief Verify HMAC (constant-time comparison)
 * 
 * Prevents timing attacks by using constant-time comparison.
 * 
 * @param computed_hmac Computed HMAC
 * @param received_hmac Received HMAC (to verify)
 * @return true if HMACs match
 * 
 * @security Timing-safe comparison (prevents timing side-channel)
 */
bool verify_hmac(const unsigned char* computed_hmac, const unsigned char* received_hmac);

// =============================================================================
// SECURE MESSAGE PROTOCOL
// =============================================================================

/**
 * @brief Create secure message
 * 
 * Encrypts data and adds HMAC for authentication.
 * 
 * @param session_key Session key for encryption/HMAC
 * @param message_type Message type identifier
 * @param plaintext Plain text data
 * @param plaintext_len Plaintext length
 * @param secure_msg Output secure message
 * @return true if successful
 * 
 * @security Encrypt-then-MAC (EtM) approach
 * @security Automatic nonce generation
 * @security Sequence number tracking
 */
bool create_secure_message(
    SessionKey* session_key,
    uint32_t message_type,
    const unsigned char* plaintext,
    size_t plaintext_len,
    SecureMessage* secure_msg
);

/**
 * @brief Verify and decrypt secure message
 * 
 * Verifies HMAC first, then decrypts if valid.
 * 
 * @param session_key Session key
 * @param secure_msg Received secure message
 * @param plaintext Output plaintext buffer
 * @param plaintext_len Output plaintext length
 * @return true if valid and decrypted
 * 
 * @security HMAC verification before decryption (prevents padding oracle)
 * @security Replay attack prevention (sequence number check)
 * @security Nonce verification
 */
bool verify_and_decrypt_message(
    SessionKey* session_key,
    const SecureMessage* secure_msg,
    unsigned char* plaintext,
    size_t* plaintext_len
);

/**
 * @brief Free secure message resources
 * 
 * @param secure_msg Message to free
 */
void free_secure_message(SecureMessage* secure_msg);

// =============================================================================
// DIGITAL SIGNATURE (STUB/INTERFACE)
// =============================================================================

/**
 * @brief Sign message with private key (STUB)
 * 
 * Future implementation: RSA-2048 or ECDSA P-256 signing.
 * Currently returns stub implementation.
 * 
 * @param private_key Private key (placeholder)
 * @param message Message to sign
 * @param message_len Message length
 * @param signature Output signature
 * @param signature_len Output signature length
 * @return true if successful
 * 
 * @note STUB IMPLEMENTATION - For interface definition
 */
bool sign_message_stub(
    const unsigned char* private_key,
    const unsigned char* message, size_t message_len,
    unsigned char* signature, size_t* signature_len
);

/**
 * @brief Verify signature with public key (STUB)
 * 
 * Future implementation: RSA-2048 or ECDSA P-256 verification.
 * 
 * @param public_key Public key (placeholder)
 * @param message Message
 * @param message_len Message length
 * @param signature Signature to verify
 * @param signature_len Signature length
 * @return true if signature valid
 * 
 * @note STUB IMPLEMENTATION - For interface definition
 */
bool verify_signature_stub(
    const unsigned char* public_key,
    const unsigned char* message, size_t message_len,
    const unsigned char* signature, size_t signature_len
);

// =============================================================================
// REPLAY ATTACK PREVENTION
// =============================================================================

/**
 * @brief Check for replay attack
 * 
 * Validates sequence number and timestamp.
 * 
 * @param session_key Session key (contains last sequence number)
 * @param received_sequence Received sequence number
 * @param received_timestamp Received timestamp
 * @return true if message is fresh (not replayed)
 * 
 * @security Prevents replay attacks
 */
bool check_replay_attack(
    const SessionKey* session_key,
    uint32_t received_sequence,
    time_t received_timestamp
);

// =============================================================================
// HELPER FUNCTIONS
// =============================================================================

/**
 * @brief Generate cryptographically secure random bytes
 * 
 * @param buffer Output buffer
 * @param length Number of random bytes
 * @return true if successful
 * 
 * @security Uses platform CSPRNG
 */
bool generate_random_bytes(unsigned char* buffer, size_t length);

/**
 * @brief Constant-time memory comparison
 * 
 * Prevents timing side-channel attacks.
 * 
 * @param a First buffer
 * @param b Second buffer
 * @param length Length to compare
 * @return 0 if equal, non-zero otherwise
 */
int secure_memcmp(const void* a, const void* b, size_t length);

/**
 * @brief Convert binary to hex string (for logging)
 * 
 * @param binary Binary data
 * @param binary_len Binary data length
 * @param hex_output Output hex string (must be 2*binary_len + 1 bytes)
 */
void binary_to_hex(const unsigned char* binary, size_t binary_len, char* hex_output);

/**
 * @brief Log security event (masked)
 * 
 * @param event_type Event type (e.g., "SESSION_CREATED")
 * @param session_id Session ID
 * @param details Additional details
 */
void log_security_event(const char* event_type, uint64_t session_id, const char* details);

// =============================================================================
// TRANSPORT SECURITY CONTEXT
// =============================================================================

/**
 * @class TransportSecurityContext
 * @brief Transport security context manager (C++ wrapper)
 */
class TransportSecurityContext {
private:
    SessionKey current_key;
    bool is_initialized;
    uint32_t max_sequence_gap __attribute__((unused));  // Max allowed sequence number gap (reserved for future use)
    
public:
    TransportSecurityContext();
    ~TransportSecurityContext();
    
    // Initialize with new session
    bool initialize_session(uint32_t session_lifetime_seconds = 3600);
    
    // Initialize from master secret (password-based)
    bool initialize_from_password(const char* password, const char* salt);
    
    // Send secure message
    bool send_secure(uint32_t msg_type, const std::string& data, SecureMessage* output);
    
    // Receive and verify secure message
    bool receive_secure(const SecureMessage* msg, std::string& data);
    
    // Check if session is valid
    bool is_valid() const;
    
    // Rotate session key
    bool rotate_key();
    
    // Get current session ID
    uint64_t get_session_id() const;
};

#endif // TRANSPORT_SECURITY_H
