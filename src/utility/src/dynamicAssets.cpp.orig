/**
 * @file dynamicAssets.cpp
 * @brief Implementation of dynamic asset protection system
 */

#include "dynamicAssets.h"
#include "crypto.h"
#include "secureMemory.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

// Internal asset registry
static DynamicAsset* asset_registry[MAX_DYNAMIC_ASSETS] = {0};
static uint32_t asset_count = 0;
static AssetRegistryStats registry_stats = {0};
static bool is_initialized = false;

// Master encryption context for dynamic assets
static AESContext* master_asset_ctx = NULL;

// Fixed master key for dynamic assets (derived from constant string)
static const char* DYNAMIC_ASSET_MASTER_SEED = "CarMaintenance_DynamicAsset_MasterKey_v1.0.0";

/**
 * @brief Initialize master encryption context with deterministic key
 */
static bool init_master_encryption(void) {
    // Derive deterministic key from seed string
    uint8_t derived_key[32];
    uint8_t iv_hash[32];
    uint8_t derived_iv[16];
    
    // Hash the seed to get key
    if (!sha256_hash_string(DYNAMIC_ASSET_MASTER_SEED, derived_key)) {
        fprintf(stderr, "Failed to derive dynamic asset master key\n");
        return false;
    }
    
    // Hash a variation for IV
    const char* iv_seed = "CarMaintenance_DynamicAsset_IV_v1.0.0";
    if (!sha256_hash_string(iv_seed, iv_hash)) {
        fprintf(stderr, "Failed to derive dynamic asset IV\n");
        secure_memzero(derived_key, sizeof(derived_key));
        return false;
    }
    
    // Use first 16 bytes of hash as IV
    memcpy(derived_iv, iv_hash, 16);
    
    // Create AES context with derived key
    master_asset_ctx = aes_context_create_from_key(derived_key, 32, derived_iv);
    
    // Clean up sensitive material
    secure_memzero(derived_key, sizeof(derived_key));
    secure_memzero(iv_hash, sizeof(iv_hash));
    secure_memzero(derived_iv, sizeof(derived_iv));
    
    if (!master_asset_ctx) {
        fprintf(stderr, "Failed to create dynamic asset encryption context\n");
        return false;
    }
    
    return true;
}

/**
 * @brief Find asset index by ID
 */
static int find_asset_index(const char* asset_id) {
    if (!asset_id) return -1;
    
    for (uint32_t i = 0; i < asset_count; i++) {
        if (asset_registry[i] && 
            strcmp(asset_registry[i]->asset_id, asset_id) == 0) {
            return (int)i;
        }
    }
    return -1;
}

/**
 * @brief Encrypt asset data
 */
static bool encrypt_asset_data(const void* plaintext, size_t plaintext_len,
                               uint8_t** ciphertext, size_t* ciphertext_len,
                               AssetProtectionLevel protection_level) {
    if (!plaintext || plaintext_len == 0 || !ciphertext || !ciphertext_len) {
        return false;
    }
    
    if (!master_asset_ctx) {
        fprintf(stderr, "Master encryption context not initialized\n");
        return false;
    }
    
    // Allocate buffer for ciphertext (plaintext + padding + AES block size for CBC)
    size_t max_ciphertext_len = plaintext_len + AES_BLOCK_SIZE + 16;
    *ciphertext = (uint8_t*)secure_malloc(max_ciphertext_len);
    if (!*ciphertext) {
        return false;
    }
    
    // Encrypt the data using AES-CBC
    size_t actual_len = aes_encrypt_cbc(master_asset_ctx, (const uint8_t*)plaintext, 
                                        plaintext_len, *ciphertext, max_ciphertext_len);
    if (actual_len == 0) {
        secure_free(*ciphertext, max_ciphertext_len);
        *ciphertext = NULL;
        return false;
    }
    
    *ciphertext_len = actual_len;
    registry_stats.encryption_operations++;
    registry_stats.total_bytes_encrypted += plaintext_len;
    
    return true;
}

/**
 * @brief Decrypt asset data
 */
static bool decrypt_asset_data(const uint8_t* ciphertext, size_t ciphertext_len,
                               void* plaintext, size_t* plaintext_len) {
    if (!ciphertext || ciphertext_len == 0 || !plaintext || !plaintext_len) {
        return false;
    }
    
    if (!master_asset_ctx) {
        fprintf(stderr, "Master encryption context not initialized\n");
        return false;
    }
    
    // Decrypt the data using AES-CBC
    size_t actual_len = aes_decrypt_cbc(master_asset_ctx, ciphertext, ciphertext_len,
                                        (uint8_t*)plaintext, *plaintext_len);
    if (actual_len == 0) {
        return false;
    }
    
    *plaintext_len = actual_len;
    registry_stats.decryption_operations++;
    registry_stats.total_bytes_decrypted += actual_len;
    
    return true;
}

/**
 * @brief Generate HMAC for asset integrity
 */
static bool generate_asset_hmac(const uint8_t* data, size_t data_len,
                               uint8_t* hmac) {
    if (!data || data_len == 0 || !hmac) {
        return false;
    }
    
    // Use SHA256 hash for HMAC (simplified - proper HMAC would use keyed hash)
    HashContext* hash_ctx = hash_context_create();
    if (!hash_ctx) {
        return false;
    }
    
    if (!hash_update(hash_ctx, data, data_len) ||
        !hash_finalize(hash_ctx)) {
        hash_context_destroy(hash_ctx);
        return false;
    }
    
    if (!hash_get_result(hash_ctx, hmac)) {
        hash_context_destroy(hash_ctx);
        return false;
    }
    
    hash_context_destroy(hash_ctx);
    return true;
}

/**
 * @brief Verify asset HMAC
 */
static bool verify_asset_hmac(const uint8_t* data, size_t data_len,
                              const uint8_t* expected_hmac) {
    uint8_t calculated_hmac[32];
    
    if (!generate_asset_hmac(data, data_len, calculated_hmac)) {
        return false;
    }
    
    bool match = (memcmp(calculated_hmac, expected_hmac, 32) == 0);
    secure_memzero(calculated_hmac, sizeof(calculated_hmac));
    
    return match;
}

bool dynamic_assets_init(void) {
    if (is_initialized) {
        return true;
    }
    
    // Note: Secure memory subsystem is initialized globally,
    // no need to call secure_memory_init() here
    
    // Initialize master encryption
    if (!init_master_encryption()) {
        return false;
    }
    
    // Clear registry
    memset(asset_registry, 0, sizeof(asset_registry));
    asset_count = 0;
    memset(&registry_stats, 0, sizeof(registry_stats));
    
    is_initialized = true;
    return true;
}

void dynamic_assets_cleanup(void) {
    if (!is_initialized) {
        return;
    }
    
    // Clean up all assets
    clear_all_assets();
    
    // Destroy master encryption context
    if (master_asset_ctx) {
        aes_context_destroy(master_asset_ctx);
        master_asset_ctx = NULL;
    }
    
    is_initialized = false;
}

bool register_dynamic_asset(const char* asset_id,
                           DynamicAssetType type,
                           const void* data,
                           size_t data_len,
                           AssetProtectionLevel protection_level,
                           uint32_t expiration_hours) {
    if (!is_initialized) {
        fprintf(stderr, "Dynamic assets system not initialized\n");
        return false;
    }
    
    if (!asset_id || !data || data_len == 0 || data_len > MAX_ASSET_DATA_SIZE) {
        return false;
    }
    
    // Check if asset already exists
    if (find_asset_index(asset_id) >= 0) {
        fprintf(stderr, "Asset %s already exists\n", asset_id);
        return false;
    }
    
    // Check registry capacity
    if (asset_count >= MAX_DYNAMIC_ASSETS) {
        fprintf(stderr, "Asset registry full\n");
        return false;
    }
    
    // Allocate new asset
    DynamicAsset* asset = (DynamicAsset*)secure_malloc(sizeof(DynamicAsset));
    if (!asset) {
        return false;
    }
    
    memset(asset, 0, sizeof(DynamicAsset));
    
    // Copy asset ID
    strncpy(asset->asset_id, asset_id, MAX_ASSET_ID_SIZE - 1);
    asset->asset_id[MAX_ASSET_ID_SIZE - 1] = '\0';
    
    // Set asset properties
    asset->type = type;
    asset->protection_level = protection_level;
    asset->creation_time = time(NULL);
    asset->last_access_time = asset->creation_time;
    asset->access_count = 0;
    asset->is_active = true;
    asset->requires_cleanup = false;
    
    // Calculate expiration time
    if (expiration_hours > 0) {
        asset->expiration_time = asset->creation_time + (expiration_hours * 3600);
    } else {
        asset->expiration_time = 0; // Never expires
    }
    
    // Encrypt asset data
    if (!encrypt_asset_data(data, data_len, &asset->encrypted_data,
                           &asset->encrypted_len, protection_level)) {
        secure_free(asset, sizeof(DynamicAsset));
        return false;
    }
    
    // Generate HMAC for integrity (if enhanced or maximum protection)
    if (protection_level >= PROTECTION_ENHANCED) {
        if (!generate_asset_hmac(asset->encrypted_data, asset->encrypted_len,
                                asset->hmac)) {
            secure_free(asset->encrypted_data, asset->encrypted_len);
            secure_free(asset, sizeof(DynamicAsset));
            return false;
        }
    }
    
    // Add to registry
    asset_registry[asset_count++] = asset;
    registry_stats.total_assets++;
    registry_stats.active_assets++;
    
    return true;
}

bool retrieve_dynamic_asset(const char* asset_id,
                           void* data,
                           size_t* data_len) {
    if (!is_initialized || !asset_id || !data || !data_len) {
        return false;
    }
    
    int index = find_asset_index(asset_id);
    if (index < 0) {
        return false;
    }
    
    DynamicAsset* asset = asset_registry[index];
    
    // Check if expired
    if (asset->expiration_time > 0 && time(NULL) > asset->expiration_time) {
        asset->is_active = false;
        return false;
    }
    
    // Verify integrity if required
    if (asset->protection_level >= PROTECTION_ENHANCED) {
        if (!verify_asset_hmac(asset->encrypted_data, asset->encrypted_len,
                              asset->hmac)) {
            fprintf(stderr, "Asset %s failed integrity check\n", asset_id);
            return false;
        }
    }
    
    // Decrypt asset data
    if (!decrypt_asset_data(asset->encrypted_data, asset->encrypted_len,
                           data, data_len)) {
        return false;
    }
    
    // Update access statistics
    asset->last_access_time = time(NULL);
    asset->access_count++;
    
    return true;
}

bool update_dynamic_asset(const char* asset_id,
                         const void* data,
                         size_t data_len) {
    if (!is_initialized || !asset_id || !data || data_len == 0) {
        return false;
    }
    
    int index = find_asset_index(asset_id);
    if (index < 0) {
        return false;
    }
    
    DynamicAsset* asset = asset_registry[index];
    
    // Free old encrypted data
    if (asset->encrypted_data) {
        secure_free(asset->encrypted_data, asset->encrypted_len);
        asset->encrypted_data = NULL;
        asset->encrypted_len = 0;
    }
    
    // Encrypt new data
    if (!encrypt_asset_data(data, data_len, &asset->encrypted_data,
                           &asset->encrypted_len, asset->protection_level)) {
        return false;
    }
    
    // Update HMAC if required
    if (asset->protection_level >= PROTECTION_ENHANCED) {
        if (!generate_asset_hmac(asset->encrypted_data, asset->encrypted_len,
                                asset->hmac)) {
            return false;
        }
    }
    
    // Update timestamps
    asset->last_access_time = time(NULL);
    
    return true;
}

bool asset_exists(const char* asset_id) {
    if (!is_initialized || !asset_id) {
        return false;
    }
    
    int index = find_asset_index(asset_id);
    if (index < 0) {
        return false;
    }
    
    return asset_registry[index]->is_active;
}

bool remove_dynamic_asset(const char* asset_id) {
    if (!is_initialized || !asset_id) {
        return false;
    }
    
    int index = find_asset_index(asset_id);
    if (index < 0) {
        return false;
    }
    
    DynamicAsset* asset = asset_registry[index];
    
    // Secure cleanup of encrypted data
    if (asset->encrypted_data) {
        secure_free(asset->encrypted_data, asset->encrypted_len);
    }
    
    // Clear HMAC
    secure_memzero(asset->hmac, sizeof(asset->hmac));
    
    // Free asset structure
    secure_free(asset, sizeof(DynamicAsset));
    
    // Shift remaining assets
    for (uint32_t i = index; i < asset_count - 1; i++) {
        asset_registry[i] = asset_registry[i + 1];
    }
    asset_registry[asset_count - 1] = NULL;
    asset_count--;
    
    registry_stats.active_assets--;
    
    return true;
}

bool refresh_asset_expiration(const char* asset_id, uint32_t additional_hours) {
    if (!is_initialized || !asset_id) {
        return false;
    }
    
    int index = find_asset_index(asset_id);
    if (index < 0) {
        return false;
    }
    
    DynamicAsset* asset = asset_registry[index];
    
    if (asset->expiration_time > 0) {
        asset->expiration_time += (additional_hours * 3600);
    } else {
        // Set expiration from now
        asset->expiration_time = time(NULL) + (additional_hours * 3600);
    }
    
    return true;
}

bool expire_asset(const char* asset_id) {
    if (!is_initialized || !asset_id) {
        return false;
    }
    
    int index = find_asset_index(asset_id);
    if (index < 0) {
        return false;
    }
    
    DynamicAsset* asset = asset_registry[index];
    asset->expiration_time = time(NULL) - 1; // Set to past
    asset->is_active = false;
    asset->requires_cleanup = true;
    
    registry_stats.expired_assets++;
    
    return true;
}

bool is_asset_expired(const char* asset_id) {
    if (!is_initialized || !asset_id) {
        return false;
    }
    
    int index = find_asset_index(asset_id);
    if (index < 0) {
        return false;
    }
    
    DynamicAsset* asset = asset_registry[index];
    
    if (asset->expiration_time == 0) {
        return false; // Never expires
    }
    
    return time(NULL) > asset->expiration_time;
}

uint32_t cleanup_expired_assets(void) {
    if (!is_initialized) {
        return 0;
    }
    
    uint32_t cleaned = 0;
    time_t now = time(NULL);
    
    for (int i = (int)asset_count - 1; i >= 0; i--) {
        DynamicAsset* asset = asset_registry[i];
        
        if (asset->expiration_time > 0 && now > asset->expiration_time) {
            if (remove_dynamic_asset(asset->asset_id)) {
                cleaned++;
            }
        }
    }
    
    registry_stats.expired_assets = 0;
    
    return cleaned;
}

uint32_t cleanup_assets_by_type(DynamicAssetType type) {
    if (!is_initialized) {
        return 0;
    }
    
    uint32_t cleaned = 0;
    
    for (int i = (int)asset_count - 1; i >= 0; i--) {
        DynamicAsset* asset = asset_registry[i];
        
        if (asset->type == type) {
            if (remove_dynamic_asset(asset->asset_id)) {
                cleaned++;
            }
        }
    }
    
    return cleaned;
}

bool get_asset_metadata(const char* asset_id, DynamicAsset* asset) {
    if (!is_initialized || !asset_id || !asset) {
        return false;
    }
    
    int index = find_asset_index(asset_id);
    if (index < 0) {
        return false;
    }
    
    // Copy asset metadata (not encrypted data)
    DynamicAsset* src = asset_registry[index];
    memcpy(asset, src, sizeof(DynamicAsset));
    asset->encrypted_data = NULL; // Don't expose pointer
    
    return true;
}

bool get_asset_statistics(AssetRegistryStats* stats) {
    if (!is_initialized || !stats) {
        return false;
    }
    
    memcpy(stats, &registry_stats, sizeof(AssetRegistryStats));
    stats->active_assets = 0;
    stats->expired_assets = 0;
    
    time_t now = time(NULL);
    for (uint32_t i = 0; i < asset_count; i++) {
        if (asset_registry[i]->is_active) {
            if (asset_registry[i]->expiration_time == 0 ||
                now <= asset_registry[i]->expiration_time) {
                stats->active_assets++;
            } else {
                stats->expired_assets++;
            }
        }
    }
    
    return true;
}

const char* get_asset_type_name(DynamicAssetType type) {
    switch (type) {
        case ASSET_DEVICE_FINGERPRINT: return "Device Fingerprint";
        case ASSET_SESSION_TOKEN:      return "Session Token";
        case ASSET_SESSION_KEY:        return "Session Key";
        case ASSET_RUNTIME_KEY:        return "Runtime Key";
        case ASSET_SESSION_DATA:       return "Session Data";
        case ASSET_APP_STATE:          return "Application State";
        case ASSET_HMAC_KEY:           return "HMAC Key";
        case ASSET_CUSTOM:             return "Custom Asset";
        default:                       return "Unknown";
    }
}

const char* get_protection_level_name(AssetProtectionLevel level) {
    switch (level) {
        case PROTECTION_BASIC:    return "Basic AES-256";
        case PROTECTION_ENHANCED: return "AES-256 + HMAC";
        case PROTECTION_MAXIMUM:  return "AES-256 + HMAC + Obfuscation";
        default:                  return "Unknown";
    }
}

bool verify_asset_integrity(const char* asset_id) {
    if (!is_initialized || !asset_id) {
        return false;
    }
    
    int index = find_asset_index(asset_id);
    if (index < 0) {
        return false;
    }
    
    DynamicAsset* asset = asset_registry[index];
    
    if (asset->protection_level < PROTECTION_ENHANCED) {
        return true; // No HMAC to verify
    }
    
    return verify_asset_hmac(asset->encrypted_data, asset->encrypted_len,
                            asset->hmac);
}

bool verify_all_assets(uint32_t* corrupted_count) {
    if (!is_initialized) {
        return false;
    }
    
    uint32_t corrupted = 0;
    
    for (uint32_t i = 0; i < asset_count; i++) {
        if (!verify_asset_integrity(asset_registry[i]->asset_id)) {
            corrupted++;
        }
    }
    
    if (corrupted_count) {
        *corrupted_count = corrupted;
    }
    
    return corrupted == 0;
}

bool export_assets(uint8_t* buffer, size_t* buffer_size) {
    // Simplified implementation - would need proper serialization
    if (!is_initialized || !buffer || !buffer_size) {
        return false;
    }
    
    // Not implemented in this version
    *buffer_size = 0;
    return false;
}

bool import_assets(const uint8_t* buffer, size_t buffer_size) {
    // Simplified implementation - would need proper deserialization
    if (!is_initialized || !buffer || buffer_size == 0) {
        return false;
    }
    
    // Not implemented in this version
    return false;
}

void clear_all_assets(void) {
    if (!is_initialized) {
        return;
    }
    
    for (uint32_t i = 0; i < asset_count; i++) {
        if (asset_registry[i]) {
            if (asset_registry[i]->encrypted_data) {
                secure_free(asset_registry[i]->encrypted_data,
                          asset_registry[i]->encrypted_len);
            }
            secure_memzero(asset_registry[i]->hmac, 
                         sizeof(asset_registry[i]->hmac));
            secure_free(asset_registry[i], sizeof(DynamicAsset));
            asset_registry[i] = NULL;
        }
    }
    
    asset_count = 0;
    registry_stats.active_assets = 0;
}
