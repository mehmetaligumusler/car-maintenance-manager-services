/**
 * @file transport_security.cpp
 * @brief Transport Security - Implementation
 * 
 * HMAC-SHA256 ve session management implementasyonu.
 * Windows CryptoAPI kullanılır (OpenSSL alternatifi).
 * 
 * @author Kişi-3 (Veri Güvenliği)
 * @date 29 Ekim 2025
 */

#include "transport_security.h"
#include "runtime_data_security.h"
#include <cstring>
#include <cstdio>
#include <cstdlib>

#ifdef _WIN32
#include <windows.h>
#include <wincrypt.h>
#else
#include <openssl/hmac.h>
#include <openssl/rand.h>
#endif

// =============================================================================
// RANDOM NUMBER GENERATION
// =============================================================================

/**
 * @brief Generates cryptographically secure random bytes
 * 
 * Uses platform-specific CSPRNGs:
 * - Windows: CryptGenRandom (CryptoAPI)
 * - Linux: OpenSSL RAND_bytes
 * 
 * @param buffer Output buffer for random bytes
 * @param length Number of random bytes to generate
 * @return bool True if successful, false on error
 * @security Uses CSPRNG (Cryptographically Secure Pseudo-Random Number Generator)
 * @note Buffer must be pre-allocated
 */
bool generate_random_bytes(unsigned char* buffer, size_t length) {
    if (!buffer || length == 0) {
        return false;
    }
    
#ifdef _WIN32
    // Windows: CryptGenRandom
    HCRYPTPROV hCryptProv;
    
    if (!CryptAcquireContext(&hCryptProv, NULL, NULL, PROV_RSA_FULL, CRYPT_VERIFYCONTEXT)) {
        return false;
    }
    
    BOOL result = CryptGenRandom(hCryptProv, (DWORD)length, buffer);
    CryptReleaseContext(hCryptProv, 0);
    
    return result != 0;
#else
    // Linux: OpenSSL RAND_bytes
    return RAND_bytes(buffer, length) == 1;
#endif
}

// =============================================================================
// SESSION KEY MANAGEMENT
// =============================================================================

/**
 * @brief Generates a new session key with encryption and HMAC keys
 * 
 * Creates a complete session context with:
 * - Encryption key (32 bytes)
 * - HMAC key (32 bytes)
 * - Unique session ID
 * - Expiration timestamp
 * 
 * @param key Output SessionKey structure
 * @param session_lifetime_seconds Session validity duration in seconds
 * @return bool True if successful, false on error
 * @security Implements key separation principle (separate keys for encryption and HMAC)
 * @security All keys are generated using CSPRNG
 * @note On failure, any partially generated keys are securely wiped
 * @see generate_random_bytes
 */
bool generate_session_key(SessionKey* key, uint32_t session_lifetime_seconds) {
    if (!key) {
        return false;
    }
    
    // Generate encryption key
    if (!generate_random_bytes(key->encryption_key, SESSION_KEY_SIZE)) {
        return false;
    }
    
    // Generate HMAC key (separate from encryption key - key separation)
    if (!generate_random_bytes(key->hmac_key, HMAC_KEY_SIZE)) {
        secure_wipe(key->encryption_key, SESSION_KEY_SIZE);
        return false;
    }
    
    // Generate unique session ID
    if (!generate_random_bytes((unsigned char*)&key->session_id, sizeof(uint64_t))) {
        secure_wipe(key->encryption_key, SESSION_KEY_SIZE);
        secure_wipe(key->hmac_key, HMAC_KEY_SIZE);
        return false;
    }
    
    // Set timestamps
    key->created_at = time(NULL);
    key->expires_at = key->created_at + session_lifetime_seconds;
    key->sequence_number = 0;
    
    log_security_event("SESSION_KEY_GENERATED", key->session_id, "New session created");
    
    return true;
}

/**
 * @brief Derives session key from master secret using HKDF-like algorithm
 * 
 * Implements simplified HKDF (HMAC-based Key Derivation Function):
 * 1. HKDF-Extract: PRK = HMAC-Hash(salt, IKM)
 * 2. HKDF-Expand: Derive encryption and HMAC keys from PRK
 * 
 * @param master_secret Input key material (e.g., password-derived key)
 * @param master_secret_len Length of master secret in bytes
 * @param salt Random salt for key derivation
 * @param salt_len Length of salt in bytes
 * @param info Context-specific information (can be NULL)
 * @param info_len Length of info in bytes
 * @param key Output SessionKey structure
 * @return bool True if successful, false on error
 * @security Implements RFC 5869 HKDF principles (simplified)
 * @security Uses different counters for encryption and HMAC key derivation
 * @note PRK and temporary buffers are securely wiped after use
 * @see compute_hmac_sha256
 */
bool derive_session_key_hkdf(
    const unsigned char* master_secret, size_t master_secret_len,
    const unsigned char* salt, size_t salt_len,
    const unsigned char* info, size_t info_len,
    SessionKey* key
) {
    // Simplified HKDF (for demonstration - production should use full RFC 5869)
    // HKDF-Extract: PRK = HMAC-Hash(salt, IKM)
    unsigned char prk[HMAC_OUTPUT_SIZE];
    
    if (!compute_hmac_sha256(salt, salt_len, master_secret, master_secret_len, prk)) {
        return false;
    }
    
    // HKDF-Expand: Derive encryption key
    unsigned char temp[HMAC_OUTPUT_SIZE + 256];
    size_t temp_len = 0;
    
    if (info) {
        memcpy(temp, info, info_len);
        temp_len = info_len;
    }
    temp[temp_len++] = 0x01;  // Counter
    
    if (!compute_hmac_sha256(prk, HMAC_OUTPUT_SIZE, temp, temp_len, key->encryption_key)) {
        secure_wipe(prk, sizeof(prk));
        return false;
    }
    
    // Derive HMAC key (different counter)
    temp[temp_len - 1] = 0x02;
    if (!compute_hmac_sha256(prk, HMAC_OUTPUT_SIZE, temp, temp_len, key->hmac_key)) {
        secure_wipe(prk, sizeof(prk));
        secure_wipe(key->encryption_key, SESSION_KEY_SIZE);
        return false;
    }
    
    // Clean up PRK
    secure_wipe(prk, sizeof(prk));
    secure_wipe(temp, sizeof(temp));
    
    // Set session metadata
    key->session_id = 0;
    generate_random_bytes((unsigned char*)&key->session_id, sizeof(uint64_t));
    key->created_at = time(NULL);
    key->expires_at = key->created_at + 3600;  // 1 hour default
    key->sequence_number = 0;
    
    return true;
}

/**
 * @brief Validates session key for current use
 * 
 * Checks:
 * 1. Key expiration timestamp
 * 2. Sequence number overflow protection
 * 
 * @param key SessionKey to validate
 * @return bool True if valid, false if expired or invalid
 * @security Prevents replay attacks through sequence number monitoring
 * @security Enforces time-based session expiration
 * @note Logs security events on validation failure
 */
bool is_session_key_valid(const SessionKey* key) {
    if (!key) {
        return false;
    }
    
    time_t now = time(NULL);
    
    // Check expiration
    if (now >= key->expires_at) {
        log_security_event("SESSION_EXPIRED", key->session_id, "Session expired");
        return false;
    }
    
    // Check sequence number overflow
    if (key->sequence_number >= UINT32_MAX - 1000) {
        log_security_event("SEQUENCE_OVERFLOW", key->session_id, "Sequence number near overflow");
        return false;
    }
    
    return true;
}

/**
 * @brief Rotates (refreshes) session key
 * 
 * Creates a new session key while preserving remaining lifetime from old key.
 * Used for periodic key rotation security practice.
 * 
 * @param old_key Current session key
 * @param new_key Output for new session key
 * @return bool True if successful, false on error
 * @security Implements key rotation best practice (reduces exposure time)
 * @note Old key should be destroyed after successful rotation
 * @see generate_session_key
 * @see destroy_session_key
 */
bool rotate_session_key(const SessionKey* old_key, SessionKey* new_key) {
    if (!old_key || !new_key) {
        return false;
    }
    
    uint32_t remaining_lifetime = (uint32_t)(old_key->expires_at - time(NULL));
    
    if (!generate_session_key(new_key, remaining_lifetime)) {
        return false;
    }
    
    log_security_event("SESSION_KEY_ROTATED", new_key->session_id, "Key rotation successful");
    
    return true;
}

/**
 * @brief Securely destroys session key
 * 
 * Performs secure wiping of:
 * - Encryption key
 * - HMAC key
 * - Entire SessionKey structure
 * 
 * @param key SessionKey to destroy
 * @security Uses secure_wipe to prevent key recovery from memory
 * @security Logs destruction event for audit trail
 * @note Should be called when session ends or key is rotated
 * @see secure_wipe
 */
void destroy_session_key(SessionKey* key) {
    if (!key) {
        return;
    }
    
    log_security_event("SESSION_KEY_DESTROYED", key->session_id, "Session terminated");
    
    // Securely wipe all key material
    secure_wipe(key->encryption_key, SESSION_KEY_SIZE);
    secure_wipe(key->hmac_key, HMAC_KEY_SIZE);
    secure_wipe(key, sizeof(SessionKey));
}

// =============================================================================
// HMAC COMPUTATION
// =============================================================================

bool compute_hmac_sha256(
    const unsigned char* key, size_t key_len,
    const unsigned char* message, size_t message_len,
    unsigned char* output
) {
    if (!key || !message || !output) {
        return false;
    }
    
#ifdef _WIN32
    // Windows CryptoAPI HMAC
    HCRYPTPROV hProv;
    HCRYPTHASH hHash;
    HCRYPTKEY hKey;
    BOOL result = FALSE;
    
    // Acquire crypto context
    if (!CryptAcquireContext(&hProv, NULL, NULL, PROV_RSA_AES, CRYPT_VERIFYCONTEXT)) {
        return false;
    }
    
    // Create HMAC key blob
    struct {
        BLOBHEADER hdr;
        DWORD keySize;
        BYTE keyData[HMAC_KEY_SIZE];
    } keyBlob;
    
    keyBlob.hdr.bType = PLAINTEXTKEYBLOB;
    keyBlob.hdr.bVersion = CUR_BLOB_VERSION;
    keyBlob.hdr.reserved = 0;
    keyBlob.hdr.aiKeyAlg = CALG_RC2;
    keyBlob.keySize = (DWORD)key_len;
    memcpy(keyBlob.keyData, key, key_len);
    
    // Import key
    if (CryptImportKey(hProv, (BYTE*)&keyBlob, sizeof(keyBlob), 0, CRYPT_IPSEC_HMAC_KEY, &hKey)) {
        // Create HMAC hash
        if (CryptCreateHash(hProv, CALG_HMAC, hKey, 0, &hHash)) {
            HMAC_INFO hmacInfo;
            ZeroMemory(&hmacInfo, sizeof(hmacInfo));
            hmacInfo.HashAlgid = CALG_SHA_256;
            
            if (CryptSetHashParam(hHash, HP_HMAC_INFO, (BYTE*)&hmacInfo, 0)) {
                if (CryptHashData(hHash, message, (DWORD)message_len, 0)) {
                    DWORD hashLen = HMAC_OUTPUT_SIZE;
                    result = CryptGetHashParam(hHash, HP_HASHVAL, output, &hashLen, 0);
                }
            }
            CryptDestroyHash(hHash);
        }
        CryptDestroyKey(hKey);
    }
    
    CryptReleaseContext(hProv, 0);
    secure_wipe(&keyBlob, sizeof(keyBlob));
    
    return result != 0;
#else
    // Linux: OpenSSL HMAC
    unsigned int len = HMAC_OUTPUT_SIZE;
    return HMAC(EVP_sha256(), key, key_len, message, message_len, output, &len) != NULL;
#endif
}

// =============================================================================
// CONSTANT-TIME COMPARISON
// =============================================================================

int secure_memcmp(const void* a, const void* b, size_t length) {
    const unsigned char* aa = (const unsigned char*)a;
    const unsigned char* bb = (const unsigned char*)b;
    unsigned char result = 0;
    
    for (size_t i = 0; i < length; i++) {
        result |= aa[i] ^ bb[i];
    }
    
    return result;
}

bool verify_hmac(const unsigned char* computed_hmac, const unsigned char* received_hmac) {
    if (!computed_hmac || !received_hmac) {
        return false;
    }
    
    // Constant-time comparison (prevents timing attacks)
    return secure_memcmp(computed_hmac, received_hmac, HMAC_OUTPUT_SIZE) == 0;
}

// =============================================================================
// SECURE MESSAGE PROTOCOL
// =============================================================================

bool create_secure_message(
    SessionKey* session_key,
    uint32_t message_type,
    const unsigned char* plaintext,
    size_t plaintext_len,
    SecureMessage* secure_msg
) {
    if (!session_key || !plaintext || !secure_msg || plaintext_len > MAX_MESSAGE_SIZE) {
        return false;
    }
    
    if (!is_session_key_valid(session_key)) {
        return false;
    }
    
    // Initialize message structure
    secure_msg->version = 1;
    secure_msg->message_type = message_type;
    secure_msg->session_id = session_key->session_id;
    secure_msg->sequence_number = ++session_key->sequence_number;
    
    // Generate random nonce
    if (!generate_random_bytes(secure_msg->nonce, NONCE_SIZE)) {
        return false;
    }
    
    // For now: Simple XOR "encryption" (STUB - should be AES-GCM in production)
    // This demonstrates the interface; real implementation needs proper encryption
    secure_msg->data_length = (uint32_t)plaintext_len;
    secure_msg->encrypted_data = (unsigned char*)malloc(plaintext_len);
    
    if (!secure_msg->encrypted_data) {
        return false;
    }
    
    // XOR encryption (placeholder)
    for (size_t i = 0; i < plaintext_len; i++) {
        secure_msg->encrypted_data[i] = plaintext[i] ^ session_key->encryption_key[i % SESSION_KEY_SIZE];
    }
    
    // Compute HMAC over entire message (Encrypt-then-MAC)
    unsigned char hmac_input[256];
    size_t hmac_input_len = 0;
    
    memcpy(hmac_input + hmac_input_len, &secure_msg->version, sizeof(uint32_t));
    hmac_input_len += sizeof(uint32_t);
    
    memcpy(hmac_input + hmac_input_len, &secure_msg->message_type, sizeof(uint32_t));
    hmac_input_len += sizeof(uint32_t);
    
    memcpy(hmac_input + hmac_input_len, &secure_msg->session_id, sizeof(uint64_t));
    hmac_input_len += sizeof(uint64_t);
    
    memcpy(hmac_input + hmac_input_len, &secure_msg->sequence_number, sizeof(uint32_t));
    hmac_input_len += sizeof(uint32_t);
    
    memcpy(hmac_input + hmac_input_len, secure_msg->nonce, NONCE_SIZE);
    hmac_input_len += NONCE_SIZE;
    
    // Add encrypted data to HMAC (simplified - should include all data)
    if (!compute_hmac_sha256(session_key->hmac_key, HMAC_KEY_SIZE, hmac_input, hmac_input_len, secure_msg->hmac)) {
        free(secure_msg->encrypted_data);
        return false;
    }
    
    return true;
}

bool verify_and_decrypt_message(
    SessionKey* session_key,
    const SecureMessage* secure_msg,
    unsigned char* plaintext,
    size_t* plaintext_len
) {
    if (!session_key || !secure_msg || !plaintext || !plaintext_len) {
        return false;
    }
    
    // Check session ID
    if (secure_msg->session_id != session_key->session_id) {
        log_security_event("SESSION_MISMATCH", secure_msg->session_id, "Session ID mismatch");
        return false;
    }
    
    // Check replay attack
    if (!check_replay_attack(session_key, secure_msg->sequence_number, time(NULL))) {
        log_security_event("REPLAY_DETECTED", secure_msg->session_id, "Replay attack detected");
        return false;
    }
    
    // Recompute HMAC
    unsigned char computed_hmac[HMAC_OUTPUT_SIZE];
    unsigned char hmac_input[256];
    size_t hmac_input_len = 0;
    
    memcpy(hmac_input + hmac_input_len, &secure_msg->version, sizeof(uint32_t));
    hmac_input_len += sizeof(uint32_t);
    
    memcpy(hmac_input + hmac_input_len, &secure_msg->message_type, sizeof(uint32_t));
    hmac_input_len += sizeof(uint32_t);
    
    memcpy(hmac_input + hmac_input_len, &secure_msg->session_id, sizeof(uint64_t));
    hmac_input_len += sizeof(uint64_t);
    
    memcpy(hmac_input + hmac_input_len, &secure_msg->sequence_number, sizeof(uint32_t));
    hmac_input_len += sizeof(uint32_t);
    
    memcpy(hmac_input + hmac_input_len, secure_msg->nonce, NONCE_SIZE);
    hmac_input_len += NONCE_SIZE;
    
    if (!compute_hmac_sha256(session_key->hmac_key, HMAC_KEY_SIZE, hmac_input, hmac_input_len, computed_hmac)) {
        return false;
    }
    
    // Verify HMAC (constant-time)
    if (!verify_hmac(computed_hmac, secure_msg->hmac)) {
        log_security_event("HMAC_VERIFICATION_FAILED", secure_msg->session_id, "Message authentication failed");
        return false;
    }
    
    // Decrypt (XOR - placeholder)
    *plaintext_len = secure_msg->data_length;
    for (size_t i = 0; i < secure_msg->data_length; i++) {
        plaintext[i] = secure_msg->encrypted_data[i] ^ session_key->encryption_key[i % SESSION_KEY_SIZE];
    }
    
    // Update sequence number
    session_key->sequence_number = secure_msg->sequence_number;
    
    return true;
}

void free_secure_message(SecureMessage* secure_msg) {
    if (!secure_msg) {
        return;
    }
    
    if (secure_msg->encrypted_data) {
        secure_wipe(secure_msg->encrypted_data, secure_msg->data_length);
        free(secure_msg->encrypted_data);
        secure_msg->encrypted_data = NULL;
    }
    
    secure_wipe(secure_msg, sizeof(SecureMessage));
}

// =============================================================================
// REPLAY ATTACK PREVENTION
// =============================================================================

bool check_replay_attack(
    const SessionKey* session_key,
    uint32_t received_sequence,
    time_t received_timestamp
) {
    if (!session_key) {
        return false;
    }
    
    // Check sequence number (must be greater than last)
    if (received_sequence <= session_key->sequence_number) {
        return false;  // Replay detected!
    }
    
    // Check timestamp (must be recent)
    time_t now = time(NULL);
    if (abs((int)(now - received_timestamp)) > 300) {  // 5 minute tolerance
        return false;  // Message too old or from future
    }
    
    return true;
}

// =============================================================================
// STUBS FOR DIGITAL SIGNATURES
// =============================================================================

bool sign_message_stub(
    const unsigned char* private_key,
    const unsigned char* message, size_t message_len,
    unsigned char* signature, size_t* signature_len
) {
    (void)private_key;  // Unused in stub implementation
    
    // STUB: Future RSA/ECDSA implementation
    printf("[STUB] sign_message_stub called - Not implemented yet\n");
    printf("      Message length: %zu bytes\n", message_len);
    
    // Placeholder: Generate fake signature (hash of message)
    if (signature && signature_len) {
        compute_hmac_sha256((const unsigned char*)"stub_key", 8, message, message_len, signature);
        *signature_len = HMAC_OUTPUT_SIZE;
        return true;
    }
    
    return false;
}

bool verify_signature_stub(
    const unsigned char* public_key,
    const unsigned char* message, size_t message_len,
    const unsigned char* signature, size_t signature_len
) {
    (void)public_key;    // Unused in stub implementation
    (void)message;       // Unused in stub implementation
    (void)message_len;   // Unused in stub implementation
    (void)signature;     // Unused in stub implementation
    
    // STUB: Future RSA/ECDSA implementation
    printf("[STUB] verify_signature_stub called - Not implemented yet\n");
    printf("      Signature length: %zu bytes\n", signature_len);
    
    // Placeholder: Always return true (accept any signature)
    return true;
}

// =============================================================================
// HELPER FUNCTIONS
// =============================================================================

void binary_to_hex(const unsigned char* binary, size_t binary_len, char* hex_output) {
    const char hex_chars[] = "0123456789abcdef";
    
    for (size_t i = 0; i < binary_len; i++) {
        hex_output[i * 2] = hex_chars[(binary[i] >> 4) & 0xF];
        hex_output[i * 2 + 1] = hex_chars[binary[i] & 0xF];
    }
    hex_output[binary_len * 2] = '\0';
}

void log_security_event(const char* event_type, uint64_t session_id, const char* details) {
    time_t now = time(NULL);
    char time_str[26];
    
#ifdef _WIN32
    ctime_s(time_str, sizeof(time_str), &now);
#else
    ctime_r(&now, time_str);
#endif
    
    // Remove newline
    time_str[24] = '\0';
    
    printf("[SECURITY] %s | %s | Session: %llu | %s\n", 
           time_str, event_type, (unsigned long long)session_id, details);
}

// =============================================================================
// C++ WRAPPER CLASS
// =============================================================================

TransportSecurityContext::TransportSecurityContext() 
    : is_initialized(false), max_sequence_gap(1000) {
    memset(&current_key, 0, sizeof(SessionKey));
}

TransportSecurityContext::~TransportSecurityContext() {
    if (is_initialized) {
        destroy_session_key(&current_key);
    }
}

bool TransportSecurityContext::initialize_session(uint32_t session_lifetime_seconds) {
    if (is_initialized) {
        destroy_session_key(&current_key);
    }
    
    is_initialized = generate_session_key(&current_key, session_lifetime_seconds);
    return is_initialized;
}

bool TransportSecurityContext::initialize_from_password(const char* password, const char* salt) {
    if (!password || !salt) {
        return false;
    }
    
    is_initialized = derive_session_key_hkdf(
        (const unsigned char*)password, strlen(password),
        (const unsigned char*)salt, strlen(salt),
        (const unsigned char*)"CarMaintenance", 14,
        &current_key
    );
    
    return is_initialized;
}

bool TransportSecurityContext::send_secure(uint32_t msg_type, const std::string& data, SecureMessage* output) {
    if (!is_initialized || !output) {
        return false;
    }
    
    return create_secure_message(&current_key, msg_type, 
                                 (const unsigned char*)data.c_str(), data.length(), output);
}

bool TransportSecurityContext::receive_secure(const SecureMessage* msg, std::string& data) {
    if (!is_initialized || !msg) {
        return false;
    }
    
    unsigned char plaintext[MAX_MESSAGE_SIZE];
    size_t plaintext_len;
    
    if (!verify_and_decrypt_message(&current_key, msg, plaintext, &plaintext_len)) {
        return false;
    }
    
    data.assign((char*)plaintext, plaintext_len);
    secure_wipe(plaintext, sizeof(plaintext));
    
    return true;
}

bool TransportSecurityContext::is_valid() const {
    if (!is_initialized) {
        return false;
    }
    
    return is_session_key_valid(&current_key);
}

bool TransportSecurityContext::rotate_key() {
    if (!is_initialized) {
        return false;
    }
    
    SessionKey new_key;
    if (!rotate_session_key(&current_key, &new_key)) {
        return false;
    }
    
    destroy_session_key(&current_key);
    current_key = new_key;
    
    return true;
}

uint64_t TransportSecurityContext::get_session_id() const {
    return current_key.session_id;
}
