/**
 * @file secureCommunication.h
 * @brief SSL/TLS Secure Communication and Certificate Pinning Module
 *
 * This module provides comprehensive SSL/TLS implementation including:
 * - TLS 1.2/1.3 connection management
 * - Certificate pinning with SHA-256 fingerprints
 * - Mutual TLS (mTLS) authentication
 * - Session key management
 * - Secure channel establishment
 *
 * Implements requirements:
 * - 12.1.1: SSL/TLS secure communication
 * - 12.2.1: Certificate pinning
 * - 12.2.2: Mutual authentication (mTLS)
 *
 * @note This is an educational implementation demonstrating secure communication concepts.
 *       For production use, integrate with OpenSSL, mbedTLS, or similar libraries.
 */

#ifndef SECURE_COMMUNICATION_H
#define SECURE_COMMUNICATION_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ============================================================================
 * CONSTANTS AND LIMITS
 * ============================================================================ */

/// Maximum hostname length
#define SC_MAX_HOSTNAME_LEN 256

/// Maximum certificate chain depth
#define SC_MAX_CERT_CHAIN_DEPTH 5

/// Maximum number of pinned certificates
#define SC_MAX_PINNED_CERTS 10

/// Certificate fingerprint size (SHA-256)
#define SC_CERT_FINGERPRINT_SIZE 32

/// Maximum PEM certificate size
#define SC_MAX_CERT_PEM_SIZE 4096

/// TLS session ID size
#define SC_SESSION_ID_SIZE 32

/// TLS master secret size
#define SC_MASTER_SECRET_SIZE 48

/// Pre-master secret size (RSA)
#define SC_PREMASTER_SECRET_SIZE 48

/// TLS random size (client/server random)
#define SC_TLS_RANDOM_SIZE 32

/// Maximum cipher suite name length
#define SC_CIPHER_SUITE_NAME_LEN 64

/// AES-256-GCM key size
#define SC_AES_KEY_SIZE 32

/// AES-GCM IV size
#define SC_AES_IV_SIZE 12

/// AES-GCM tag size
#define SC_AES_TAG_SIZE 16

/// Maximum SNI (Server Name Indication) length
#define SC_MAX_SNI_LEN 255

/* ============================================================================
 * ENUMERATIONS
 * ============================================================================ */

/**
 * @brief TLS Protocol versions supported
 */
typedef enum {
  TLS_VERSION_1_0 = 0x0301,  ///< TLS 1.0 (deprecated, not recommended)
  TLS_VERSION_1_1 = 0x0302,  ///< TLS 1.1 (deprecated)
  TLS_VERSION_1_2 = 0x0303,  ///< TLS 1.2 (widely supported)
  TLS_VERSION_1_3 = 0x0304   ///< TLS 1.3 (most secure, recommended)
} TLSVersion;

/**
 * @brief Secure communication error codes
 */
typedef enum {
  SC_SUCCESS = 0,                    ///< Operation successful
  SC_ERROR_INVALID_PARAM = -1,       ///< Invalid parameter
  SC_ERROR_MEMORY = -2,              ///< Memory allocation failed
  SC_ERROR_CONNECTION = -3,          ///< Connection failed
  SC_ERROR_HANDSHAKE = -4,           ///< TLS handshake failed
  SC_ERROR_CERTIFICATE = -5,         ///< Certificate validation failed
  SC_ERROR_PINNING = -6,             ///< Certificate pinning failed
  SC_ERROR_EXPIRED = -7,             ///< Certificate expired
  SC_ERROR_REVOKED = -8,             ///< Certificate revoked
  SC_ERROR_HOSTNAME_MISMATCH = -9,   ///< Hostname verification failed
  SC_ERROR_UNTRUSTED_ROOT = -10,     ///< Untrusted root CA
  SC_ERROR_CIPHER_SUITE = -11,       ///< No compatible cipher suite
  SC_ERROR_PROTOCOL_VERSION = -12,   ///< Protocol version mismatch
  SC_ERROR_MUTUAL_AUTH = -13,        ///< Mutual authentication failed
  SC_ERROR_SESSION_EXPIRED = -14,    ///< Session has expired
  SC_ERROR_ENCRYPTION = -15,         ///< Encryption operation failed
  SC_ERROR_DECRYPTION = -16,         ///< Decryption operation failed
  SC_ERROR_INTEGRITY = -17,          ///< Data integrity check failed
  SC_ERROR_NOT_INITIALIZED = -18,    ///< Module not initialized
  SC_ERROR_ALREADY_CONNECTED = -19,  ///< Already connected
  SC_ERROR_NOT_CONNECTED = -20       ///< Not connected
} SCError;

/**
 * @brief Cipher suites supported
 * Following IANA TLS cipher suite registry
 */
typedef enum {
  CIPHER_TLS_AES_128_GCM_SHA256 = 0x1301,        ///< TLS 1.3 cipher
  CIPHER_TLS_AES_256_GCM_SHA384 = 0x1302,        ///< TLS 1.3 cipher (recommended)
  CIPHER_TLS_CHACHA20_POLY1305_SHA256 = 0x1303,  ///< TLS 1.3 cipher
  CIPHER_TLS_ECDHE_RSA_AES_256_GCM_SHA384 = 0xC030,   ///< TLS 1.2 cipher
  CIPHER_TLS_ECDHE_RSA_AES_128_GCM_SHA256 = 0xC02F,   ///< TLS 1.2 cipher
  CIPHER_TLS_ECDHE_ECDSA_AES_256_GCM_SHA384 = 0xC02C, ///< TLS 1.2 ECDSA
  CIPHER_TLS_ECDHE_ECDSA_AES_128_GCM_SHA256 = 0xC02B  ///< TLS 1.2 ECDSA
} CipherSuite;

/**
 * @brief Certificate validation status
 */
typedef enum {
  CERT_VALID = 0,                ///< Certificate is valid
  CERT_EXPIRED = 1,              ///< Certificate has expired
  CERT_NOT_YET_VALID = 2,        ///< Certificate not yet valid
  CERT_REVOKED = 3,              ///< Certificate is revoked
  CERT_UNTRUSTED = 4,            ///< Certificate chain untrusted
  CERT_HOSTNAME_MISMATCH = 5,    ///< Hostname doesn't match
  CERT_SELF_SIGNED = 6,          ///< Self-signed certificate
  CERT_WEAK_SIGNATURE = 7,       ///< Weak signature algorithm
  CERT_PINNING_FAILED = 8        ///< Certificate pinning failed
} CertificateStatus;

/**
 * @brief Connection state
 */
typedef enum {
  CONN_STATE_DISCONNECTED = 0,   ///< Not connected
  CONN_STATE_CONNECTING = 1,     ///< Connection in progress
  CONN_STATE_HANDSHAKING = 2,    ///< TLS handshake in progress
  CONN_STATE_CONNECTED = 3,      ///< Securely connected
  CONN_STATE_CLOSING = 4,        ///< Connection closing
  CONN_STATE_ERROR = 5           ///< Connection error
} ConnectionState;

/**
 * @brief Pinning mode for certificate validation
 */
typedef enum {
  PINNING_DISABLED = 0,          ///< No pinning (not recommended)
  PINNING_LEAF = 1,              ///< Pin leaf certificate only
  PINNING_INTERMEDIATE = 2,      ///< Pin intermediate CA
  PINNING_ROOT = 3,              ///< Pin root CA
  PINNING_PUBLIC_KEY = 4         ///< Pin public key (HPKP-style)
} PinningMode;

/* ============================================================================
 * DATA STRUCTURES
 * ============================================================================ */

/**
 * @brief Certificate information structure
 */
typedef struct {
  char subject[SC_MAX_HOSTNAME_LEN];           ///< Certificate subject (CN)
  char issuer[SC_MAX_HOSTNAME_LEN];            ///< Certificate issuer
  char serial_number[64];                       ///< Serial number (hex string)
  uint8_t fingerprint_sha256[SC_CERT_FINGERPRINT_SIZE]; ///< SHA-256 fingerprint
  uint64_t not_before;                          ///< Validity start (Unix timestamp)
  uint64_t not_after;                           ///< Validity end (Unix timestamp)
  bool is_ca;                                   ///< Is this a CA certificate
  uint16_t key_size;                            ///< Public key size in bits
  char key_algorithm[32];                       ///< Key algorithm (RSA, ECDSA)
  char signature_algorithm[64];                 ///< Signature algorithm
} CertificateInfo;

/**
 * @brief Pinned certificate entry
 */
typedef struct {
  uint8_t fingerprint[SC_CERT_FINGERPRINT_SIZE]; ///< SHA-256 fingerprint
  char hostname[SC_MAX_HOSTNAME_LEN];            ///< Associated hostname
  PinningMode mode;                               ///< Pinning mode
  uint64_t expiration;                           ///< Pin expiration time
  bool is_backup;                                 ///< Is this a backup pin
} PinnedCertificate;

/**
 * @brief Certificate pin store
 */
typedef struct {
  PinnedCertificate pins[SC_MAX_PINNED_CERTS];   ///< Array of pinned certificates
  size_t pin_count;                               ///< Number of pins
  bool enforce_pinning;                           ///< Enforce pinning strictly
  bool allow_backup_pins;                         ///< Allow backup pins
} CertificatePinStore;

/**
 * @brief TLS session information
 */
typedef struct {
  uint8_t session_id[SC_SESSION_ID_SIZE];        ///< Session identifier
  uint8_t master_secret[SC_MASTER_SECRET_SIZE];  ///< Master secret
  uint8_t client_random[SC_TLS_RANDOM_SIZE];     ///< Client random
  uint8_t server_random[SC_TLS_RANDOM_SIZE];     ///< Server random
  TLSVersion version;                             ///< Negotiated TLS version
  CipherSuite cipher_suite;                       ///< Negotiated cipher suite
  uint64_t creation_time;                         ///< Session creation time
  uint64_t expiration_time;                       ///< Session expiration time
  bool is_resumable;                              ///< Can session be resumed
} TLSSession;

/**
 * @brief Client certificate for mutual TLS
 */
typedef struct {
  uint8_t certificate[SC_MAX_CERT_PEM_SIZE];     ///< Client certificate (PEM)
  size_t certificate_len;                         ///< Certificate length
  uint8_t private_key[SC_MAX_CERT_PEM_SIZE];     ///< Private key (PEM, encrypted)
  size_t private_key_len;                         ///< Private key length
  char key_password[128];                         ///< Password for encrypted key
  bool is_loaded;                                 ///< Certificate loaded flag
} ClientCertificate;

/**
 * @brief Secure channel encryption keys
 */
typedef struct {
  uint8_t client_write_key[SC_AES_KEY_SIZE];     ///< Client->Server encryption key
  uint8_t server_write_key[SC_AES_KEY_SIZE];     ///< Server->Client encryption key
  uint8_t client_write_iv[SC_AES_IV_SIZE];       ///< Client->Server IV
  uint8_t server_write_iv[SC_AES_IV_SIZE];       ///< Server->Client IV
  uint64_t client_seq_num;                        ///< Client sequence number
  uint64_t server_seq_num;                        ///< Server sequence number
} ChannelKeys;

/**
 * @brief TLS connection configuration
 */
typedef struct {
  TLSVersion min_version;                         ///< Minimum TLS version
  TLSVersion max_version;                         ///< Maximum TLS version
  CipherSuite preferred_ciphers[8];              ///< Preferred cipher suites
  size_t cipher_count;                            ///< Number of ciphers
  bool verify_server_cert;                        ///< Verify server certificate
  bool require_mutual_auth;                       ///< Require client certificate
  uint32_t handshake_timeout_ms;                 ///< Handshake timeout
  uint32_t session_timeout_sec;                   ///< Session timeout in seconds
  char sni_hostname[SC_MAX_SNI_LEN];             ///< SNI hostname
  bool enable_session_resumption;                 ///< Enable session resumption
  bool enable_sct_verification;                   ///< Verify SCT (Certificate Transparency)
  bool enable_ocsp_stapling;                      ///< Enable OCSP stapling
} TLSConfig;

/**
 * @brief Secure connection context
 */
typedef struct {
  int socket_fd;                                  ///< Underlying socket
  ConnectionState state;                          ///< Connection state
  TLSSession session;                             ///< TLS session info
  TLSConfig config;                               ///< Connection configuration
  ChannelKeys keys;                               ///< Encryption keys
  CertificateInfo server_cert;                    ///< Server certificate info
  CertificateInfo client_cert;                    ///< Client certificate info (mTLS)
  CertificatePinStore *pin_store;                 ///< Certificate pin store
  ClientCertificate *client_credentials;          ///< Client credentials (mTLS)
  char hostname[SC_MAX_HOSTNAME_LEN];            ///< Connected hostname
  uint16_t port;                                  ///< Connected port
  SCError last_error;                             ///< Last error code
  char error_message[256];                        ///< Error description
  bool is_initialized;                            ///< Context initialized
} SecureConnection;

/**
 * @brief Connection statistics
 */
typedef struct {
  uint64_t bytes_sent;                           ///< Total bytes sent
  uint64_t bytes_received;                       ///< Total bytes received
  uint64_t connection_time;                      ///< Connection duration (ms)
  uint32_t handshake_time_ms;                    ///< Handshake duration (ms)
  uint32_t renegotiations;                       ///< Number of renegotiations
  bool session_resumed;                           ///< Session was resumed
  char cipher_suite_name[SC_CIPHER_SUITE_NAME_LEN]; ///< Negotiated cipher name
} ConnectionStats;

/* ============================================================================
 * INITIALIZATION AND CLEANUP
 * ============================================================================ */

/**
 * @brief Initialize secure communication module
 * @return SC_SUCCESS on success, error code otherwise
 */
SCError sc_init(void);

/**
 * @brief Clean up secure communication module
 */
void sc_cleanup(void);

/**
 * @brief Get library version string
 * @return Version string (e.g., "1.0.0")
 */
const char *sc_get_version(void);

/* ============================================================================
 * CONNECTION MANAGEMENT
 * ============================================================================ */

/**
 * @brief Create a new secure connection context
 * @param conn Pointer to connection context to initialize
 * @param config Connection configuration (NULL for defaults)
 * @return SC_SUCCESS on success, error code otherwise
 */
SCError sc_connection_create(SecureConnection* conn, const TLSConfig* config);

/**
 * @brief Connect to a remote server with TLS
 * @param conn Connection context
 * @param hostname Server hostname
 * @param port Server port
 * @return SC_SUCCESS on success, error code otherwise
 */
SCError sc_connect(SecureConnection* conn, const char* hostname, uint16_t port);

/**
 * @brief Perform TLS handshake
 * @param conn Connection context
 * @return SC_SUCCESS on success, error code otherwise
 */
SCError sc_handshake(SecureConnection* conn);

/**
 * @brief Close secure connection
 * @param conn Connection context
 * @return SC_SUCCESS on success, error code otherwise
 */
SCError sc_disconnect(SecureConnection* conn);

/**
 * @brief Destroy connection context and free resources
 * @param conn Connection context
 */
void sc_connection_destroy(SecureConnection* conn);

/**
 * @brief Get current connection state
 * @param conn Connection context
 * @return Current connection state
 */
ConnectionState sc_get_state(const SecureConnection* conn);

/**
 * @brief Get connection statistics
 * @param conn Connection context
 * @param stats Output statistics structure
 * @return SC_SUCCESS on success, error code otherwise
 */
SCError sc_get_stats(const SecureConnection* conn, ConnectionStats* stats);

/* ============================================================================
 * DATA TRANSMISSION
 * ============================================================================ */

/**
 * @brief Send data over secure connection
 * @param conn Connection context
 * @param data Data to send
 * @param len Data length
 * @param sent Pointer to receive bytes sent
 * @return SC_SUCCESS on success, error code otherwise
 */
SCError sc_send(SecureConnection* conn, const uint8_t* data, size_t len, size_t* sent);

/**
 * @brief Receive data from secure connection
 * @param conn Connection context
 * @param buffer Buffer to receive data
 * @param buffer_len Buffer size
 * @param received Pointer to receive bytes received
 * @return SC_SUCCESS on success, error code otherwise
 */
SCError sc_receive(SecureConnection* conn, uint8_t* buffer, size_t buffer_len, size_t* received);

/**
 * @brief Send data with explicit integrity protection
 * @param conn Connection context
 * @param data Data to send
 * @param len Data length
 * @return SC_SUCCESS on success, error code otherwise
 */
SCError sc_send_authenticated(SecureConnection* conn, const uint8_t* data, size_t len);

/**
 * @brief Receive and verify authenticated data
 * @param conn Connection context
 * @param buffer Buffer to receive data
 * @param buffer_len Buffer size
 * @param received Pointer to receive bytes received
 * @return SC_SUCCESS on success, error code otherwise
 */
SCError sc_receive_authenticated(SecureConnection* conn, uint8_t* buffer, size_t buffer_len, size_t* received);

/* ============================================================================
 * CERTIFICATE PINNING
 * ============================================================================ */

/**
 * @brief Create a certificate pin store
 * @param store Pointer to pin store to initialize
 * @return SC_SUCCESS on success, error code otherwise
 */
SCError sc_pin_store_create(CertificatePinStore* store);

/**
 * @brief Add a certificate pin
 * @param store Pin store
 * @param hostname Hostname to pin
 * @param fingerprint SHA-256 fingerprint (32 bytes)
 * @param mode Pinning mode
 * @param is_backup Whether this is a backup pin
 * @return SC_SUCCESS on success, error code otherwise
 */
SCError sc_pin_add(CertificatePinStore* store, const char* hostname,
                   const uint8_t *fingerprint, PinningMode mode, bool is_backup);

/**
 * @brief Remove a certificate pin
 * @param store Pin store
 * @param hostname Hostname to unpin
 * @return SC_SUCCESS on success, error code otherwise
 */
SCError sc_pin_remove(CertificatePinStore* store, const char* hostname);

/**
 * @brief Verify certificate against pins
 * @param store Pin store
 * @param hostname Hostname to verify
 * @param cert_chain Certificate chain to verify
 * @param chain_len Number of certificates in chain
 * @return SC_SUCCESS if pinning passes, SC_ERROR_PINNING otherwise
 */
SCError sc_pin_verify(const CertificatePinStore* store, const char* hostname,
                      const CertificateInfo* cert_chain, size_t chain_len);

/**
 * @brief Attach pin store to connection
 * @param conn Connection context
 * @param store Pin store
 * @return SC_SUCCESS on success, error code otherwise
 */
SCError sc_connection_set_pin_store(SecureConnection* conn, CertificatePinStore* store);

/**
 * @brief Destroy pin store
 * @param store Pin store to destroy
 */
void sc_pin_store_destroy(CertificatePinStore* store);

/* ============================================================================
 * MUTUAL TLS (mTLS)
 * ============================================================================ */

/**
 * @brief Load client certificate for mutual TLS
 * @param client_cert Client certificate structure
 * @param cert_pem Certificate in PEM format
 * @param cert_len Certificate length
 * @param key_pem Private key in PEM format
 * @param key_len Private key length
 * @param password Password for encrypted key (NULL if unencrypted)
 * @return SC_SUCCESS on success, error code otherwise
 */
SCError sc_mtls_load_client_cert(ClientCertificate* client_cert,
                                 const uint8_t *cert_pem, size_t cert_len,
                                 const uint8_t *key_pem, size_t key_len,
                                 const char *password);

/**
 * @brief Attach client certificate to connection for mTLS
 * @param conn Connection context
 * @param client_cert Client certificate
 * @return SC_SUCCESS on success, error code otherwise
 */
SCError sc_connection_set_client_cert(SecureConnection* conn, ClientCertificate* client_cert);

/**
 * @brief Verify client certificate (server-side mTLS)
 * @param client_cert_info Client certificate info
 * @param trusted_cas Array of trusted CA certificates
 * @param ca_count Number of trusted CAs
 * @return CERT_VALID if valid, error status otherwise
 */
CertificateStatus sc_mtls_verify_client(const CertificateInfo* client_cert_info,
                                        const CertificateInfo* trusted_cas, size_t ca_count);

/**
 * @brief Clear and destroy client certificate
 * @param client_cert Client certificate to destroy
 */
void sc_mtls_clear_client_cert(ClientCertificate* client_cert);

/* ============================================================================
 * CERTIFICATE UTILITIES
 * ============================================================================ */

/**
 * @brief Parse certificate from PEM format
 * @param pem_data PEM certificate data
 * @param pem_len PEM data length
 * @param cert_info Output certificate info
 * @return SC_SUCCESS on success, error code otherwise
 */
SCError sc_cert_parse(const uint8_t* pem_data, size_t pem_len, CertificateInfo* cert_info);

/**
 * @brief Calculate certificate fingerprint (SHA-256)
 * @param pem_data PEM certificate data
 * @param pem_len PEM data length
 * @param fingerprint Output fingerprint (32 bytes)
 * @return SC_SUCCESS on success, error code otherwise
 */
SCError sc_cert_fingerprint(const uint8_t* pem_data, size_t pem_len, uint8_t* fingerprint);

/**
 * @brief Validate certificate
 * @param cert_info Certificate to validate
 * @param hostname Expected hostname (for CN/SAN matching)
 * @param current_time Current time for expiration check
 * @return Certificate status
 */
CertificateStatus sc_cert_validate(const CertificateInfo* cert_info,
                                   const char *hostname, uint64_t current_time);

/**
 * @brief Verify certificate chain
 * @param cert_chain Array of certificates (leaf first)
 * @param chain_len Number of certificates
 * @param trusted_roots Array of trusted root certificates
 * @param root_count Number of trusted roots
 * @return CERT_VALID if chain is valid, error status otherwise
 */
CertificateStatus sc_cert_verify_chain(const CertificateInfo* cert_chain, size_t chain_len,
                                       const CertificateInfo* trusted_roots, size_t root_count);

/* ============================================================================
 * SESSION MANAGEMENT
 * ============================================================================ */

/**
 * @brief Export TLS session for resumption
 * @param conn Connection context
 * @param session Output session structure
 * @return SC_SUCCESS on success, error code otherwise
 */
SCError sc_session_export(const SecureConnection* conn, TLSSession* session);

/**
 * @brief Resume TLS session
 * @param conn Connection context
 * @param session Session to resume
 * @return SC_SUCCESS on success, error code otherwise
 */
SCError sc_session_resume(SecureConnection* conn, const TLSSession* session);

/**
 * @brief Check if session is still valid
 * @param session Session to check
 * @return true if valid, false otherwise
 */
bool sc_session_is_valid(const TLSSession* session);

/**
 * @brief Invalidate/clear session
 * @param session Session to invalidate
 */
void sc_session_invalidate(TLSSession* session);

/* ============================================================================
 * KEY DERIVATION (TLS PRF)
 * ============================================================================ */

/**
 * @brief Derive session keys using TLS 1.2 PRF
 * @param master_secret Master secret (48 bytes)
 * @param client_random Client random (32 bytes)
 * @param server_random Server random (32 bytes)
 * @param keys Output channel keys
 * @return SC_SUCCESS on success, error code otherwise
 */
SCError sc_derive_keys_tls12(const uint8_t* master_secret,
                             const uint8_t *client_random,
                             const uint8_t *server_random,
                             ChannelKeys* keys);

/**
 * @brief Derive session keys using TLS 1.3 HKDF
 * @param shared_secret ECDHE shared secret
 * @param secret_len Shared secret length
 * @param transcript_hash Transcript hash
 * @param keys Output channel keys
 * @return SC_SUCCESS on success, error code otherwise
 */
SCError sc_derive_keys_tls13(const uint8_t* shared_secret, size_t secret_len,
                             const uint8_t *transcript_hash,
                             ChannelKeys* keys);

/* ============================================================================
 * ERROR HANDLING
 * ============================================================================ */

/**
 * @brief Get error message for error code
 * @param error Error code
 * @return Human-readable error message
 */
const char *sc_error_string(SCError error);

/**
 * @brief Get last error from connection
 * @param conn Connection context
 * @return Last error code
 */
SCError sc_get_last_error(const SecureConnection* conn);

/**
 * @brief Get detailed error message from connection
 * @param conn Connection context
 * @return Detailed error message
 */
const char *sc_get_error_message(const SecureConnection* conn);

/* ============================================================================
 * CONFIGURATION UTILITIES
 * ============================================================================ */

/**
 * @brief Create default TLS configuration
 * @param config Configuration structure to initialize
 * @return SC_SUCCESS on success, error code otherwise
 */
SCError sc_config_default(TLSConfig* config);

/**
 * @brief Create strict TLS configuration (TLS 1.3 only, strong ciphers)
 * @param config Configuration structure to initialize
 * @return SC_SUCCESS on success, error code otherwise
 */
SCError sc_config_strict(TLSConfig* config);

/**
 * @brief Set minimum TLS version
 * @param config Configuration structure
 * @param version Minimum TLS version
 * @return SC_SUCCESS on success, error code otherwise
 */
SCError sc_config_set_min_version(TLSConfig* config, TLSVersion version);

/**
 * @brief Enable/disable certificate verification
 * @param config Configuration structure
 * @param enable Enable verification
 * @return SC_SUCCESS on success, error code otherwise
 */
SCError sc_config_set_verify(TLSConfig* config, bool enable);

/**
 * @brief Enable/disable mutual TLS
 * @param config Configuration structure
 * @param enable Enable mTLS
 * @return SC_SUCCESS on success, error code otherwise
 */
SCError sc_config_set_mtls(TLSConfig* config, bool enable);

/* ============================================================================
 * SERVER-SIDE SIGNATURE VERIFICATION
 * ============================================================================ */

/**
 * @brief Signature algorithm types for secure communication
 */
typedef enum {
  SIG_ALG_RSA_SHA256 = 0,      ///< RSA with SHA-256
  SIG_ALG_RSA_SHA384 = 1,      ///< RSA with SHA-384
  SIG_ALG_RSA_SHA512 = 2,      ///< RSA with SHA-512
  SIG_ALG_ECDSA_SHA256 = 3,    ///< ECDSA with SHA-256
  SIG_ALG_ECDSA_SHA384 = 4,    ///< ECDSA with SHA-384
  SIG_ALG_ED25519 = 5          ///< Ed25519 signature
} SecCommSignatureAlgorithm;

/**
 * @brief Signature verification result
 */
typedef enum {
  SIG_VALID = 0,               ///< Signature is valid
  SIG_INVALID = 1,             ///< Signature is invalid
  SIG_KEY_ERROR = 2,           ///< Error with public key
  SIG_ALGORITHM_ERROR = 3,     ///< Unsupported algorithm
  SIG_DATA_ERROR = 4           ///< Error with data
} SignatureResult;

/**
 * @brief Server signature context for request signing/verification
 */
typedef struct {
  uint8_t server_public_key[512];       ///< Server's public key (DER format)
  size_t public_key_len;                 ///< Public key length
  SecCommSignatureAlgorithm algorithm;   ///< Signature algorithm
  uint8_t nonce[32];                     ///< Anti-replay nonce
  uint64_t timestamp;                    ///< Request timestamp
  bool require_timestamp;                ///< Require timestamp validation
  uint32_t max_age_seconds;              ///< Maximum message age
  bool is_configured;                    ///< Context configured flag
} ServerSignatureContext;

/**
 * @brief Signed message structure
 */
typedef struct {
  uint8_t *data;                         ///< Original data
  size_t data_len;                       ///< Data length
  uint8_t signature[512];                ///< Digital signature
  size_t signature_len;                  ///< Signature length
  uint8_t nonce[32];                     ///< Request nonce
  uint64_t timestamp;                    ///< Signing timestamp
  SecCommSignatureAlgorithm algorithm;   ///< Algorithm used
} SignedMessage;

/**
 * @brief Initialize server signature verification context
 * @param ctx Signature context to initialize
 * @param algorithm Signature algorithm to use
 * @return SC_SUCCESS on success, error code otherwise
 */
SCError sc_sig_context_init(ServerSignatureContext* ctx, SecCommSignatureAlgorithm algorithm);

/**
 * @brief Load server's public key for verification
 * @param ctx Signature context
 * @param public_key Public key data (PEM or DER format)
 * @param key_len Public key length
 * @return SC_SUCCESS on success, error code otherwise
 */
SCError sc_sig_load_public_key(ServerSignatureContext* ctx,
                               const uint8_t *public_key, size_t key_len);

/**
 * @brief Configure timestamp requirements
 * @param ctx Signature context
 * @param require_timestamp Whether to require timestamp
 * @param max_age_seconds Maximum allowed message age
 * @return SC_SUCCESS on success, error code otherwise
 */
SCError sc_sig_configure_timestamp(ServerSignatureContext* ctx,
                                   bool require_timestamp, uint32_t max_age_seconds);

/**
 * @brief Generate nonce for request
 * @param ctx Signature context
 * @param nonce Output buffer for nonce (32 bytes)
 * @return SC_SUCCESS on success, error code otherwise
 */
SCError sc_sig_generate_nonce(ServerSignatureContext* ctx, uint8_t* nonce);

/**
 * @brief Verify server's digital signature on data
 * @param ctx Signature context
 * @param data Data that was signed
 * @param data_len Data length
 * @param signature Signature to verify
 * @param signature_len Signature length
 * @return SIG_VALID if valid, error status otherwise
 */
SignatureResult sc_sig_verify(const ServerSignatureContext* ctx,
                              const uint8_t *data, size_t data_len,
                              const uint8_t *signature, size_t signature_len);

/**
 * @brief Verify signed message with timestamp and nonce validation
 * @param ctx Signature context
 * @param message Signed message to verify
 * @return SIG_VALID if valid, error status otherwise
 */
SignatureResult sc_sig_verify_message(const ServerSignatureContext* ctx,
                                      const SignedMessage* message);

/**
 * @brief Create signed message (for sending to server)
 * @param ctx Signature context
 * @param data Data to sign
 * @param data_len Data length
 * @param private_key Client's private key (for signing)
 * @param key_len Private key length
 * @param message Output signed message
 * @return SC_SUCCESS on success, error code otherwise
 */
SCError sc_sig_create_message(const ServerSignatureContext* ctx,
                              const uint8_t *data, size_t data_len,
                              const uint8_t *private_key, size_t key_len,
                              SignedMessage* message);

/**
 * @brief Verify response signature from server
 * @param ctx Signature context
 * @param response_data Response data
 * @param response_len Response length
 * @param request_nonce Original request nonce (for binding)
 * @param signature Server's signature
 * @param signature_len Signature length
 * @return SIG_VALID if valid, error status otherwise
 */
SignatureResult sc_sig_verify_response(const ServerSignatureContext* ctx,
                                       const uint8_t *response_data, size_t response_len,
                                       const uint8_t *request_nonce,
                                       const uint8_t *signature, size_t signature_len);

/**
 * @brief Clean up signature context
 * @param ctx Signature context to clean up
 */
void sc_sig_context_cleanup(ServerSignatureContext* ctx);

/**
 * @brief Get signature algorithm name
 * @param algorithm Signature algorithm
 * @return Algorithm name string
 */
const char *sc_sig_algorithm_name(SecCommSignatureAlgorithm algorithm);

/**
 * @brief Get signature result description
 * @param result Signature result
 * @return Result description string
 */
const char *sc_sig_result_string(SignatureResult result);

/* ============================================================================
 * SELF-TEST
 * ============================================================================ */

/**
 * @brief Run self-tests for secure communication module
 * @return SC_SUCCESS if all tests pass, error code otherwise
 */
SCError sc_self_test(void);

/**
 * @brief Test TLS key derivation functions
 * @return SC_SUCCESS if test passes, error code otherwise
 */
SCError sc_test_key_derivation(void);

/**
 * @brief Test certificate utilities
 * @return SC_SUCCESS if test passes, error code otherwise
 */
SCError sc_test_cert_utils(void);

/**
 * @brief Test signature verification
 * @return SC_SUCCESS if test passes, error code otherwise
 */
SCError sc_test_signature_verification(void);

#ifdef __cplusplus
}

#endif

#endif // SECURE_COMMUNICATION_H
