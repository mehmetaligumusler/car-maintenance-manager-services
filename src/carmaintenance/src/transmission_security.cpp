/**
 * @file transmission_security.cpp
 * @brief Implementation of transmission security features for car maintenance application
 *
 * This file implements device validation, session management and secure data transmission
 * for the car maintenance application according to CEN429 security requirements.
 */

#include "carmaintenance.h"
#include "deviceSecurity.h"
#include "secureMemory.h"
#include "crypto.h"
#include <cstdio>
#include <cstring>
#include <cstdlib>

// Global transmission session
static SessionInfo global_session;
static bool session_active = false;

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
    return true;
}

/**
 * @brief Create secure transmission session
 */
bool create_transmission_session() {
    printf("\n=== Creating Secure Transmission Session ===\n");
    
    // Terminate any existing session
    if (session_active) {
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
    
    return true;
}

/**
 * @brief Validate current transmission session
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
    
    return true;
}

/**
 * @brief Encrypt data for secure transmission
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
    printf("Data transmission: SECURED\n");
    
    // Clean up
    secure_free(encrypted_data, encrypted_size);
    secure_free(hex_encrypted, actual_encrypted_size * 2 + 1);
    secure_memzero(hmac, sizeof(hmac));
    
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
 * @brief Cleanup device security resources
 */
void cleanup_device_security() {
    printf("\n=== Cleaning up Device Security ===\n");
    
    if (session_active) {
        terminate_session(&global_session);
        session_active = false;
        printf("Transmission session terminated.\n");
    }
    
    device_security_cleanup();
    printf("Device security cleanup completed.\n");
}