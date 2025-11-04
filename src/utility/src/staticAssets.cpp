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
static std::vector<StaticAssetInfo>* asset_registry = nullptr;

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
const StaticAssetInfo** get_registered_assets(size_t* count) {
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
    return reinterpret_cast<const StaticAssetInfo**>(asset_registry->data());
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
        StaticAssetInfo aes_key_asset = {
            "AES_MASTER_KEY",
            ASSET_TYPE_KEY,
            PROTECTION_WHITEBOX,
            32,  // 256-bit key
            "src/utility/src/storageEncryption.cpp"
        };
        register_static_asset(&aes_key_asset);
        
        // Register session key
        StaticAssetInfo session_key_asset = {
            "SESSION_KEY",
            ASSET_TYPE_KEY,
            PROTECTION_ENCRYPTION,
            32,  // 256-bit key
            "src/utility/src/deviceSecurity.cpp"
        };
        register_static_asset(&session_key_asset);
        
        // Register HMAC key
        StaticAssetInfo hmac_key_asset = {
            "HMAC_KEY",
            ASSET_TYPE_KEY,
            PROTECTION_ENCRYPTION,
            32,  // 256-bit key
            "src/utility/src/deviceSecurity.cpp"
        };
        register_static_asset(&hmac_key_asset);
        
        // Register password salt
        StaticAssetInfo salt_asset = {
            "PASSWORD_SALT",
            ASSET_TYPE_SECRET,
            PROTECTION_OBFUSCATION,
            32,
            "src/carmaintenance/src/user_authentication.cpp"
        };
        register_static_asset(&salt_asset);
        
        // Register AES S-box
        StaticAssetInfo sbox_asset = {
            "AES_SBOX",
            ASSET_TYPE_RESOURCE,
            PROTECTION_NONE,  // Publicly known constant
            256,
            "src/utility/src/storageEncryption.cpp"
        };
        register_static_asset(&sbox_asset);
        
        // Register application version
        StaticAssetInfo version_asset = {
            "APP_VERSION",
            ASSET_TYPE_CONFIG,
            PROTECTION_OBFUSCATION,
            8,
            "src/utility/header/staticAssets.h"
        };
        register_static_asset(&version_asset);
        
        // Register database configuration
        StaticAssetInfo db_config_asset = {
            "DB_CONN_STRING",
            ASSET_TYPE_CONFIG,
            PROTECTION_OBFUSCATION,
            64,
            "src/carmaintenance/header/database.h"
        };
        register_static_asset(&db_config_asset);
    }
};

// Auto-register assets at program startup
static AssetAutoRegister auto_register;
