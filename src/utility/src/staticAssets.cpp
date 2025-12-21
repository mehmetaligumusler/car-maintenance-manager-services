/**
 * @file staticAssets.cpp
 * @brief Implementation of static asset protection
 *
 * This file implements the asset registry and management system
 * for tracking and protecting static assets in the application.
 */

#include "staticAssets.h"
#include "secureMemory.h"
#include <cstring>
#include <vector>

// ==================== Asset Registry ====================

/// @brief Global asset registry
static std::vector<StaticAssetInfo> *asset_registry = nullptr;

/// @brief Registry initialization flag
static bool registry_initialized = false;

/**
 * @brief Initialize static asset protection system
 */
bool static_assets_init() {
  if (registry_initialized) {
    return true;
  }

  asset_registry = new std::vector<StaticAssetInfo>();

  if (asset_registry == nullptr) {
    return false;
  }

  registry_initialized = true;
  return true;
}

/**
 * @brief Clean up static asset protection system
 */
void static_assets_cleanup() {
  if (asset_registry != nullptr) {
    asset_registry->clear();
    delete asset_registry;
    asset_registry = nullptr;
  }

  registry_initialized = false;
}

/**
 * @brief Register a static asset for tracking
 */
bool register_static_asset(const StaticAssetInfo* asset_info) {
  if (!registry_initialized) {
    if (!static_assets_init()) {
      return false;
    }
  }

  if (asset_info == nullptr || asset_registry == nullptr) {
    return false;
  }

  // Create a copy of asset info
  StaticAssetInfo info_copy;
  info_copy.name = asset_info->name;
  info_copy.type = asset_info->type;
  info_copy.protection = asset_info->protection;
  info_copy.size = asset_info->size;
  info_copy.location = asset_info->location;
  asset_registry->push_back(info_copy);
  return true;
}

/**
 * @brief Get list of all registered assets
 */
const StaticAssetInfo **get_registered_assets(size_t* count) {
  if (!registry_initialized || asset_registry == nullptr) {
    if (count != nullptr) {
      *count = 0;
    }

    return nullptr;
  }

  if (count != nullptr) {
    *count = asset_registry->size();
  }

  if (asset_registry->empty()) {
    return nullptr;
  }

  // Return pointer to internal data
  // Note: This is safe as long as registry is not modified
  return reinterpret_cast<const StaticAssetInfo **>(asset_registry->data());
}

// ==================== Auto-Registration of Known Assets ====================

/**
 * @brief Helper class for auto-registering assets at startup
 */
class AssetAutoRegister {
 public:
  AssetAutoRegister() {
    // Initialize system
    static_assets_init();
    // Register known cryptographic keys
    StaticAssetInfo aes_key_asset;
    aes_key_asset.name = "AES_MASTER_KEY";
    aes_key_asset.description = "Master encryption key for AES operations";
    aes_key_asset.type = ASSET_TYPE_KEY;
    aes_key_asset.protection = PROTECTION_WHITEBOX;
    aes_key_asset.size = 32;  // 256-bit key
    aes_key_asset.location = "src/utility/src/storageEncryption.cpp";
    aes_key_asset.source = nullptr;
    aes_key_asset.creation_time = 0;
    aes_key_asset.deletion_time = 0;
    aes_key_asset.default_value = nullptr;
    aes_key_asset.cia = {true, true, true, true, nullptr};
    aes_key_asset.checksum = 0;
    register_static_asset(&aes_key_asset);
    // Register session key
    StaticAssetInfo session_key_asset;
    session_key_asset.name = "SESSION_KEY";
    session_key_asset.description = "Session encryption key";
    session_key_asset.type = ASSET_TYPE_KEY;
    session_key_asset.protection = PROTECTION_ENCRYPTION;
    session_key_asset.size = 32;  // 256-bit key
    session_key_asset.location = "src/utility/src/deviceSecurity.cpp";
    session_key_asset.source = nullptr;
    session_key_asset.creation_time = 0;
    session_key_asset.deletion_time = 0;
    session_key_asset.default_value = nullptr;
    session_key_asset.cia = {true, true, true, true, nullptr};
    session_key_asset.checksum = 0;
    register_static_asset(&session_key_asset);
    // Register HMAC key
    StaticAssetInfo hmac_key_asset;
    hmac_key_asset.name = "HMAC_KEY";
    hmac_key_asset.description = "HMAC authentication key";
    hmac_key_asset.type = ASSET_TYPE_KEY;
    hmac_key_asset.protection = PROTECTION_ENCRYPTION;
    hmac_key_asset.size = 32;  // 256-bit key
    hmac_key_asset.location = "src/utility/src/deviceSecurity.cpp";
    hmac_key_asset.source = nullptr;
    hmac_key_asset.creation_time = 0;
    hmac_key_asset.deletion_time = 0;
    hmac_key_asset.default_value = nullptr;
    hmac_key_asset.cia = {true, true, true, true, nullptr};
    hmac_key_asset.checksum = 0;
    register_static_asset(&hmac_key_asset);
    // Register password salt
    StaticAssetInfo salt_asset;
    salt_asset.name = "PASSWORD_SALT";
    salt_asset.description = "Password hashing salt";
    salt_asset.type = ASSET_TYPE_SECRET;
    salt_asset.protection = PROTECTION_OBFUSCATION;
    salt_asset.size = 32;
    salt_asset.location = "src/carmaintenance/src/user_authentication.cpp";
    salt_asset.source = nullptr;
    salt_asset.creation_time = 0;
    salt_asset.deletion_time = 0;
    salt_asset.default_value = nullptr;
    salt_asset.cia = {true, true, false, false, nullptr};
    salt_asset.checksum = 0;
    register_static_asset(&salt_asset);
    // Register AES S-box
    StaticAssetInfo sbox_asset;
    sbox_asset.name = "AES_SBOX";
    sbox_asset.description = "AES S-box lookup table";
    sbox_asset.type = ASSET_TYPE_RESOURCE;
    sbox_asset.protection = PROTECTION_NONE;  // Publicly known constant
    sbox_asset.size = 256;
    sbox_asset.location = "src/utility/src/storageEncryption.cpp";
    sbox_asset.source = nullptr;
    sbox_asset.creation_time = 0;
    sbox_asset.deletion_time = 0;
    sbox_asset.default_value = nullptr;
    sbox_asset.cia = {false, true, true, false, nullptr};
    sbox_asset.checksum = 0;
    register_static_asset(&sbox_asset);
    // Register application version
    StaticAssetInfo version_asset;
    version_asset.name = "APP_VERSION";
    version_asset.description = "Application version string";
    version_asset.type = ASSET_TYPE_CONFIG;
    version_asset.protection = PROTECTION_OBFUSCATION;
    version_asset.size = 8;
    version_asset.location = "src/utility/header/staticAssets.h";
    version_asset.source = nullptr;
    version_asset.creation_time = 0;
    version_asset.deletion_time = 0;
    version_asset.default_value = nullptr;
    version_asset.cia = {false, true, true, false, nullptr};
    version_asset.checksum = 0;
    register_static_asset(&version_asset);
    // Register database configuration
    StaticAssetInfo db_config_asset;
    db_config_asset.name = "DB_CONN_STRING";
    db_config_asset.description = "Database connection string";
    db_config_asset.type = ASSET_TYPE_CONFIG;
    db_config_asset.protection = PROTECTION_OBFUSCATION;
    db_config_asset.size = 64;
    db_config_asset.location = "src/carmaintenance/header/database.h";
    db_config_asset.source = nullptr;
    db_config_asset.creation_time = 0;
    db_config_asset.deletion_time = 0;
    db_config_asset.default_value = nullptr;
    db_config_asset.cia = {true, true, true, true, nullptr};
    db_config_asset.checksum = 0;
    register_static_asset(&db_config_asset);
  }
};

// Auto-register assets at program startup
static AssetAutoRegister auto_register;
