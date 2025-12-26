/**
 * @file dynamicAssets.h
 * @brief Dynamic asset protection with runtime encryption and lifecycle management
 *
 * This module implements protection for dynamic runtime assets including:
 * - Device fingerprints
 * - Session tokens and keys
 * - Runtime encryption keys
 * - Application state data
 * All dynamic assets are encrypted at rest and in memory using AES-256-CBC.
 */

#ifndef DYNAMIC_ASSETS_H
#define DYNAMIC_ASSETS_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <time.h>

#ifdef __cplusplus
extern "C" {
#endif

/// Maximum number of dynamic assets that can be registered
#define MAX_DYNAMIC_ASSETS 64

/// Maximum size for encrypted asset data
#define MAX_ASSET_DATA_SIZE 2048

/// Maximum size for asset identifier
#define MAX_ASSET_ID_SIZE 64

/// Default asset expiration time (24 hours)
#define DEFAULT_ASSET_EXPIRATION_HOURS 24

/**
 * @brief Dynamic asset types
 */
typedef enum {
  ASSET_DEVICE_FINGERPRINT,    ///< Device hardware fingerprint
  ASSET_SESSION_TOKEN,         ///< Session authentication token
  ASSET_SESSION_KEY,           ///< Session encryption key
  ASSET_RUNTIME_KEY,           ///< Runtime temporary encryption key
  ASSET_SESSION_DATA,          ///< Session state and user data
  ASSET_APP_STATE,             ///< Application state information
  ASSET_HMAC_KEY,              ///< HMAC verification key
  ASSET_CUSTOM                 ///< Custom application-specific asset
} DynamicAssetType;

/**
 * @brief Asset protection level
 */
typedef enum {
  PROTECTION_BASIC,            ///< Basic AES-256 encryption
  PROTECTION_ENHANCED,         ///< AES-256 + HMAC integrity
  PROTECTION_MAXIMUM           ///< AES-256 + HMAC + additional obfuscation
} AssetProtectionLevel;

/**
 * @brief CIA protection scheme for dynamic assets
 */
typedef struct {
  bool confidentiality;        ///< Confidentiality required (encryption)
  bool integrity;              ///< Integrity required (hash/HMAC)
  bool availability;           ///< Availability requirements
  bool authentication;         ///< Authentication required
  char details[128];           ///< Protection implementation details
} DynamicCIAProtectionScheme;

/// Maximum size for asset description
#define MAX_ASSET_DESCRIPTION_SIZE 256

/// Maximum size for asset source
#define MAX_ASSET_SOURCE_SIZE 128

/// Maximum size for default value
#define MAX_ASSET_DEFAULT_VALUE_SIZE 256

/**
 * @brief Dynamic asset structure (CEN429 compliant)
 */
typedef struct {
  char asset_id[MAX_ASSET_ID_SIZE];                    ///< Unique asset identifier
  char description[MAX_ASSET_DESCRIPTION_SIZE];         ///< Detailed description of the asset
  DynamicAssetType type;                                ///< Asset type
  AssetProtectionLevel protection_level;                ///< Protection level applied
  uint8_t *encrypted_data;                              ///< Encrypted asset data
  size_t encrypted_len;                                 ///< Length of encrypted data
  uint8_t hmac[32];                                     ///< HMAC for integrity verification
  time_t creation_time;                                 ///< Asset creation timestamp
  time_t expiration_time;                               ///< Asset expiration timestamp
  time_t deletion_time;                                 ///< Scheduled deletion time
  time_t last_access_time;                              ///< Last access timestamp
  uint32_t access_count;                                ///< Number of times accessed
  bool is_active;                                       ///< Asset active status
  bool requires_cleanup;                                ///< Mark for cleanup
  char source[MAX_ASSET_SOURCE_SIZE];                   ///< Data source (DB, Table, Column)
  char default_value[MAX_ASSET_DEFAULT_VALUE_SIZE];     ///< Default value (if applicable)
  DynamicCIAProtectionScheme cia;                       ///< CIA protection scheme
  uint32_t checksum;                                    ///< Integrity checksum
} DynamicAsset;

/**
 * @brief Asset registry statistics
 */
typedef struct {
  uint32_t total_assets;                   ///< Total registered assets
  uint32_t active_assets;                  ///< Currently active assets
  uint32_t expired_assets;                 ///< Expired assets pending cleanup
  uint32_t encryption_operations;          ///< Total encryption operations
  uint32_t decryption_operations;          ///< Total decryption operations
  uint64_t total_bytes_encrypted;          ///< Total bytes encrypted
  uint64_t total_bytes_decrypted;          ///< Total bytes decrypted
} AssetRegistryStats;

// Initialization and Cleanup

/**
 * @brief Initialize dynamic assets system
 * @return True if successful, false on error
 */
bool dynamic_assets_init(void);

/**
 * @brief Cleanup dynamic assets system and free resources
 */
void dynamic_assets_cleanup(void);

// Asset Registration and Management

/**
 * @brief Register a new dynamic asset with encryption
 * @param asset_id Unique identifier for the asset
 * @param type Type of asset being registered
 * @param data Raw data to encrypt and store
 * @param data_len Length of raw data
 * @param protection_level Protection level to apply
 * @param expiration_hours Hours until asset expires (0 = never)
 * @return True if successful, false on error
 */
bool register_dynamic_asset(const char* asset_id,
                            DynamicAssetType type,
                            const void *data,
                            size_t data_len,
                            AssetProtectionLevel protection_level,
                            uint32_t expiration_hours);

/**
 * @brief Retrieve and decrypt a dynamic asset
 * @param asset_id Asset identifier
 * @param data Buffer to store decrypted data
 * @param data_len Pointer to buffer size (input) and actual data size (output)
 * @return True if successful, false if not found or error
 */
bool retrieve_dynamic_asset(const char* asset_id,
                            void *data,
                            size_t *data_len);

/**
 * @brief Update an existing dynamic asset
 * @param asset_id Asset identifier
 * @param data New raw data to encrypt and store
 * @param data_len Length of new data
 * @return True if successful, false if not found or error
 */
bool update_dynamic_asset(const char* asset_id,
                          const void *data,
                          size_t data_len);

/**
 * @brief Check if an asset exists and is active
 * @param asset_id Asset identifier
 * @return True if exists and active, false otherwise
 */
bool asset_exists(const char* asset_id);

/**
 * @brief Remove a dynamic asset from registry
 * @param asset_id Asset identifier
 * @return True if successful, false if not found
 */
bool remove_dynamic_asset(const char* asset_id);

// Lifecycle Management

/**
 * @brief Refresh asset expiration time
 * @param asset_id Asset identifier
 * @param additional_hours Additional hours to add to expiration
 * @return True if successful, false if not found
 */
bool refresh_asset_expiration(const char* asset_id, uint32_t additional_hours);

/**
 * @brief Mark asset as expired immediately
 * @param asset_id Asset identifier
 * @return True if successful, false if not found
 */
bool expire_asset(const char* asset_id);

/**
 * @brief Check if an asset has expired
 * @param asset_id Asset identifier
 * @return True if expired, false if still valid or not found
 */
bool is_asset_expired(const char* asset_id);

/**
 * @brief Clean up all expired assets
 * @return Number of assets cleaned up
 */
uint32_t cleanup_expired_assets(void);

/**
 * @brief Clean up all assets of a specific type
 * @param type Asset type to clean up
 * @return Number of assets cleaned up
 */
uint32_t cleanup_assets_by_type(DynamicAssetType type);

// Asset Information and Statistics

/**
 * @brief Get asset metadata
 * @param asset_id Asset identifier
 * @param asset Pointer to asset structure to fill
 * @return True if successful, false if not found
 */
bool get_asset_metadata(const char* asset_id, DynamicAsset* asset);

/**
 * @brief Get asset registry statistics
 * @param stats Pointer to statistics structure to fill
 * @return True if successful, false on error
 */
bool get_asset_statistics(AssetRegistryStats* stats);

/**
 * @brief Get type name string
 * @param type Asset type
 * @return String representation of asset type
 */
const char *get_asset_type_name(DynamicAssetType type);

/**
 * @brief Get protection level name string
 * @param level Protection level
 * @return String representation of protection level
 */
const char *get_protection_level_name(AssetProtectionLevel level);

// Asset Verification and Integrity

/**
 * @brief Verify asset integrity using HMAC
 * @param asset_id Asset identifier
 * @return True if integrity verified, false if corrupted or not found
 */
bool verify_asset_integrity(const char* asset_id);

/**
 * @brief Verify all assets in registry
 * @param corrupted_count Pointer to store count of corrupted assets
 * @return True if all assets valid, false if any corrupted
 */
bool verify_all_assets(uint32_t* corrupted_count);

// Bulk Operations

/**
 * @brief Export all active assets (encrypted)
 * @param buffer Buffer to store exported data
 * @param buffer_size Size of buffer (input) and actual size (output)
 * @return True if successful, false on error
 */
bool export_assets(uint8_t* buffer, size_t* buffer_size);

/**
 * @brief Import assets from encrypted buffer
 * @param buffer Buffer containing exported data
 * @param buffer_size Size of data to import
 * @return True if successful, false on error
 */
bool import_assets(const uint8_t* buffer, size_t buffer_size);

/**
 * @brief Clear all assets from registry (secure cleanup)
 */
void clear_all_assets(void);

#ifdef __cplusplus
}

#endif

#endif // DYNAMIC_ASSETS_H
