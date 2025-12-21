/**
 * @file deviceSecurity.h
 * @brief Device binding and version control security for transmission data security
 *
 * This module implements device fingerprinting, version checking and authorization
 * to ensure the application runs only on authorized devices and specific versions.
 */

#ifndef DEVICE_SECURITY_H
#define DEVICE_SECURITY_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/// Maximum length for device fingerprint
#define MAX_DEVICE_FINGERPRINT_SIZE 128

/// Maximum length for version string
#define MAX_VERSION_STRING_SIZE 32

/// Maximum length for hardware ID
#define MAX_HARDWARE_ID_SIZE 64

/// Application version information
#define APP_VERSION_MAJOR 1
#define APP_VERSION_MINOR 0
#define APP_VERSION_PATCH 0
#define APP_MIN_SUPPORTED_VERSION "1.0.0"
#define APP_MAX_SUPPORTED_VERSION "1.9.9"

/**
 * @brief Device information structure
 */
typedef struct {
    char device_fingerprint[MAX_DEVICE_FINGERPRINT_SIZE];  ///< Unique device fingerprint
    char hardware_id[MAX_HARDWARE_ID_SIZE];               ///< Hardware identifier
    char os_version[MAX_VERSION_STRING_SIZE];             ///< Operating system version
    char cpu_arch[MAX_VERSION_STRING_SIZE];               ///< CPU architecture
    uint64_t memory_size;                                  ///< Total system memory
    bool is_authorized;                                    ///< Device authorization status
} DeviceInfo;

/**
 * @brief Version information structure
 */
typedef struct {
    uint8_t major;     ///< Major version number
    uint8_t minor;     ///< Minor version number  
    uint8_t patch;     ///< Patch version number
    char version_string[MAX_VERSION_STRING_SIZE];  ///< Full version string
    bool is_supported; ///< Version support status
} VersionInfo;

/**
 * @brief Session information for secure transmission
 */
typedef struct {
    char session_id[65];           ///< Session identifier (hex string)
    uint8_t session_key[32];       ///< AES-256 session key
    uint8_t session_hmac_key[32];  ///< HMAC key for integrity
    uint64_t session_start_time;   ///< Session creation timestamp
    uint64_t session_expire_time;  ///< Session expiration timestamp
    bool is_active;                ///< Session active status
} SessionInfo;

// Device Security Functions

/**
 * @brief Initialize device security system
 * @return True if successful, false on error
 */
bool device_security_init();

/**
 * @brief Generate device fingerprint based on hardware characteristics
 * @param device_info Pointer to device information structure
 * @return True if successful, false on error
 */
bool generate_device_fingerprint(DeviceInfo* device_info);

/**
 * @brief Check if device is authorized to run the application
 * @param device_info Pointer to device information structure
 * @return True if authorized, false if not authorized
 */
bool check_device_authorization(const DeviceInfo* device_info);

/**
 * @brief Get current application version information
 * @param version_info Pointer to version information structure
 * @return True if successful, false on error
 */
bool get_application_version(VersionInfo* version_info);

/**
 * @brief Check if application version is supported
 * @param version_info Pointer to version information structure
 * @return True if supported, false if not supported
 */
bool check_version_compatibility(const VersionInfo* version_info);

/**
 * @brief Validate device and version before allowing application execution
 * @return True if validation passes, false if validation fails
 */
bool validate_device_and_version();

// Session Management Functions

/**
 * @brief Create a new secure session for data transmission
 * @param session_info Pointer to session information structure
 * @return True if successful, false on error
 */
bool create_secure_session(SessionInfo* session_info);

/**
 * @brief Validate an existing session
 * @param session_info Pointer to session information structure
 * @return True if session is valid, false if invalid or expired
 */
bool validate_session(const SessionInfo* session_info);

/**
 * @brief Refresh session keys for enhanced security
 * @param session_info Pointer to session information structure
 * @return True if successful, false on error
 */
bool refresh_session_keys(SessionInfo* session_info);

/**
 * @brief Terminate a secure session
 * @param session_info Pointer to session information structure
 * @return True if successful, false on error
 */
bool terminate_session(SessionInfo* session_info);

// Data Transmission Security Functions

/**
 * @brief Encrypt payload for secure transmission
 * @param session_info Session information for encryption keys
 * @param plaintext Input data to encrypt
 * @param plaintext_len Length of input data
 * @param ciphertext Output buffer for encrypted data
 * @param ciphertext_len Pointer to output data length
 * @return True if successful, false on error
 */
bool encrypt_transmission_payload(const SessionInfo* session_info,
                                 const uint8_t* plaintext, size_t plaintext_len,
                                 uint8_t* ciphertext, size_t* ciphertext_len);

/**
 * @brief Decrypt payload from secure transmission
 * @param session_info Session information for decryption keys
 * @param ciphertext Input encrypted data
 * @param ciphertext_len Length of encrypted data
 * @param plaintext Output buffer for decrypted data
 * @param plaintext_len Pointer to output data length
 * @return True if successful, false on error
 */
bool decrypt_transmission_payload(const SessionInfo* session_info,
                                 const uint8_t* ciphertext, size_t ciphertext_len,
                                 uint8_t* plaintext, size_t* plaintext_len);

/**
 * @brief Generate HMAC for data integrity verification
 * @param session_info Session information for HMAC key
 * @param data Data to generate HMAC for
 * @param data_len Length of data
 * @param hmac Output buffer for HMAC (32 bytes)
 * @return True if successful, false on error
 */
bool generate_transmission_hmac(const SessionInfo* session_info,
                               const uint8_t* data, size_t data_len,
                               uint8_t* hmac);

/**
 * @brief Verify HMAC for data integrity
 * @param session_info Session information for HMAC key
 * @param data Data to verify HMAC for
 * @param data_len Length of data
 * @param expected_hmac Expected HMAC value (32 bytes)
 * @return True if HMAC is valid, false if invalid
 */
bool verify_transmission_hmac(const SessionInfo* session_info,
                             const uint8_t* data, size_t data_len,
                             const uint8_t* expected_hmac);

/**
 * @brief Clean up device security resources
 */
void device_security_cleanup();

#ifdef __cplusplus
}
#endif

#endif // DEVICE_SECURITY_H