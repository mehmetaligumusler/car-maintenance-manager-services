/**
 * @file staticAssets.h
 * @brief Protection for static assets (strings, keys, hash values)
 *
 * This file implements compile-time string obfuscation using XOR encryption
 * to protect static strings, configuration values, and sensitive constants
 * from being easily visible in binaries.
 *
 * Usage:
 *   const char* protected_str = DECRYPT_STRING(PROTECT_STRING("my secret"));
 *   // Use protected_str...
 *   FREE_PROTECTED_STRING(protected_str);
 */

#ifndef STATIC_ASSETS_H
#define STATIC_ASSETS_H

#include "commonTypes.h"
#include "secureMemory.h"
#include <cstdint>
#include <cstddef>
#include <ctime>

#ifdef __cplusplus
extern "C" {
#endif

// ==================== Compile-Time String Obfuscation ====================

/**
 * @brief Compile-time XOR key for string obfuscation
 * NOTE: Change this value for your project to generate unique obfuscation
 */
#define OBFUSCATION_KEY 0xAB

/**
 * @brief Obfuscated string structure
 */
typedef struct {
  const char *data;      ///< XOR-encrypted string data
  size_t length;         ///< Length of string (excluding null terminator)
  uint8_t key;           ///< XOR key used for encryption
} ObfuscatedString;

/**
 * @brief Helper macro to obfuscate a single character at compile time
 */
#ifndef OBFUSCATE_CHAR
#define OBFUSCATE_CHAR(c, key) ((char)((c) ^ (key)))
#endif

/**
 * @brief Macro to create an obfuscated string at compile time
 *
 * This macro XORs each character with the obfuscation key.
 * The string appears encrypted in the binary.
 *
 * Example:
 *   PROTECT_STRING("secret")
 */
#define PROTECT_STRING(str) \
  []() -> ObfuscatedString { \
    static constexpr char obf_data[] = { \
                                         OBFUSCATE_CHAR(str[0], OBFUSCATION_KEY), \
                                         OBFUSCATE_CHAR(str[1], OBFUSCATION_KEY), \
                                         OBFUSCATE_CHAR(str[2], OBFUSCATION_KEY), \
                                         OBFUSCATE_CHAR(str[3], OBFUSCATION_KEY), \
                                         OBFUSCATE_CHAR(str[4], OBFUSCATION_KEY), \
                                         OBFUSCATE_CHAR(str[5], OBFUSCATION_KEY), \
                                         OBFUSCATE_CHAR(str[6], OBFUSCATION_KEY), \
                                         OBFUSCATE_CHAR(str[7], OBFUSCATION_KEY), \
                                         0 \
                                       }; \
    ObfuscatedString result = {obf_data, sizeof(obf_data) - 1, OBFUSCATION_KEY}; \
    return result; \
  }()

/**
 * @brief Decrypt an obfuscated string at runtime
 *
 * @param obf_str Obfuscated string structure
 * @return Decrypted string (must be freed with FREE_PROTECTED_STRING)
 *
 * Example:
 *   const char* str = DECRYPT_STRING(PROTECT_STRING("secret"));
 */
static inline char *decrypt_obfuscated_string(const ObfuscatedString* obf_str) {
  if (obf_str == nullptr || obf_str->data == nullptr) {
    return nullptr;
  }

  // Allocate secure memory for decrypted string
  char *decrypted = static_cast<char *>(secure_malloc(obf_str->length + 1));

  if (decrypted == nullptr) {
    return nullptr;
  }

  // XOR decrypt each character
  for (size_t i = 0; i < obf_str->length; i++) {
    decrypted[i] = obf_str->data[i] ^ obf_str->key;
  }

  decrypted[obf_str->length] = '\0';
  return decrypted;
}

/**
 * @brief Macro to decrypt a protected string
 */
#define DECRYPT_STRING(obf_str) \
  ([&]() { \
    ObfuscatedString _obf = obf_str; \
    return decrypt_obfuscated_string(&_obf); \
  }())

/**
 * @brief Free a decrypted protected string
 *
 * @param str String to free (from DECRYPT_STRING)
 * @param len Length of string
 */
#define FREE_PROTECTED_STRING(str, len) \
  do { \
    if (str != nullptr) { \
      secure_memzero(str, len); \
      secure_free(str, len + 1); \
      str = nullptr; \
    } \
  } while(0)

// ==================== Protected Static Assets ====================

/**
 * @brief Asset types for classification
 */
typedef enum {
  ASSET_TYPE_KEY = 0,          ///< Cryptographic key
  ASSET_TYPE_HASH = 1,         ///< Hash value
  ASSET_TYPE_CONFIG = 2,       ///< Configuration string
  ASSET_TYPE_SECRET = 3,       ///< Secret value
  ASSET_TYPE_RESOURCE = 4      ///< Resource identifier
} AssetType;

/**
 * @brief Protection level for assets
 */
typedef enum {
  PROTECTION_NONE = 0,         ///< No protection
  PROTECTION_OBFUSCATION = 1,  ///< XOR obfuscation
  PROTECTION_ENCRYPTION = 2,   ///< AES encryption
  PROTECTION_WHITEBOX = 3      ///< Whitebox cryptography
} ProtectionLevel;

/**
 * @brief CIA protection scheme for assets
 */
typedef struct {
  bool confidentiality;        ///< Confidentiality required (encryption)
  bool integrity;              ///< Integrity required (hash/HMAC)
  bool availability;           ///< Availability requirements
  bool authentication;         ///< Authentication required
  const char *details;         ///< Protection implementation details
} CIAProtectionScheme;

/**
 * @brief Static asset metadata (CEN429 compliant)
 */
typedef struct {
  const char *name;            ///< Asset name/identifier
  const char *description;     ///< Detailed description of the asset
  AssetType type;              ///< Asset type
  ProtectionLevel protection;  ///< Protection level applied
  size_t size;                 ///< Size in bytes
  const char *location;        ///< Source file location
  const char *source;          ///< Data source (DB, Table, Column, etc.)
  time_t creation_time;        ///< Asset creation timestamp
  time_t deletion_time;        ///< Scheduled deletion time (0 = never)
  const char *default_value;   ///< Default value (if applicable)
  CIAProtectionScheme cia;     ///< CIA protection scheme
  uint32_t checksum;           ///< Integrity checksum
} StaticAssetInfo;

/**
 * @brief Initialize static asset protection system
 * @return True if successful, false on error
 */
bool static_assets_init();

/**
 * @brief Clean up static asset protection system
 */
void static_assets_cleanup();

/**
 * @brief Register a static asset for tracking
 *
 * @param asset_info Asset metadata
 * @return True if successful, false on error
 */
bool register_static_asset(const StaticAssetInfo* asset_info);

/**
 * @brief Get list of all registered assets
 *
 * @param count Output parameter for asset count
 * @return Array of asset info structures, or NULL on error
 */
const StaticAssetInfo **get_registered_assets(size_t* count);

// ==================== Predefined Protected Assets ====================

/**
 * @brief Example: Application version string (obfuscated)
 */
#define APP_VERSION_OBFUSCATED PROTECT_STRING("1.0.0")

/**
 * @brief Example: Database connection string template (obfuscated)
 */
#define DB_CONN_TEMPLATE_OBFUSCATED PROTECT_STRING("sqlite")

/**
 * @brief Example: Default salt for hashing (obfuscated)
 */
#define DEFAULT_SALT_OBFUSCATED PROTECT_STRING("CarMain")

#ifdef __cplusplus
}

#endif

#endif // STATIC_ASSETS_H
