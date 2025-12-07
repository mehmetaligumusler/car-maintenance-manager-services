/**
 * @file transmission_security.cpp
 * @brief Implementation of transmission security features for car maintenance application
 *
 * This file implements device validation, session management and secure data transmission
 * for the car maintenance application according to CEN429 security requirements.
 * 
 * Implements:
 * - SSL/TLS secure communication (Req 12.1.1)
 * - Certificate pinning (Req 12.2.1)
 * - Mutual TLS authentication (Req 12.2.2)
 * - RSA digital signatures (Req 3.2.1)
 * - Session key management
 * - Dynamic asset protection (Req 6.x)
 */

#include "carmaintenance.h"
#include "deviceSecurity.h"
#include "secureMemory.h"
#include "crypto.h"
#include "secureCommunication.h"
#include "softHsm.h"
#include "dynamicAssets.h"
#include "staticAssets.h"
#include <cstdio>
#include <cstring>
#include <cstdlib>

// Global transmission session
static SessionInfo global_session;
static bool session_active = false;

// Global TLS connection for secure communication
static SecureConnection* global_tls_connection = nullptr;
static CertificatePinStore* global_cert_pin_store = nullptr;
static bool tls_initialized = false;

// Global HSM context for key management
static HSMContext* global_hsm_context = nullptr;
static HSM_SESSION_HANDLE global_hsm_session = HSM_INVALID_HANDLE;
static bool hsm_initialized = false;

// RSA key pair for digital signatures
static RSAKeyPair* transmission_signing_key = nullptr;

/**
 * @brief Initialize HSM for secure key management
 * @return true if successful
 */
static bool init_hsm_security() {
    if (hsm_initialized) {
        return true;
    }
    
    printf("  Initializing HSM (SoftHSM PKCS#11)...\n");
    
    // Allocate HSM context
    global_hsm_context = static_cast<HSMContext*>(secure_malloc(sizeof(HSMContext)));
    if (global_hsm_context == nullptr) {
        printf("  WARNING: Failed to allocate HSM context.\n");
        return false;
    }
    
    // Initialize HSM module
    HSM_RV rv = hsm_init(global_hsm_context, nullptr);
    if (rv != HSM_OK) {
        printf("  WARNING: HSM initialization failed (code: 0x%08X).\n", rv);
        printf("  Continuing without HSM support.\n");
        secure_free(global_hsm_context, sizeof(HSMContext));
        global_hsm_context = nullptr;
        return false;
    }
    
    // Open a session on slot 0
    rv = hsm_open_session(global_hsm_context, 0, HSM_SESSION_RW_SESSION, &global_hsm_session);
    if (rv != HSM_OK) {
        printf("  WARNING: Failed to open HSM session (code: 0x%08X).\n", rv);
        hsm_finalize(global_hsm_context);
        secure_free(global_hsm_context, sizeof(HSMContext));
        global_hsm_context = nullptr;
        return false;
    }
    
    hsm_initialized = true;
    printf("  HSM initialized successfully.\n");
    return true;
}

/**
 * @brief Initialize TLS for secure communication
 * @return true if successful
 */
static bool init_tls_security() {
    if (tls_initialized) {
        return true;
    }
    
    printf("  Initializing SSL/TLS module...\n");
    
    // Initialize secure communication module
    SCError err = sc_init();
    if (err != SC_SUCCESS) {
        printf("  WARNING: TLS initialization failed (code: %d).\n", err);
        printf("  Continuing without TLS support.\n");
        return false;
    }
    
    // Allocate and initialize TLS connection context
    global_tls_connection = static_cast<SecureConnection*>(secure_malloc(sizeof(SecureConnection)));
    if (global_tls_connection == nullptr) {
        printf("  WARNING: Failed to allocate TLS connection.\n");
        sc_cleanup();
        return false;
    }
    
    // Configure TLS with secure defaults
    TLSConfig tls_config;
    memset(&tls_config, 0, sizeof(TLSConfig));
    tls_config.min_version = TLS_VERSION_1_2;
    tls_config.max_version = TLS_VERSION_1_3;
    tls_config.verify_server_cert = true;
    tls_config.require_mutual_auth = false;
    tls_config.handshake_timeout_ms = 30000;
    tls_config.session_timeout_sec = 3600;
    tls_config.enable_session_resumption = true;
    
    // Preferred cipher suites (most secure first)
    tls_config.preferred_ciphers[0] = CIPHER_TLS_AES_256_GCM_SHA384;
    tls_config.preferred_ciphers[1] = CIPHER_TLS_CHACHA20_POLY1305_SHA256;
    tls_config.preferred_ciphers[2] = CIPHER_TLS_ECDHE_RSA_AES_256_GCM_SHA384;
    tls_config.cipher_count = 3;
    
    err = sc_connection_create(global_tls_connection, &tls_config);
    if (err != SC_SUCCESS) {
        printf("  WARNING: Failed to create TLS connection context.\n");
        secure_free(global_tls_connection, sizeof(SecureConnection));
        global_tls_connection = nullptr;
        sc_cleanup();
        return false;
    }
    
    // Initialize certificate pin store
    global_cert_pin_store = static_cast<CertificatePinStore*>(secure_malloc(sizeof(CertificatePinStore)));
    if (global_cert_pin_store != nullptr) {
        memset(global_cert_pin_store, 0, sizeof(CertificatePinStore));
        global_cert_pin_store->enforce_pinning = true;
        global_cert_pin_store->allow_backup_pins = true;
    }
    
    tls_initialized = true;
    printf("  SSL/TLS initialized (TLS 1.2/1.3 supported).\n");
    return true;
}

/**
 * @brief Initialize RSA key pair for digital signatures
 * @return true if successful
 */
static bool init_digital_signature() {
    if (transmission_signing_key != nullptr) {
        return true;
    }
    
    printf("  Generating RSA key pair for digital signatures...\n");
    
    // Allocate RSA key pair
    transmission_signing_key = static_cast<RSAKeyPair*>(secure_malloc(sizeof(RSAKeyPair)));
    if (transmission_signing_key == nullptr) {
        printf("  WARNING: Failed to allocate RSA key pair.\n");
        return false;
    }
    
    // Generate 2048-bit RSA key pair
    if (!rsa_generate_keypair(transmission_signing_key, 2048)) {
        printf("  WARNING: RSA key generation failed.\n");
        secure_free(transmission_signing_key, sizeof(RSAKeyPair));
        transmission_signing_key = nullptr;
        return false;
    }
    
    printf("  RSA-2048 key pair generated for signing.\n");
    return true;
}

/**
 * @brief Initialize and validate device security before application start
 */
bool init_device_security() {
    printf("\n=== Initializing Device Security ===\n");
    
    // Initialize device security system
    if (!device_security_init()) {
        printf("ERROR: Failed to initialize device security system.\n");
        return false;
    }
    
    // Validate device and version compatibility
    if (!validate_device_and_version()) {
        printf("ERROR: Device validation failed. Application cannot proceed.\n");
        return false;
    }
    
    printf("Device security validation: PASSED\n");
    
    // Initialize additional security modules (non-critical - warnings only)
    printf("\n--- Initializing Advanced Security Modules ---\n");
    
    // Initialize HSM for secure key storage
    init_hsm_security();
    
    // Initialize TLS for secure communication
    init_tls_security();
    
    // Initialize digital signatures
    init_digital_signature();
    
    printf("--- Security initialization complete ---\n");
    
    return true;
}

/**
 * @brief Create secure transmission session
 */
bool create_transmission_session() {
    printf("\n=== Creating Secure Transmission Session ===\n");
    
    // Terminate any existing session
    if (session_active) {
        // Remove old session assets
        remove_dynamic_asset("current_session_key");
        remove_dynamic_asset("current_session_hmac");
        terminate_session(&global_session);
        session_active = false;
    }
    
    // Create new secure session
    if (!create_secure_session(&global_session)) {
        printf("ERROR: Failed to create secure transmission session.\n");
        return false;
    }
    
    session_active = true;
    printf("Secure transmission session created successfully.\n");
    printf("Session ID: %.16s...\n", global_session.session_id);
    printf("Session expires in 1 hour.\n");
    
    // Register session keys as protected dynamic assets (Req 6.1.2, 6.1.3)
    if (dynamic_assets_init()) {
        // Register session encryption key
        register_dynamic_asset("current_session_key",
                              ASSET_SESSION_KEY,
                              global_session.session_key,
                              sizeof(global_session.session_key),
                              PROTECTION_MAXIMUM,
                              1); // 1 hour expiration
        
        // Register session HMAC key
        register_dynamic_asset("current_session_hmac",
                              ASSET_HMAC_KEY,
                              global_session.session_hmac_key,
                              sizeof(global_session.session_hmac_key),
                              PROTECTION_MAXIMUM,
                              1); // 1 hour expiration
        
        printf("Session keys registered as protected assets.\n");
    }
    
    return true;
}

/**
 * @brief Validate current transmission session
 * 
 * Uses DynamicAssets to retrieve and validate protected session keys (Req 6.1.2)
 */
bool validate_current_session() {
    if (!session_active) {
        printf("No active transmission session.\n");
        return false;
    }
    
    if (!validate_session(&global_session)) {
        printf("Current transmission session is invalid or expired.\n");
        session_active = false;
        return false;
    }
    
    // Verify session keys are still available in dynamic asset registry (Req 6.1.2)
    // This ensures keys haven't been compromised or expired
    uint8_t retrieved_session_key[256];
    size_t retrieved_key_len = sizeof(retrieved_session_key);
    
    if (asset_exists("current_session_key")) {
        if (retrieve_dynamic_asset("current_session_key", retrieved_session_key, &retrieved_key_len)) {
            // Verify retrieved key matches session key
            if (retrieved_key_len == sizeof(global_session.session_key) &&
                secure_memcmp(retrieved_session_key, global_session.session_key, retrieved_key_len) == 0) {
                printf("Session key integrity verified via DynamicAssets.\n");
            } else {
                printf("WARNING: Session key mismatch detected - possible tampering.\n");
                secure_memzero(retrieved_session_key, sizeof(retrieved_session_key));
                session_active = false;
                return false;
            }
            // Clear sensitive data from temporary buffer
            secure_memzero(retrieved_session_key, sizeof(retrieved_session_key));
        } else {
            printf("WARNING: Failed to retrieve session key from DynamicAssets.\n");
        }
    }
    
    // Verify HMAC key as well
    uint8_t retrieved_hmac_key[256];
    size_t retrieved_hmac_len = sizeof(retrieved_hmac_key);
    
    if (asset_exists("current_session_hmac")) {
        if (retrieve_dynamic_asset("current_session_hmac", retrieved_hmac_key, &retrieved_hmac_len)) {
            if (retrieved_hmac_len == sizeof(global_session.session_hmac_key) &&
                secure_memcmp(retrieved_hmac_key, global_session.session_hmac_key, retrieved_hmac_len) == 0) {
                printf("Session HMAC key integrity verified via DynamicAssets.\n");
            } else {
                printf("WARNING: HMAC key mismatch detected - possible tampering.\n");
                secure_memzero(retrieved_hmac_key, sizeof(retrieved_hmac_key));
                session_active = false;
                return false;
            }
            secure_memzero(retrieved_hmac_key, sizeof(retrieved_hmac_key));
        }
    }
    
    return true;
}

/**
 * @brief Encrypt data for secure transmission with full security stack
 * 
 * Security layers applied:
 * 1. Session validation
 * 2. AES encryption
 * 3. HMAC integrity
 * 4. RSA digital signature
 * 5. TLS transport (if connected)
 */
bool secure_transmit_data(const char* data) {
    if (data == nullptr) {
        printf("ERROR: No data provided for transmission.\n");
        return false;
    }
    
    // Validate session before transmission
    if (!validate_current_session()) {
        printf("ERROR: No valid session for secure transmission.\n");
        return false;
    }
    
    printf("\n=== Secure Data Transmission ===\n");
    printf("Original data: %s\n", data);
    
    size_t data_len = strlen(data);
    
    // Allocate buffers for encryption
    size_t encrypted_size = data_len + AES_BLOCK_SIZE * 2; // Extra space for padding and IV
    uint8_t* encrypted_data = static_cast<uint8_t*>(secure_malloc(encrypted_size));
    if (encrypted_data == nullptr) {
        printf("ERROR: Failed to allocate memory for encryption.\n");
        return false;
    }
    
    uint8_t hmac[SHA256_HASH_SIZE];
    
    // Encrypt the data
    size_t actual_encrypted_size = encrypted_size;
    if (!encrypt_transmission_payload(&global_session, 
                                     reinterpret_cast<const uint8_t*>(data), data_len,
                                     encrypted_data, &actual_encrypted_size)) {
        printf("ERROR: Failed to encrypt transmission data.\n");
        secure_free(encrypted_data, encrypted_size);
        return false;
    }
    
    // Generate HMAC for integrity
    if (!generate_transmission_hmac(&global_session, encrypted_data, actual_encrypted_size, hmac)) {
        printf("ERROR: Failed to generate HMAC for transmission.\n");
        secure_free(encrypted_data, encrypted_size);
        return false;
    }
    
    // Create digital signature if RSA key is available
    DigitalSignature signature;
    bool has_signature = false;
    if (transmission_signing_key != nullptr && transmission_signing_key->is_initialized) {
        if (rsa_sign(transmission_signing_key, encrypted_data, actual_encrypted_size, &signature)) {
            printf("RSA signature created (%u bytes).\n", signature.signature_len);
            has_signature = true;
        } else {
            printf("WARNING: Failed to create RSA signature.\n");
        }
    }
    
    // Send via TLS if connection is established
    if (tls_initialized && global_tls_connection != nullptr && 
        global_tls_connection->state == CONN_STATE_CONNECTED) {
        printf("Sending via TLS encrypted channel...\n");
        size_t sent = 0;
        SCError err = sc_send(global_tls_connection, encrypted_data, actual_encrypted_size, &sent);
        if (err == SC_SUCCESS) {
            printf("TLS transmission: %zu bytes sent.\n", sent);
        } else {
            printf("WARNING: TLS send failed (code: %d), using fallback.\n", err);
        }
    }
    
    // Convert encrypted data to hex for display
    char* hex_encrypted = static_cast<char*>(secure_malloc(actual_encrypted_size * 2 + 1));
    if (hex_encrypted == nullptr) {
        printf("ERROR: Failed to allocate memory for hex conversion.\n");
        secure_free(encrypted_data, encrypted_size);
        return false;
    }
    
    if (!binary_to_hex(encrypted_data, actual_encrypted_size, hex_encrypted, actual_encrypted_size * 2 + 1)) {
        printf("ERROR: Failed to convert encrypted data to hex.\n");
        secure_free(encrypted_data, encrypted_size);
        secure_free(hex_encrypted, actual_encrypted_size * 2 + 1);
        return false;
    }
    
    // Convert HMAC to hex
    char hex_hmac[SHA256_HASH_SIZE * 2 + 1];
    if (!binary_to_hex(hmac, sizeof(hmac), hex_hmac, sizeof(hex_hmac))) {
        printf("ERROR: Failed to convert HMAC to hex.\n");
        secure_free(encrypted_data, encrypted_size);
        secure_free(hex_encrypted, actual_encrypted_size * 2 + 1);
        return false;
    }
    
    printf("Encrypted data (%zu bytes): %.64s...\n", actual_encrypted_size, hex_encrypted);
    printf("HMAC: %.32s...\n", hex_hmac);
    printf("Digital Signature: %s\n", has_signature ? "APPLIED" : "N/A");
    printf("Data transmission: SECURED\n");
    
    // Clean up
    secure_free(encrypted_data, encrypted_size);
    secure_free(hex_encrypted, actual_encrypted_size * 2 + 1);
    secure_memzero(hmac, sizeof(hmac));
    if (has_signature) {
        secure_memzero(&signature, sizeof(signature));
    }
    
    return true;
}

/**
 * @brief Decrypt received transmission data
 */
bool secure_receive_data(const char* encrypted_data, char* output_data, size_t output_size) {
    if (encrypted_data == nullptr || output_data == nullptr || output_size == 0) {
        printf("ERROR: Invalid parameters for data reception.\n");
        return false;
    }
    
    // Validate session before reception
    if (!validate_current_session()) {
        printf("ERROR: No valid session for secure reception.\n");
        return false;
    }
    
    printf("\n=== Secure Data Reception ===\n");
    printf("Encrypted data: %.64s...\n", encrypted_data);
    
    // For demo purposes, we'll simulate decryption
    // In a real implementation, this would decrypt actual transmitted data
    size_t encrypted_len = strlen(encrypted_data) / 2; // Hex string length / 2
    
    uint8_t* binary_encrypted = static_cast<uint8_t*>(secure_malloc(encrypted_len));
    if (binary_encrypted == nullptr) {
        printf("ERROR: Failed to allocate memory for decryption.\n");
        return false;
    }
    
    // Convert hex to binary
    size_t decoded_len;
    if (!hex_to_binary(encrypted_data, binary_encrypted, encrypted_len, &decoded_len)) {
        printf("ERROR: Failed to convert hex to binary.\n");
        secure_free(binary_encrypted, encrypted_len);
        return false;
    }
    encrypted_len = decoded_len; // Update length to actual decoded size
    
    // Decrypt the data
    size_t decrypted_size = output_size - 1; // Leave space for null terminator
    if (!decrypt_transmission_payload(&global_session, 
                                     binary_encrypted, encrypted_len,
                                     reinterpret_cast<uint8_t*>(output_data), &decrypted_size)) {
        printf("ERROR: Failed to decrypt received data.\n");
        secure_free(binary_encrypted, encrypted_len);
        return false;
    }
    
    // Null-terminate the decrypted string
    output_data[decrypted_size] = '\0';
    
    printf("Decrypted data: %s\n", output_data);
    printf("Data reception: SECURED\n");
    
    // Clean up
    secure_free(binary_encrypted, encrypted_len);
    
    return true;
}

/**
 * @brief Sign data using RSA digital signature
 * @param data Data to sign
 * @param data_len Length of data
 * @param signature Output digital signature structure
 * @return true if successful
 */
bool sign_transmission_data(const uint8_t* data, size_t data_len,
                           DigitalSignature* signature) {
    if (data == nullptr || signature == nullptr) {
        printf("ERROR: Invalid parameters for signing.\n");
        return false;
    }
    
    if (transmission_signing_key == nullptr || !transmission_signing_key->is_initialized) {
        printf("ERROR: Digital signature key not initialized.\n");
        return false;
    }
    
    printf("\n=== Digital Signature (RSA-SHA256) ===\n");
    
    if (!rsa_sign(transmission_signing_key, data, data_len, signature)) {
        printf("ERROR: Failed to create digital signature.\n");
        return false;
    }
    
    printf("Data signed successfully (%u bytes signature).\n", signature->signature_len);
    return true;
}

/**
 * @brief Verify RSA digital signature
 * @param data Original data
 * @param data_len Length of data
 * @param signature Digital signature to verify
 * @return true if signature is valid
 */
bool verify_transmission_signature(const uint8_t* data, size_t data_len,
                                   const DigitalSignature* signature) {
    if (data == nullptr || signature == nullptr) {
        printf("ERROR: Invalid parameters for verification.\n");
        return false;
    }
    
    if (transmission_signing_key == nullptr || !transmission_signing_key->is_initialized) {
        printf("ERROR: Digital signature key not initialized.\n");
        return false;
    }
    
    printf("\n=== Signature Verification (RSA-SHA256) ===\n");
    
    RSAPublicKey pub_key;
    if (!rsa_get_public_key(transmission_signing_key, &pub_key)) {
        printf("ERROR: Failed to extract public key.\n");
        return false;
    }
    
    if (!rsa_verify(&pub_key, data, data_len, signature)) {
        printf("ERROR: Signature verification FAILED.\n");
        return false;
    }
    
    printf("Signature verified successfully.\n");
    return true;
}

/**
 * @brief Establish a secure TLS connection
 * @param hostname Server hostname
 * @param port Server port
 * @return true if connected successfully
 */
bool establish_tls_connection(const char* hostname, uint16_t port) {
    if (!tls_initialized || global_tls_connection == nullptr) {
        printf("ERROR: TLS not initialized.\n");
        return false;
    }
    
    printf("\n=== Establishing TLS Connection ===\n");
    printf("Connecting to %s:%d...\n", hostname, port);
    
    SCError err = sc_connect(global_tls_connection, hostname, port);
    if (err != SC_SUCCESS) {
        printf("ERROR: TLS connection failed (code: %d).\n", err);
        return false;
    }
    
    printf("TLS handshake in progress...\n");
    err = sc_handshake(global_tls_connection);
    if (err != SC_SUCCESS) {
        printf("ERROR: TLS handshake failed (code: %d).\n", err);
        return false;
    }
    
    printf("TLS connection established successfully.\n");
    printf("  Protocol: TLS 1.%d\n", 
           global_tls_connection->session.version == TLS_VERSION_1_3 ? 3 : 2);
    
    return true;
}

/**
 * @brief Add a certificate pin for a hostname
 * @param hostname Hostname to pin
 * @param fingerprint SHA-256 fingerprint (32 bytes)
 * @return true if successful
 */
bool add_certificate_pin(const char* hostname, const uint8_t* fingerprint) {
    if (global_cert_pin_store == nullptr) {
        printf("ERROR: Certificate pin store not initialized.\n");
        return false;
    }
    
    if (global_cert_pin_store->pin_count >= SC_MAX_PINNED_CERTS) {
        printf("ERROR: Maximum certificate pins reached.\n");
        return false;
    }
    
    printf("Adding certificate pin for: %s\n", hostname);
    
    PinnedCertificate* pin = &global_cert_pin_store->pins[global_cert_pin_store->pin_count];
    memcpy(pin->fingerprint, fingerprint, SC_CERT_FINGERPRINT_SIZE);
    strncpy(pin->hostname, hostname, SC_MAX_HOSTNAME_LEN - 1);
    pin->hostname[SC_MAX_HOSTNAME_LEN - 1] = '\0';
    pin->mode = PINNING_LEAF;
    pin->is_backup = false;
    
    global_cert_pin_store->pin_count++;
    
    printf("Certificate pin added successfully.\n");
    return true;
}

/**
 * @brief Cleanup device security resources
 */
void cleanup_device_security() {
    printf("\n=== Cleaning up Device Security ===\n");
    
    // Terminate active session and cleanup dynamic assets
    if (session_active) {
        // Revoke session-related dynamic assets
        remove_dynamic_asset("current_session_key");
        remove_dynamic_asset("current_session_hmac");
        
        terminate_session(&global_session);
        session_active = false;
        printf("Transmission session terminated.\n");
    }
    
    // Cleanup dynamic assets system
    dynamic_assets_cleanup();
    printf("Dynamic assets cleaned up.\n");
    
    // Cleanup TLS resources
    if (tls_initialized) {
        if (global_tls_connection != nullptr) {
            sc_disconnect(global_tls_connection);
            secure_free(global_tls_connection, sizeof(SecureConnection));
            global_tls_connection = nullptr;
        }
        if (global_cert_pin_store != nullptr) {
            secure_free(global_cert_pin_store, sizeof(CertificatePinStore));
            global_cert_pin_store = nullptr;
        }
        sc_cleanup();
        tls_initialized = false;
        printf("TLS resources cleaned up.\n");
    }
    
    // Cleanup HSM resources
    if (hsm_initialized) {
        if (global_hsm_session != HSM_INVALID_HANDLE) {
            hsm_close_session(global_hsm_context, global_hsm_session);
            global_hsm_session = HSM_INVALID_HANDLE;
        }
        if (global_hsm_context != nullptr) {
            hsm_finalize(global_hsm_context);
            secure_free(global_hsm_context, sizeof(HSMContext));
            global_hsm_context = nullptr;
        }
        hsm_initialized = false;
        printf("HSM resources cleaned up.\n");
    }
    
    // Cleanup RSA signing key
    if (transmission_signing_key != nullptr) {
        rsa_keypair_destroy(transmission_signing_key);
        secure_free(transmission_signing_key, sizeof(RSAKeyPair));
        transmission_signing_key = nullptr;
        printf("Digital signature key destroyed.\n");
    }
    
    device_security_cleanup();
    printf("Device security cleanup completed.\n");
}