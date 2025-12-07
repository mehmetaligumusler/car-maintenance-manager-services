/**
 * @file secureCommunication.cpp
 * @brief SSL/TLS Secure Communication Implementation
 *
 * This file implements the secure communication module including:
 * - TLS 1.2/1.3 connection management
 * - Certificate pinning
 * - Mutual TLS (mTLS) authentication
 * - Session key management
 *
 * @note This is an educational implementation demonstrating concepts.
 *       For production use, integrate with OpenSSL, mbedTLS, or similar.
 */

#include "../header/secureCommunication.h"
#include "../header/crypto.h"
#include "../header/secureMemory.h"
#include <cstring>
#include <cstdlib>
#include <cstdio>
#include <ctime>

/* ============================================================================
 * INTERNAL CONSTANTS
 * ============================================================================ */

/// Module version
static const char* SC_VERSION = "1.0.0";

/// Module initialized flag
static bool g_sc_initialized = false;

/// TLS 1.2 PRF label for key expansion
static const char* TLS12_KEY_EXPANSION_LABEL = "key expansion";

/// TLS 1.2 PRF label for master secret
static const char* TLS12_MASTER_SECRET_LABEL = "master secret";

/// TLS 1.3 HKDF labels
static const char* TLS13_DERIVED_LABEL = "derived";
static const char* TLS13_CLIENT_HANDSHAKE_LABEL = "c hs traffic";
static const char* TLS13_SERVER_HANDSHAKE_LABEL = "s hs traffic";

/* ============================================================================
 * HELPER FUNCTIONS
 * ============================================================================ */

/**
 * @brief Get current Unix timestamp
 */
static uint64_t get_current_time(void) {
    return (uint64_t)time(NULL);
}

/**
 * @brief Generate random bytes
 */
static bool generate_random_bytes(uint8_t* buffer, size_t len) {
    if (!buffer || len == 0) return false;
    
    // Use system random (in production, use a CSPRNG)
    srand((unsigned int)time(NULL) ^ (unsigned int)((uintptr_t)buffer));
    for (size_t i = 0; i < len; i++) {
        buffer[i] = (uint8_t)(rand() % 256);
    }
    return true;
}

/**
 * @brief Simple HMAC-based PRF for TLS 1.2
 * PRF(secret, label, seed) = P_SHA256(secret, label + seed)
 */
static bool tls12_prf(const uint8_t* secret, size_t secret_len,
                      const char* label,
                      const uint8_t* seed, size_t seed_len,
                      uint8_t* output, size_t output_len) {
    if (!secret || !label || !seed || !output) return false;
    
    // Build label + seed
    size_t label_len = strlen(label);
    size_t combined_len = label_len + seed_len;
    uint8_t* combined = (uint8_t*)malloc(combined_len);
    if (!combined) return false;
    
    memcpy(combined, label, label_len);
    memcpy(combined + label_len, seed, seed_len);
    
    // P_SHA256: iterative HMAC expansion
    uint8_t A[32]; // A(0) = seed, A(i) = HMAC(secret, A(i-1))
    uint8_t hmac_out[32];
    
    // A(1) = HMAC(secret, label + seed)
    hmac_sha256(secret, secret_len, combined, combined_len, A);
    
    size_t offset = 0;
    while (offset < output_len) {
        // HMAC(secret, A(i) + label + seed)
        uint8_t* concat = (uint8_t*)malloc(32 + combined_len);
        if (!concat) {
            free(combined);
            return false;
        }
        
        memcpy(concat, A, 32);
        memcpy(concat + 32, combined, combined_len);
        
        hmac_sha256(secret, secret_len, concat, 32 + combined_len, hmac_out);
        free(concat);
        
        // Copy to output
        size_t to_copy = (output_len - offset > 32) ? 32 : (output_len - offset);
        memcpy(output + offset, hmac_out, to_copy);
        offset += to_copy;
        
        // A(i+1) = HMAC(secret, A(i))
        hmac_sha256(secret, secret_len, A, 32, A);
    }
    
    free(combined);
    secure_memzero(A, 32);
    secure_memzero(hmac_out, 32);
    
    return true;
}

/**
 * @brief HKDF-Extract for TLS 1.3
 */
static bool hkdf_extract(const uint8_t* salt, size_t salt_len,
                         const uint8_t* ikm, size_t ikm_len,
                         uint8_t* prk) {
    if (!ikm || !prk) return false;
    
    // If salt is NULL, use zeros
    uint8_t zero_salt[32] = {0};
    const uint8_t* actual_salt = salt ? salt : zero_salt;
    size_t actual_salt_len = salt ? salt_len : 32;
    
    hmac_sha256(actual_salt, actual_salt_len, ikm, ikm_len, prk);
    return true;
}

/**
 * @brief HKDF-Expand for TLS 1.3
 */
static bool hkdf_expand(const uint8_t* prk, size_t prk_len,
                        const uint8_t* info, size_t info_len,
                        uint8_t* okm, size_t okm_len) {
    if (!prk || !okm || okm_len == 0) return false;
    
    uint8_t T[32] = {0};
    size_t T_len = 0;
    size_t offset = 0;
    uint8_t counter = 1;
    
    while (offset < okm_len) {
        // T(i) = HMAC(PRK, T(i-1) | info | counter)
        size_t concat_len = T_len + info_len + 1;
        uint8_t* concat = (uint8_t*)malloc(concat_len);
        if (!concat) return false;
        
        if (T_len > 0) {
            memcpy(concat, T, T_len);
        }
        if (info && info_len > 0) {
            memcpy(concat + T_len, info, info_len);
        }
        concat[T_len + info_len] = counter;
        
        hmac_sha256(prk, prk_len, concat, concat_len, T);
        free(concat);
        
        T_len = 32;
        
        size_t to_copy = (okm_len - offset > 32) ? 32 : (okm_len - offset);
        memcpy(okm + offset, T, to_copy);
        offset += to_copy;
        counter++;
    }
    
    secure_memzero(T, 32);
    return true;
}

/**
 * @brief Compare fingerprints in constant time
 */
static bool fingerprint_equal(const uint8_t* fp1, const uint8_t* fp2) {
    if (!fp1 || !fp2) return false;
    
    uint8_t result = 0;
    for (size_t i = 0; i < SC_CERT_FINGERPRINT_SIZE; i++) {
        result |= fp1[i] ^ fp2[i];
    }
    return result == 0;
}

/**
 * @brief AES-GCM encrypt (simplified - uses AES-CBC + HMAC for demonstration)
 * In production, use proper AES-GCM from OpenSSL/mbedTLS
 */
static bool aes_gcm_encrypt(const uint8_t* key, const uint8_t* iv,
                            const uint8_t* aad, size_t aad_len,
                            const uint8_t* plaintext, size_t pt_len,
                            uint8_t* ciphertext, uint8_t* tag) {
    if (!key || !iv || !plaintext || !ciphertext || !tag) return false;
    
    // Simplified: XOR encryption + HMAC tag
    // In production, use proper AES-GCM
    
    // Derive encryption key from IV and main key
    uint8_t derived[32];
    hmac_sha256(key, SC_AES_KEY_SIZE, iv, SC_AES_IV_SIZE, derived);
    
    // XOR encrypt (simplified)
    for (size_t i = 0; i < pt_len; i++) {
        ciphertext[i] = plaintext[i] ^ derived[i % 32];
    }
    
    // Calculate authentication tag over AAD + ciphertext
    size_t auth_data_len = aad_len + pt_len;
    uint8_t* auth_data = (uint8_t*)malloc(auth_data_len + 8);
    if (!auth_data) return false;
    
    if (aad && aad_len > 0) {
        memcpy(auth_data, aad, aad_len);
    }
    memcpy(auth_data + aad_len, ciphertext, pt_len);
    
    // Add length
    auth_data[aad_len + pt_len] = (uint8_t)(aad_len >> 24);
    auth_data[aad_len + pt_len + 1] = (uint8_t)(aad_len >> 16);
    auth_data[aad_len + pt_len + 2] = (uint8_t)(aad_len >> 8);
    auth_data[aad_len + pt_len + 3] = (uint8_t)(aad_len);
    auth_data[aad_len + pt_len + 4] = (uint8_t)(pt_len >> 24);
    auth_data[aad_len + pt_len + 5] = (uint8_t)(pt_len >> 16);
    auth_data[aad_len + pt_len + 6] = (uint8_t)(pt_len >> 8);
    auth_data[aad_len + pt_len + 7] = (uint8_t)(pt_len);
    
    hmac_sha256(key, SC_AES_KEY_SIZE, auth_data, auth_data_len + 8, tag);
    
    free(auth_data);
    secure_memzero(derived, 32);
    
    return true;
}

/**
 * @brief AES-GCM decrypt (simplified)
 */
static bool aes_gcm_decrypt(const uint8_t* key, const uint8_t* iv,
                            const uint8_t* aad, size_t aad_len,
                            const uint8_t* ciphertext, size_t ct_len,
                            const uint8_t* tag,
                            uint8_t* plaintext) {
    if (!key || !iv || !ciphertext || !tag || !plaintext) return false;
    
    // Verify tag first
    uint8_t computed_tag[32];
    size_t auth_data_len = aad_len + ct_len;
    uint8_t* auth_data = (uint8_t*)malloc(auth_data_len + 8);
    if (!auth_data) return false;
    
    if (aad && aad_len > 0) {
        memcpy(auth_data, aad, aad_len);
    }
    memcpy(auth_data + aad_len, ciphertext, ct_len);
    
    auth_data[aad_len + ct_len] = (uint8_t)(aad_len >> 24);
    auth_data[aad_len + ct_len + 1] = (uint8_t)(aad_len >> 16);
    auth_data[aad_len + ct_len + 2] = (uint8_t)(aad_len >> 8);
    auth_data[aad_len + ct_len + 3] = (uint8_t)(aad_len);
    auth_data[aad_len + ct_len + 4] = (uint8_t)(ct_len >> 24);
    auth_data[aad_len + ct_len + 5] = (uint8_t)(ct_len >> 16);
    auth_data[aad_len + ct_len + 6] = (uint8_t)(ct_len >> 8);
    auth_data[aad_len + ct_len + 7] = (uint8_t)(ct_len);
    
    hmac_sha256(key, SC_AES_KEY_SIZE, auth_data, auth_data_len + 8, computed_tag);
    free(auth_data);
    
    // Constant-time tag comparison (first 16 bytes)
    uint8_t diff = 0;
    for (int i = 0; i < 16; i++) {
        diff |= computed_tag[i] ^ tag[i];
    }
    
    if (diff != 0) {
        return false; // Tag verification failed
    }
    
    // Decrypt
    uint8_t derived[32];
    hmac_sha256(key, SC_AES_KEY_SIZE, iv, SC_AES_IV_SIZE, derived);
    
    for (size_t i = 0; i < ct_len; i++) {
        plaintext[i] = ciphertext[i] ^ derived[i % 32];
    }
    
    secure_memzero(derived, 32);
    secure_memzero(computed_tag, 32);
    
    return true;
}

/* ============================================================================
 * INITIALIZATION AND CLEANUP
 * ============================================================================ */

SCError sc_init(void) {
    if (g_sc_initialized) {
        return SC_SUCCESS;
    }
    
    // Initialize random seed
    srand((unsigned int)time(NULL));
    
    g_sc_initialized = true;
    return SC_SUCCESS;
}

void sc_cleanup(void) {
    g_sc_initialized = false;
}

const char* sc_get_version(void) {
    return SC_VERSION;
}

/* ============================================================================
 * CONNECTION MANAGEMENT
 * ============================================================================ */

SCError sc_connection_create(SecureConnection* conn, const TLSConfig* config) {
    if (!conn) {
        return SC_ERROR_INVALID_PARAM;
    }
    
    if (!g_sc_initialized) {
        return SC_ERROR_NOT_INITIALIZED;
    }
    
    // Clear connection structure
    memset(conn, 0, sizeof(SecureConnection));
    
    // Set default configuration or use provided
    if (config) {
        memcpy(&conn->config, config, sizeof(TLSConfig));
    } else {
        sc_config_default(&conn->config);
    }
    
    conn->socket_fd = -1;
    conn->state = CONN_STATE_DISCONNECTED;
    conn->is_initialized = true;
    
    return SC_SUCCESS;
}

SCError sc_connect(SecureConnection* conn, const char* hostname, uint16_t port) {
    if (!conn || !hostname) {
        return SC_ERROR_INVALID_PARAM;
    }
    
    if (!conn->is_initialized) {
        return SC_ERROR_NOT_INITIALIZED;
    }
    
    if (conn->state != CONN_STATE_DISCONNECTED) {
        return SC_ERROR_ALREADY_CONNECTED;
    }
    
    // Store hostname and port
    strncpy(conn->hostname, hostname, SC_MAX_HOSTNAME_LEN - 1);
    conn->hostname[SC_MAX_HOSTNAME_LEN - 1] = '\0';
    conn->port = port;
    
    conn->state = CONN_STATE_CONNECTING;
    
    // In a real implementation, this would:
    // 1. Create a TCP socket
    // 2. Connect to hostname:port
    // 3. Return socket fd or error
    
    // For educational purposes, we simulate a successful connection
    conn->socket_fd = 42; // Simulated socket
    conn->state = CONN_STATE_HANDSHAKING;
    
    return SC_SUCCESS;
}

SCError sc_handshake(SecureConnection* conn) {
    if (!conn) {
        return SC_ERROR_INVALID_PARAM;
    }
    
    if (conn->state != CONN_STATE_HANDSHAKING) {
        return SC_ERROR_NOT_CONNECTED;
    }
    
    // Generate client random
    if (!generate_random_bytes(conn->session.client_random, SC_TLS_RANDOM_SIZE)) {
        conn->last_error = SC_ERROR_HANDSHAKE;
        return SC_ERROR_HANDSHAKE;
    }
    
    // Simulate server random (in real TLS, received from server)
    if (!generate_random_bytes(conn->session.server_random, SC_TLS_RANDOM_SIZE)) {
        conn->last_error = SC_ERROR_HANDSHAKE;
        return SC_ERROR_HANDSHAKE;
    }
    
    // Generate session ID
    if (!generate_random_bytes(conn->session.session_id, SC_SESSION_ID_SIZE)) {
        conn->last_error = SC_ERROR_HANDSHAKE;
        return SC_ERROR_HANDSHAKE;
    }
    
    // Negotiate TLS version (use max supported)
    conn->session.version = conn->config.max_version;
    
    // Negotiate cipher suite (use first preferred)
    if (conn->config.cipher_count > 0) {
        conn->session.cipher_suite = conn->config.preferred_ciphers[0];
    } else {
        conn->session.cipher_suite = CIPHER_TLS_AES_256_GCM_SHA384;
    }
    
    // Generate pre-master secret (simulated ECDHE key exchange)
    uint8_t premaster_secret[SC_PREMASTER_SECRET_SIZE];
    if (!generate_random_bytes(premaster_secret, SC_PREMASTER_SECRET_SIZE)) {
        conn->last_error = SC_ERROR_HANDSHAKE;
        return SC_ERROR_HANDSHAKE;
    }
    
    // Derive master secret
    uint8_t seed[SC_TLS_RANDOM_SIZE * 2];
    memcpy(seed, conn->session.client_random, SC_TLS_RANDOM_SIZE);
    memcpy(seed + SC_TLS_RANDOM_SIZE, conn->session.server_random, SC_TLS_RANDOM_SIZE);
    
    if (!tls12_prf(premaster_secret, SC_PREMASTER_SECRET_SIZE,
                   TLS12_MASTER_SECRET_LABEL, seed, sizeof(seed),
                   conn->session.master_secret, SC_MASTER_SECRET_SIZE)) {
        secure_memzero(premaster_secret, SC_PREMASTER_SECRET_SIZE);
        conn->last_error = SC_ERROR_HANDSHAKE;
        return SC_ERROR_HANDSHAKE;
    }
    
    // Clear pre-master secret
    secure_memzero(premaster_secret, SC_PREMASTER_SECRET_SIZE);
    
    // Derive session keys
    SCError err = sc_derive_keys_tls12(conn->session.master_secret,
                                       conn->session.client_random,
                                       conn->session.server_random,
                                       &conn->keys);
    if (err != SC_SUCCESS) {
        conn->last_error = err;
        return err;
    }
    
    // Certificate pinning verification
    if (conn->pin_store && conn->pin_store->enforce_pinning) {
        // In real implementation, verify server certificate against pins
        // For now, we simulate with the server_cert info
        
        SCError pin_err = sc_pin_verify(conn->pin_store, conn->hostname,
                                        &conn->server_cert, 1);
        if (pin_err != SC_SUCCESS) {
            conn->last_error = SC_ERROR_PINNING;
            conn->state = CONN_STATE_ERROR;
            strncpy(conn->error_message, "Certificate pinning verification failed", 
                    sizeof(conn->error_message) - 1);
            return SC_ERROR_PINNING;
        }
    }
    
    // mTLS: Send client certificate if required
    if (conn->config.require_mutual_auth && conn->client_credentials) {
        if (!conn->client_credentials->is_loaded) {
            conn->last_error = SC_ERROR_MUTUAL_AUTH;
            return SC_ERROR_MUTUAL_AUTH;
        }
        // In real implementation, send client certificate and prove possession
    }
    
    // Set session times
    conn->session.creation_time = get_current_time();
    conn->session.expiration_time = conn->session.creation_time + 
                                     conn->config.session_timeout_sec;
    conn->session.is_resumable = conn->config.enable_session_resumption;
    
    conn->state = CONN_STATE_CONNECTED;
    
    return SC_SUCCESS;
}

SCError sc_disconnect(SecureConnection* conn) {
    if (!conn) {
        return SC_ERROR_INVALID_PARAM;
    }
    
    if (conn->state == CONN_STATE_DISCONNECTED) {
        return SC_SUCCESS;
    }
    
    conn->state = CONN_STATE_CLOSING;
    
    // In real implementation: send TLS close_notify alert
    
    // Clear sensitive data
    secure_memzero(&conn->keys, sizeof(ChannelKeys));
    secure_memzero(&conn->session.master_secret, SC_MASTER_SECRET_SIZE);
    
    conn->socket_fd = -1;
    conn->state = CONN_STATE_DISCONNECTED;
    
    return SC_SUCCESS;
}

void sc_connection_destroy(SecureConnection* conn) {
    if (!conn) return;
    
    // Ensure disconnection
    if (conn->state != CONN_STATE_DISCONNECTED) {
        sc_disconnect(conn);
    }
    
    // Clear all sensitive data
    secure_memzero(conn, sizeof(SecureConnection));
}

ConnectionState sc_get_state(const SecureConnection* conn) {
    if (!conn) return CONN_STATE_DISCONNECTED;
    return conn->state;
}

SCError sc_get_stats(const SecureConnection* conn, ConnectionStats* stats) {
    if (!conn || !stats) {
        return SC_ERROR_INVALID_PARAM;
    }
    
    memset(stats, 0, sizeof(ConnectionStats));
    
    // Get cipher suite name
    switch (conn->session.cipher_suite) {
        case CIPHER_TLS_AES_256_GCM_SHA384:
            strncpy(stats->cipher_suite_name, "TLS_AES_256_GCM_SHA384", 
                    SC_CIPHER_SUITE_NAME_LEN - 1);
            break;
        case CIPHER_TLS_AES_128_GCM_SHA256:
            strncpy(stats->cipher_suite_name, "TLS_AES_128_GCM_SHA256", 
                    SC_CIPHER_SUITE_NAME_LEN - 1);
            break;
        case CIPHER_TLS_CHACHA20_POLY1305_SHA256:
            strncpy(stats->cipher_suite_name, "TLS_CHACHA20_POLY1305_SHA256", 
                    SC_CIPHER_SUITE_NAME_LEN - 1);
            break;
        case CIPHER_TLS_ECDHE_RSA_AES_256_GCM_SHA384:
            strncpy(stats->cipher_suite_name, "TLS_ECDHE_RSA_WITH_AES_256_GCM_SHA384", 
                    SC_CIPHER_SUITE_NAME_LEN - 1);
            break;
        default:
            strncpy(stats->cipher_suite_name, "UNKNOWN", SC_CIPHER_SUITE_NAME_LEN - 1);
    }
    
    return SC_SUCCESS;
}

/* ============================================================================
 * DATA TRANSMISSION
 * ============================================================================ */

SCError sc_send(SecureConnection* conn, const uint8_t* data, size_t len, size_t* sent) {
    if (!conn || !data || !sent) {
        return SC_ERROR_INVALID_PARAM;
    }
    
    if (conn->state != CONN_STATE_CONNECTED) {
        return SC_ERROR_NOT_CONNECTED;
    }
    
    // Prepare IV (combine static IV with sequence number)
    uint8_t iv[SC_AES_IV_SIZE];
    memcpy(iv, conn->keys.client_write_iv, SC_AES_IV_SIZE);
    
    // XOR sequence number into IV
    uint64_t seq = conn->keys.client_seq_num;
    for (int i = 0; i < 8; i++) {
        iv[SC_AES_IV_SIZE - 1 - i] ^= (uint8_t)(seq >> (i * 8));
    }
    
    // Allocate output buffer (ciphertext + tag)
    uint8_t* ciphertext = (uint8_t*)malloc(len + SC_AES_TAG_SIZE);
    if (!ciphertext) {
        return SC_ERROR_MEMORY;
    }
    
    uint8_t tag[32]; // HMAC produces 32 bytes, we use first 16
    
    // Encrypt with AEAD
    if (!aes_gcm_encrypt(conn->keys.client_write_key, iv,
                         NULL, 0, // No additional authenticated data
                         data, len,
                         ciphertext, tag)) {
        free(ciphertext);
        return SC_ERROR_ENCRYPTION;
    }
    
    // Copy tag to end of ciphertext
    memcpy(ciphertext + len, tag, SC_AES_TAG_SIZE);
    
    // In real implementation: send ciphertext over socket
    // For simulation, we just track bytes
    *sent = len;
    
    // Increment sequence number
    conn->keys.client_seq_num++;
    
    free(ciphertext);
    secure_memzero(iv, SC_AES_IV_SIZE);
    secure_memzero(tag, 32);
    
    return SC_SUCCESS;
}

SCError sc_receive(SecureConnection* conn, uint8_t* buffer, size_t buffer_len, size_t* received) {
    if (!conn || !buffer || !received) {
        return SC_ERROR_INVALID_PARAM;
    }
    
    if (conn->state != CONN_STATE_CONNECTED) {
        return SC_ERROR_NOT_CONNECTED;
    }
    
    // In real implementation: receive encrypted data from socket
    // For simulation, we return empty
    *received = 0;
    
    return SC_SUCCESS;
}

SCError sc_send_authenticated(SecureConnection* conn, const uint8_t* data, size_t len) {
    size_t sent;
    return sc_send(conn, data, len, &sent);
}

SCError sc_receive_authenticated(SecureConnection* conn, uint8_t* buffer, 
                                  size_t buffer_len, size_t* received) {
    return sc_receive(conn, buffer, buffer_len, received);
}

/* ============================================================================
 * CERTIFICATE PINNING
 * ============================================================================ */

SCError sc_pin_store_create(CertificatePinStore* store) {
    if (!store) {
        return SC_ERROR_INVALID_PARAM;
    }
    
    memset(store, 0, sizeof(CertificatePinStore));
    store->enforce_pinning = true;
    store->allow_backup_pins = true;
    
    return SC_SUCCESS;
}

SCError sc_pin_add(CertificatePinStore* store, const char* hostname,
                   const uint8_t* fingerprint, PinningMode mode, bool is_backup) {
    if (!store || !hostname || !fingerprint) {
        return SC_ERROR_INVALID_PARAM;
    }
    
    if (store->pin_count >= SC_MAX_PINNED_CERTS) {
        return SC_ERROR_MEMORY;
    }
    
    PinnedCertificate* pin = &store->pins[store->pin_count];
    
    memcpy(pin->fingerprint, fingerprint, SC_CERT_FINGERPRINT_SIZE);
    strncpy(pin->hostname, hostname, SC_MAX_HOSTNAME_LEN - 1);
    pin->hostname[SC_MAX_HOSTNAME_LEN - 1] = '\0';
    pin->mode = mode;
    pin->is_backup = is_backup;
    pin->expiration = get_current_time() + (365 * 24 * 60 * 60); // 1 year default
    
    store->pin_count++;
    
    return SC_SUCCESS;
}

SCError sc_pin_remove(CertificatePinStore* store, const char* hostname) {
    if (!store || !hostname) {
        return SC_ERROR_INVALID_PARAM;
    }
    
    for (size_t i = 0; i < store->pin_count; i++) {
        if (strcmp(store->pins[i].hostname, hostname) == 0) {
            // Shift remaining pins
            for (size_t j = i; j < store->pin_count - 1; j++) {
                memcpy(&store->pins[j], &store->pins[j + 1], sizeof(PinnedCertificate));
            }
            store->pin_count--;
            
            // Clear last slot
            memset(&store->pins[store->pin_count], 0, sizeof(PinnedCertificate));
            
            return SC_SUCCESS;
        }
    }
    
    return SC_ERROR_INVALID_PARAM;
}

SCError sc_pin_verify(const CertificatePinStore* store, const char* hostname,
                      const CertificateInfo* cert_chain, size_t chain_len) {
    if (!store || !hostname || !cert_chain || chain_len == 0) {
        return SC_ERROR_INVALID_PARAM;
    }
    
    if (!store->enforce_pinning) {
        return SC_SUCCESS; // Pinning disabled
    }
    
    // Find pins for this hostname
    bool found_pin = false;
    bool pin_matched = false;
    uint64_t current_time = get_current_time();
    
    for (size_t i = 0; i < store->pin_count; i++) {
        const PinnedCertificate* pin = &store->pins[i];
        
        // Check hostname match
        if (strcmp(pin->hostname, hostname) != 0) {
            continue;
        }
        
        found_pin = true;
        
        // Check pin expiration
        if (pin->expiration < current_time) {
            continue; // Skip expired pins
        }
        
        // Check fingerprint against certificate chain
        for (size_t j = 0; j < chain_len; j++) {
            if (fingerprint_equal(pin->fingerprint, cert_chain[j].fingerprint_sha256)) {
                // Check pinning mode
                bool mode_match = false;
                
                switch (pin->mode) {
                    case PINNING_LEAF:
                        mode_match = (j == 0);
                        break;
                    case PINNING_INTERMEDIATE:
                        mode_match = (j > 0 && j < chain_len - 1);
                        break;
                    case PINNING_ROOT:
                        mode_match = (j == chain_len - 1);
                        break;
                    case PINNING_PUBLIC_KEY:
                    case PINNING_DISABLED:
                        mode_match = true;
                        break;
                }
                
                if (mode_match) {
                    pin_matched = true;
                    break;
                }
            }
        }
        
        if (pin_matched) break;
    }
    
    if (!found_pin) {
        // No pins for this hostname - allow if pinning not strictly enforced
        return SC_SUCCESS;
    }
    
    if (!pin_matched) {
        return SC_ERROR_PINNING;
    }
    
    return SC_SUCCESS;
}

SCError sc_connection_set_pin_store(SecureConnection* conn, CertificatePinStore* store) {
    if (!conn) {
        return SC_ERROR_INVALID_PARAM;
    }
    
    conn->pin_store = store;
    return SC_SUCCESS;
}

void sc_pin_store_destroy(CertificatePinStore* store) {
    if (store) {
        secure_memzero(store, sizeof(CertificatePinStore));
    }
}

/* ============================================================================
 * MUTUAL TLS (mTLS)
 * ============================================================================ */

SCError sc_mtls_load_client_cert(ClientCertificate* client_cert,
                                  const uint8_t* cert_pem, size_t cert_len,
                                  const uint8_t* key_pem, size_t key_len,
                                  const char* password) {
    if (!client_cert || !cert_pem || !key_pem) {
        return SC_ERROR_INVALID_PARAM;
    }
    
    if (cert_len > SC_MAX_CERT_PEM_SIZE || key_len > SC_MAX_CERT_PEM_SIZE) {
        return SC_ERROR_INVALID_PARAM;
    }
    
    memset(client_cert, 0, sizeof(ClientCertificate));
    
    memcpy(client_cert->certificate, cert_pem, cert_len);
    client_cert->certificate_len = cert_len;
    
    memcpy(client_cert->private_key, key_pem, key_len);
    client_cert->private_key_len = key_len;
    
    if (password) {
        strncpy(client_cert->key_password, password, sizeof(client_cert->key_password) - 1);
    }
    
    client_cert->is_loaded = true;
    
    return SC_SUCCESS;
}

SCError sc_connection_set_client_cert(SecureConnection* conn, ClientCertificate* client_cert) {
    if (!conn) {
        return SC_ERROR_INVALID_PARAM;
    }
    
    conn->client_credentials = client_cert;
    return SC_SUCCESS;
}

CertificateStatus sc_mtls_verify_client(const CertificateInfo* client_cert_info,
                                         const CertificateInfo* trusted_cas, size_t ca_count) {
    if (!client_cert_info) {
        return CERT_UNTRUSTED;
    }
    
    uint64_t current_time = get_current_time();
    
    // Check expiration
    if (current_time > client_cert_info->not_after) {
        return CERT_EXPIRED;
    }
    
    if (current_time < client_cert_info->not_before) {
        return CERT_NOT_YET_VALID;
    }
    
    // Verify against trusted CAs
    if (trusted_cas && ca_count > 0) {
        bool issuer_found = false;
        
        for (size_t i = 0; i < ca_count; i++) {
            if (strcmp(client_cert_info->issuer, trusted_cas[i].subject) == 0) {
                issuer_found = true;
                break;
            }
        }
        
        if (!issuer_found) {
            return CERT_UNTRUSTED;
        }
    }
    
    return CERT_VALID;
}

void sc_mtls_clear_client_cert(ClientCertificate* client_cert) {
    if (client_cert) {
        secure_memzero(client_cert, sizeof(ClientCertificate));
    }
}

/* ============================================================================
 * CERTIFICATE UTILITIES
 * ============================================================================ */

SCError sc_cert_parse(const uint8_t* pem_data, size_t pem_len, CertificateInfo* cert_info) {
    if (!pem_data || pem_len == 0 || !cert_info) {
        return SC_ERROR_INVALID_PARAM;
    }
    
    memset(cert_info, 0, sizeof(CertificateInfo));
    
    // In a real implementation, this would parse the X.509 certificate
    // For educational purposes, we set placeholder values
    
    strncpy(cert_info->subject, "CN=example.com", sizeof(cert_info->subject) - 1);
    strncpy(cert_info->issuer, "CN=Example CA", sizeof(cert_info->issuer) - 1);
    strncpy(cert_info->serial_number, "1234567890ABCDEF", sizeof(cert_info->serial_number) - 1);
    
    // Calculate fingerprint
    sha256_hash(pem_data, pem_len, cert_info->fingerprint_sha256);
    
    cert_info->not_before = get_current_time() - (365 * 24 * 60 * 60); // 1 year ago
    cert_info->not_after = get_current_time() + (365 * 24 * 60 * 60);  // 1 year from now
    cert_info->is_ca = false;
    cert_info->key_size = 2048;
    strncpy(cert_info->key_algorithm, "RSA", sizeof(cert_info->key_algorithm) - 1);
    strncpy(cert_info->signature_algorithm, "SHA256withRSA", sizeof(cert_info->signature_algorithm) - 1);
    
    return SC_SUCCESS;
}

SCError sc_cert_fingerprint(const uint8_t* pem_data, size_t pem_len, uint8_t* fingerprint) {
    if (!pem_data || pem_len == 0 || !fingerprint) {
        return SC_ERROR_INVALID_PARAM;
    }
    
    sha256_hash(pem_data, pem_len, fingerprint);
    
    return SC_SUCCESS;
}

CertificateStatus sc_cert_validate(const CertificateInfo* cert_info,
                                   const char* hostname, uint64_t current_time) {
    if (!cert_info) {
        return CERT_UNTRUSTED;
    }
    
    // Check time validity
    if (current_time > cert_info->not_after) {
        return CERT_EXPIRED;
    }
    
    if (current_time < cert_info->not_before) {
        return CERT_NOT_YET_VALID;
    }
    
    // Check hostname if provided
    if (hostname && strlen(hostname) > 0) {
        // Simple CN matching (real implementation would check SANs too)
        char expected_cn[SC_MAX_HOSTNAME_LEN + 4];
        snprintf(expected_cn, sizeof(expected_cn), "CN=%s", hostname);
        
        if (strstr(cert_info->subject, expected_cn) == NULL) {
            // Check for wildcard
            char wildcard_cn[SC_MAX_HOSTNAME_LEN + 5];
            const char* dot = strchr(hostname, '.');
            if (dot) {
                snprintf(wildcard_cn, sizeof(wildcard_cn), "CN=*%s", dot);
                if (strstr(cert_info->subject, wildcard_cn) == NULL) {
                    return CERT_HOSTNAME_MISMATCH;
                }
            } else {
                return CERT_HOSTNAME_MISMATCH;
            }
        }
    }
    
    // Check key strength
    if (cert_info->key_size < 2048) {
        return CERT_WEAK_SIGNATURE;
    }
    
    return CERT_VALID;
}

CertificateStatus sc_cert_verify_chain(const CertificateInfo* cert_chain, size_t chain_len,
                                        const CertificateInfo* trusted_roots, size_t root_count) {
    if (!cert_chain || chain_len == 0) {
        return CERT_UNTRUSTED;
    }
    
    uint64_t current_time = get_current_time();
    
    // Verify each certificate in chain
    for (size_t i = 0; i < chain_len; i++) {
        // Check expiration
        if (current_time > cert_chain[i].not_after) {
            return CERT_EXPIRED;
        }
        
        if (current_time < cert_chain[i].not_before) {
            return CERT_NOT_YET_VALID;
        }
        
        // Verify issuer chain (except for last which should be root)
        if (i < chain_len - 1) {
            if (strcmp(cert_chain[i].issuer, cert_chain[i + 1].subject) != 0) {
                return CERT_UNTRUSTED;
            }
        }
    }
    
    // Verify root against trusted roots
    if (trusted_roots && root_count > 0) {
        const CertificateInfo* chain_root = &cert_chain[chain_len - 1];
        bool root_trusted = false;
        
        for (size_t i = 0; i < root_count; i++) {
            if (fingerprint_equal(chain_root->fingerprint_sha256, 
                                  trusted_roots[i].fingerprint_sha256)) {
                root_trusted = true;
                break;
            }
        }
        
        if (!root_trusted) {
            return CERT_UNTRUSTED;
        }
    }
    
    return CERT_VALID;
}

/* ============================================================================
 * SESSION MANAGEMENT
 * ============================================================================ */

SCError sc_session_export(const SecureConnection* conn, TLSSession* session) {
    if (!conn || !session) {
        return SC_ERROR_INVALID_PARAM;
    }
    
    if (!conn->session.is_resumable) {
        return SC_ERROR_SESSION_EXPIRED;
    }
    
    memcpy(session, &conn->session, sizeof(TLSSession));
    
    return SC_SUCCESS;
}

SCError sc_session_resume(SecureConnection* conn, const TLSSession* session) {
    if (!conn || !session) {
        return SC_ERROR_INVALID_PARAM;
    }
    
    if (!sc_session_is_valid(session)) {
        return SC_ERROR_SESSION_EXPIRED;
    }
    
    // Copy session data
    memcpy(&conn->session, session, sizeof(TLSSession));
    
    // Derive new keys from resumed session
    SCError err = sc_derive_keys_tls12(conn->session.master_secret,
                                       conn->session.client_random,
                                       conn->session.server_random,
                                       &conn->keys);
    
    return err;
}

bool sc_session_is_valid(const TLSSession* session) {
    if (!session) return false;
    
    uint64_t current_time = get_current_time();
    
    return (session->expiration_time > current_time) && session->is_resumable;
}

void sc_session_invalidate(TLSSession* session) {
    if (session) {
        secure_memzero(session->master_secret, SC_MASTER_SECRET_SIZE);
        session->is_resumable = false;
        session->expiration_time = 0;
    }
}

/* ============================================================================
 * KEY DERIVATION
 * ============================================================================ */

SCError sc_derive_keys_tls12(const uint8_t* master_secret,
                              const uint8_t* client_random,
                              const uint8_t* server_random,
                              ChannelKeys* keys) {
    if (!master_secret || !client_random || !server_random || !keys) {
        return SC_ERROR_INVALID_PARAM;
    }
    
    // Build seed: server_random + client_random
    uint8_t seed[SC_TLS_RANDOM_SIZE * 2];
    memcpy(seed, server_random, SC_TLS_RANDOM_SIZE);
    memcpy(seed + SC_TLS_RANDOM_SIZE, client_random, SC_TLS_RANDOM_SIZE);
    
    // Key block size: 2 * (key_size + iv_size)
    size_t key_block_size = 2 * (SC_AES_KEY_SIZE + SC_AES_IV_SIZE);
    uint8_t* key_block = (uint8_t*)malloc(key_block_size);
    if (!key_block) {
        return SC_ERROR_MEMORY;
    }
    
    // Expand key block using PRF
    if (!tls12_prf(master_secret, SC_MASTER_SECRET_SIZE,
                   TLS12_KEY_EXPANSION_LABEL, seed, sizeof(seed),
                   key_block, key_block_size)) {
        free(key_block);
        return SC_ERROR_HANDSHAKE;
    }
    
    // Extract keys
    size_t offset = 0;
    
    memcpy(keys->client_write_key, key_block + offset, SC_AES_KEY_SIZE);
    offset += SC_AES_KEY_SIZE;
    
    memcpy(keys->server_write_key, key_block + offset, SC_AES_KEY_SIZE);
    offset += SC_AES_KEY_SIZE;
    
    memcpy(keys->client_write_iv, key_block + offset, SC_AES_IV_SIZE);
    offset += SC_AES_IV_SIZE;
    
    memcpy(keys->server_write_iv, key_block + offset, SC_AES_IV_SIZE);
    
    // Initialize sequence numbers
    keys->client_seq_num = 0;
    keys->server_seq_num = 0;
    
    // Clear temporary data
    secure_memzero(key_block, key_block_size);
    secure_memzero(seed, sizeof(seed));
    free(key_block);
    
    return SC_SUCCESS;
}

SCError sc_derive_keys_tls13(const uint8_t* shared_secret, size_t secret_len,
                              const uint8_t* transcript_hash,
                              ChannelKeys* keys) {
    if (!shared_secret || !transcript_hash || !keys) {
        return SC_ERROR_INVALID_PARAM;
    }
    
    // TLS 1.3 uses HKDF
    uint8_t early_secret[32];
    uint8_t handshake_secret[32];
    uint8_t derived[32];
    
    // Early Secret = HKDF-Extract(0, 0)
    uint8_t zero_ikm[32] = {0};
    hkdf_extract(NULL, 0, zero_ikm, 32, early_secret);
    
    // Derive
    hkdf_expand(early_secret, 32, (const uint8_t*)TLS13_DERIVED_LABEL, 
                strlen(TLS13_DERIVED_LABEL), derived, 32);
    
    // Handshake Secret = HKDF-Extract(Derived, ECDHE)
    hkdf_extract(derived, 32, shared_secret, secret_len, handshake_secret);
    
    // Client Handshake Traffic Secret
    uint8_t client_secret[32];
    uint8_t info[64];
    size_t info_len = snprintf((char*)info, sizeof(info), "%s", TLS13_CLIENT_HANDSHAKE_LABEL);
    memcpy(info + info_len, transcript_hash, 32);
    info_len += 32;
    
    hkdf_expand(handshake_secret, 32, info, info_len, client_secret, 32);
    
    // Server Handshake Traffic Secret
    uint8_t server_secret[32];
    info_len = snprintf((char*)info, sizeof(info), "%s", TLS13_SERVER_HANDSHAKE_LABEL);
    memcpy(info + info_len, transcript_hash, 32);
    info_len += 32;
    
    hkdf_expand(handshake_secret, 32, info, info_len, server_secret, 32);
    
    // Derive actual keys from traffic secrets
    hkdf_expand(client_secret, 32, (const uint8_t*)"key", 3, keys->client_write_key, SC_AES_KEY_SIZE);
    hkdf_expand(client_secret, 32, (const uint8_t*)"iv", 2, keys->client_write_iv, SC_AES_IV_SIZE);
    hkdf_expand(server_secret, 32, (const uint8_t*)"key", 3, keys->server_write_key, SC_AES_KEY_SIZE);
    hkdf_expand(server_secret, 32, (const uint8_t*)"iv", 2, keys->server_write_iv, SC_AES_IV_SIZE);
    
    keys->client_seq_num = 0;
    keys->server_seq_num = 0;
    
    // Clear sensitive data
    secure_memzero(early_secret, 32);
    secure_memzero(handshake_secret, 32);
    secure_memzero(derived, 32);
    secure_memzero(client_secret, 32);
    secure_memzero(server_secret, 32);
    
    return SC_SUCCESS;
}

/* ============================================================================
 * ERROR HANDLING
 * ============================================================================ */

const char* sc_error_string(SCError error) {
    switch (error) {
        case SC_SUCCESS: return "Success";
        case SC_ERROR_INVALID_PARAM: return "Invalid parameter";
        case SC_ERROR_MEMORY: return "Memory allocation failed";
        case SC_ERROR_CONNECTION: return "Connection failed";
        case SC_ERROR_HANDSHAKE: return "TLS handshake failed";
        case SC_ERROR_CERTIFICATE: return "Certificate validation failed";
        case SC_ERROR_PINNING: return "Certificate pinning failed";
        case SC_ERROR_EXPIRED: return "Certificate expired";
        case SC_ERROR_REVOKED: return "Certificate revoked";
        case SC_ERROR_HOSTNAME_MISMATCH: return "Hostname verification failed";
        case SC_ERROR_UNTRUSTED_ROOT: return "Untrusted root CA";
        case SC_ERROR_CIPHER_SUITE: return "No compatible cipher suite";
        case SC_ERROR_PROTOCOL_VERSION: return "Protocol version mismatch";
        case SC_ERROR_MUTUAL_AUTH: return "Mutual authentication failed";
        case SC_ERROR_SESSION_EXPIRED: return "Session expired";
        case SC_ERROR_ENCRYPTION: return "Encryption failed";
        case SC_ERROR_DECRYPTION: return "Decryption failed";
        case SC_ERROR_INTEGRITY: return "Data integrity check failed";
        case SC_ERROR_NOT_INITIALIZED: return "Module not initialized";
        case SC_ERROR_ALREADY_CONNECTED: return "Already connected";
        case SC_ERROR_NOT_CONNECTED: return "Not connected";
        default: return "Unknown error";
    }
}

SCError sc_get_last_error(const SecureConnection* conn) {
    if (!conn) return SC_ERROR_INVALID_PARAM;
    return conn->last_error;
}

const char* sc_get_error_message(const SecureConnection* conn) {
    if (!conn) return "Invalid connection";
    if (conn->error_message[0] != '\0') {
        return conn->error_message;
    }
    return sc_error_string(conn->last_error);
}

/* ============================================================================
 * CONFIGURATION UTILITIES
 * ============================================================================ */

SCError sc_config_default(TLSConfig* config) {
    if (!config) {
        return SC_ERROR_INVALID_PARAM;
    }
    
    memset(config, 0, sizeof(TLSConfig));
    
    config->min_version = TLS_VERSION_1_2;
    config->max_version = TLS_VERSION_1_3;
    
    // Default cipher suites (in preference order)
    config->preferred_ciphers[0] = CIPHER_TLS_AES_256_GCM_SHA384;
    config->preferred_ciphers[1] = CIPHER_TLS_AES_128_GCM_SHA256;
    config->preferred_ciphers[2] = CIPHER_TLS_CHACHA20_POLY1305_SHA256;
    config->preferred_ciphers[3] = CIPHER_TLS_ECDHE_RSA_AES_256_GCM_SHA384;
    config->cipher_count = 4;
    
    config->verify_server_cert = true;
    config->require_mutual_auth = false;
    config->handshake_timeout_ms = 30000; // 30 seconds
    config->session_timeout_sec = 3600;   // 1 hour
    config->enable_session_resumption = true;
    config->enable_sct_verification = false;
    config->enable_ocsp_stapling = false;
    
    return SC_SUCCESS;
}

SCError sc_config_strict(TLSConfig* config) {
    if (!config) {
        return SC_ERROR_INVALID_PARAM;
    }
    
    memset(config, 0, sizeof(TLSConfig));
    
    // TLS 1.3 only
    config->min_version = TLS_VERSION_1_3;
    config->max_version = TLS_VERSION_1_3;
    
    // Only strongest ciphers
    config->preferred_ciphers[0] = CIPHER_TLS_AES_256_GCM_SHA384;
    config->preferred_ciphers[1] = CIPHER_TLS_CHACHA20_POLY1305_SHA256;
    config->cipher_count = 2;
    
    config->verify_server_cert = true;
    config->require_mutual_auth = false;
    config->handshake_timeout_ms = 10000; // 10 seconds
    config->session_timeout_sec = 1800;   // 30 minutes
    config->enable_session_resumption = true;
    config->enable_sct_verification = true;
    config->enable_ocsp_stapling = true;
    
    return SC_SUCCESS;
}

SCError sc_config_set_min_version(TLSConfig* config, TLSVersion version) {
    if (!config) {
        return SC_ERROR_INVALID_PARAM;
    }
    
    if (version < TLS_VERSION_1_0 || version > TLS_VERSION_1_3) {
        return SC_ERROR_PROTOCOL_VERSION;
    }
    
    config->min_version = version;
    
    if (config->max_version < version) {
        config->max_version = version;
    }
    
    return SC_SUCCESS;
}

SCError sc_config_set_verify(TLSConfig* config, bool enable) {
    if (!config) {
        return SC_ERROR_INVALID_PARAM;
    }
    
    config->verify_server_cert = enable;
    return SC_SUCCESS;
}

SCError sc_config_set_mtls(TLSConfig* config, bool enable) {
    if (!config) {
        return SC_ERROR_INVALID_PARAM;
    }
    
    config->require_mutual_auth = enable;
    return SC_SUCCESS;
}

/* ============================================================================
 * SELF-TEST
 * ============================================================================ */

SCError sc_self_test(void) {
    SCError result;
    
    // Test key derivation
    result = sc_test_key_derivation();
    if (result != SC_SUCCESS) {
        return result;
    }
    
    // Test certificate utilities
    result = sc_test_cert_utils();
    if (result != SC_SUCCESS) {
        return result;
    }
    
    return SC_SUCCESS;
}

SCError sc_test_key_derivation(void) {
    // Test TLS 1.2 PRF
    uint8_t master_secret[48];
    uint8_t client_random[32];
    uint8_t server_random[32];
    ChannelKeys keys;
    
    // Initialize with test vectors
    memset(master_secret, 0x01, sizeof(master_secret));
    memset(client_random, 0x02, sizeof(client_random));
    memset(server_random, 0x03, sizeof(server_random));
    
    SCError err = sc_derive_keys_tls12(master_secret, client_random, server_random, &keys);
    if (err != SC_SUCCESS) {
        return err;
    }
    
    // Verify keys are not all zeros
    uint8_t zero_key[32] = {0};
    if (memcmp(keys.client_write_key, zero_key, 32) == 0) {
        return SC_ERROR_HANDSHAKE;
    }
    
    // Test TLS 1.3 key derivation
    uint8_t shared_secret[32];
    uint8_t transcript_hash[32];
    
    memset(shared_secret, 0x04, sizeof(shared_secret));
    memset(transcript_hash, 0x05, sizeof(transcript_hash));
    
    err = sc_derive_keys_tls13(shared_secret, 32, transcript_hash, &keys);
    if (err != SC_SUCCESS) {
        return err;
    }
    
    if (memcmp(keys.client_write_key, zero_key, 32) == 0) {
        return SC_ERROR_HANDSHAKE;
    }
    
    // Clear sensitive data
    secure_memzero(master_secret, sizeof(master_secret));
    secure_memzero(&keys, sizeof(keys));
    
    return SC_SUCCESS;
}

SCError sc_test_cert_utils(void) {
    // Test certificate fingerprint
    const uint8_t test_cert[] = "-----BEGIN CERTIFICATE-----\nTEST\n-----END CERTIFICATE-----";
    uint8_t fingerprint[32];
    
    SCError err = sc_cert_fingerprint(test_cert, sizeof(test_cert) - 1, fingerprint);
    if (err != SC_SUCCESS) {
        return err;
    }
    
    // Verify fingerprint is not all zeros
    uint8_t zero_fp[32] = {0};
    if (memcmp(fingerprint, zero_fp, 32) == 0) {
        return SC_ERROR_CERTIFICATE;
    }
    
    // Test certificate parsing
    CertificateInfo cert_info;
    err = sc_cert_parse(test_cert, sizeof(test_cert) - 1, &cert_info);
    if (err != SC_SUCCESS) {
        return err;
    }
    
    // Test pin store
    CertificatePinStore store;
    err = sc_pin_store_create(&store);
    if (err != SC_SUCCESS) {
        return err;
    }
    
    err = sc_pin_add(&store, "example.com", fingerprint, PINNING_LEAF, false);
    if (err != SC_SUCCESS) {
        return err;
    }
    
    if (store.pin_count != 1) {
        return SC_ERROR_INVALID_PARAM;
    }
    
    sc_pin_store_destroy(&store);
    
    // Test configuration
    TLSConfig config;
    err = sc_config_default(&config);
    if (err != SC_SUCCESS) {
        return err;
    }
    
    if (config.min_version != TLS_VERSION_1_2) {
        return SC_ERROR_INVALID_PARAM;
    }
    
    err = sc_config_strict(&config);
    if (err != SC_SUCCESS) {
        return err;
    }
    
    if (config.min_version != TLS_VERSION_1_3) {
        return SC_ERROR_INVALID_PARAM;
    }
    
    return SC_SUCCESS;
}
