/**
 * @file softHsm.cpp
 * @brief SoftHSM PKCS#11 Integration Implementation
 *
 * Educational implementation of PKCS#11 interface for HSM operations.
 * For production, link against the actual SoftHSM PKCS#11 library.
 */

#include "../header/softHsm.h"
#include "../header/crypto.h"
#include "../header/secureMemory.h"
#include <cstring>
#include <cstdlib>
#include <cstdio>
#include <ctime>

/* ============================================================================
 * SIMULATED HSM STORAGE
 * ============================================================================ */

/// Maximum stored objects
#define MAX_STORED_OBJECTS 64

/// Simulated key storage
typedef struct {
    HSM_OBJECT_HANDLE handle;
    HSMKeyAttributes attrs;
    uint8_t key_data[512];  // Key material
    size_t key_data_len;
    bool in_use;
} StoredObject;

/// Simulated slot data
typedef struct {
    bool initialized;
    char token_label[HSM_MAX_LABEL_LEN + 1];
    char so_pin[HSM_MAX_PIN_LEN + 1];
    char user_pin[HSM_MAX_PIN_LEN + 1];
    bool user_pin_initialized;
    StoredObject objects[MAX_STORED_OBJECTS];
    uint32_t object_count;
} SimulatedSlot;

/// Global state
static SimulatedSlot g_slots[HSM_MAX_SLOTS];
static uint32_t g_next_handle = 1;
static bool g_hsm_initialized = false;

/* ============================================================================
 * HELPER FUNCTIONS
 * ============================================================================ */

static uint32_t get_next_handle(void) {
    return g_next_handle++;
}

static StoredObject* find_object(SimulatedSlot* slot, HSM_OBJECT_HANDLE handle) {
    for (uint32_t i = 0; i < MAX_STORED_OBJECTS; i++) {
        if (slot->objects[i].in_use && slot->objects[i].handle == handle) {
            return &slot->objects[i];
        }
    }
    return NULL;
}

static StoredObject* allocate_object(SimulatedSlot* slot) {
    for (uint32_t i = 0; i < MAX_STORED_OBJECTS; i++) {
        if (!slot->objects[i].in_use) {
            slot->objects[i].in_use = true;
            slot->objects[i].handle = get_next_handle();
            slot->object_count++;
            return &slot->objects[i];
        }
    }
    return NULL;
}

static void generate_random_bytes(uint8_t* buffer, size_t len) {
    for (size_t i = 0; i < len; i++) {
        buffer[i] = (uint8_t)(rand() % 256);
    }
}

/* ============================================================================
 * INITIALIZATION AND CLEANUP
 * ============================================================================ */

HSM_RV hsm_init(HSMContext* ctx, const char* library_path) {
    if (!ctx) {
        return HSM_ARGUMENTS_BAD;
    }
    
    if (g_hsm_initialized) {
        return HSM_CRYPTOKI_ALREADY_INITIALIZED;
    }
    
    // Initialize context
    memset(ctx, 0, sizeof(HSMContext));
    
    if (library_path) {
        strncpy(ctx->library_path, library_path, sizeof(ctx->library_path) - 1);
    } else {
        strncpy(ctx->library_path, "/usr/lib/softhsm/libsofthsm2.so", 
                sizeof(ctx->library_path) - 1);
    }
    
    // Initialize simulated slots
    memset(g_slots, 0, sizeof(g_slots));
    
    // Pre-initialize first slot with a token
    g_slots[0].initialized = true;
    strncpy(g_slots[0].token_label, "CarMaintenance Token", HSM_MAX_LABEL_LEN);
    strncpy(g_slots[0].so_pin, "12345678", HSM_MAX_PIN_LEN);
    
    srand((unsigned int)time(NULL));
    
    ctx->initialized = true;
    ctx->active_slot = 0;
    ctx->active_session = HSM_INVALID_HANDLE;
    ctx->logged_in = false;
    
    g_hsm_initialized = true;
    
    return HSM_OK;
}

HSM_RV hsm_finalize(HSMContext* ctx) {
    if (!ctx || !ctx->initialized) {
        return HSM_CRYPTOKI_NOT_INITIALIZED;
    }
    
    // Close any active sessions
    if (ctx->active_session != HSM_INVALID_HANDLE) {
        hsm_close_session(ctx, ctx->active_session);
    }
    
    // Clear sensitive data
    for (int i = 0; i < HSM_MAX_SLOTS; i++) {
        secure_memzero(g_slots[i].so_pin, sizeof(g_slots[i].so_pin));
        secure_memzero(g_slots[i].user_pin, sizeof(g_slots[i].user_pin));
        for (int j = 0; j < MAX_STORED_OBJECTS; j++) {
            if (g_slots[i].objects[j].in_use) {
                secure_memzero(g_slots[i].objects[j].key_data, 
                              sizeof(g_slots[i].objects[j].key_data));
            }
        }
    }
    
    memset(ctx, 0, sizeof(HSMContext));
    g_hsm_initialized = false;
    
    return HSM_OK;
}

HSM_RV hsm_get_info(const HSMContext* ctx, HSMInfo* info) {
    if (!ctx || !info) {
        return HSM_ARGUMENTS_BAD;
    }
    
    if (!ctx->initialized) {
        return HSM_CRYPTOKI_NOT_INITIALIZED;
    }
    
    memset(info, 0, sizeof(HSMInfo));
    info->major = 2;
    info->minor = 40;
    strncpy(info->library_description, "CarMaintenance SoftHSM Simulator", 
            sizeof(info->library_description) - 1);
    strncpy(info->manufacturer_id, "CEN429 Project", 
            sizeof(info->manufacturer_id) - 1);
    
    return HSM_OK;
}

/* ============================================================================
 * SLOT AND TOKEN MANAGEMENT
 * ============================================================================ */

HSM_RV hsm_get_slot_list(const HSMContext* ctx, HSM_SLOT_ID* slots,
                         uint32_t* count, bool token_present) {
    if (!ctx || !count) {
        return HSM_ARGUMENTS_BAD;
    }
    
    if (!ctx->initialized) {
        return HSM_CRYPTOKI_NOT_INITIALIZED;
    }
    
    uint32_t available = 0;
    
    for (int i = 0; i < HSM_MAX_SLOTS; i++) {
        if (!token_present || g_slots[i].initialized) {
            if (slots && available < *count) {
                slots[available] = (HSM_SLOT_ID)i;
            }
            available++;
        }
    }
    
    *count = available;
    return HSM_OK;
}

HSM_RV hsm_get_slot_info(const HSMContext* ctx, HSM_SLOT_ID slot_id,
                         HSMSlotInfo* info) {
    if (!ctx || !info) {
        return HSM_ARGUMENTS_BAD;
    }
    
    if (!ctx->initialized) {
        return HSM_CRYPTOKI_NOT_INITIALIZED;
    }
    
    if (slot_id >= HSM_MAX_SLOTS) {
        return HSM_SLOT_ID_INVALID;
    }
    
    memset(info, 0, sizeof(HSMSlotInfo));
    snprintf(info->slot_description, sizeof(info->slot_description),
             "SoftHSM Slot %u", slot_id);
    strncpy(info->manufacturer_id, "SoftHSM", sizeof(info->manufacturer_id) - 1);
    info->token_present = g_slots[slot_id].initialized;
    info->hardware_version_major = 2;
    info->hardware_version_minor = 0;
    info->firmware_version_major = 2;
    info->firmware_version_minor = 6;
    
    return HSM_OK;
}

HSM_RV hsm_get_token_info(const HSMContext* ctx, HSM_SLOT_ID slot_id,
                          HSMTokenInfo* info) {
    if (!ctx || !info) {
        return HSM_ARGUMENTS_BAD;
    }
    
    if (!ctx->initialized) {
        return HSM_CRYPTOKI_NOT_INITIALIZED;
    }
    
    if (slot_id >= HSM_MAX_SLOTS) {
        return HSM_SLOT_ID_INVALID;
    }
    
    if (!g_slots[slot_id].initialized) {
        return HSM_TOKEN_NOT_PRESENT;
    }
    
    SimulatedSlot* slot = &g_slots[slot_id];
    
    memset(info, 0, sizeof(HSMTokenInfo));
    strncpy(info->label, slot->token_label, HSM_MAX_LABEL_LEN);
    strncpy(info->manufacturer_id, "SoftHSM Project", sizeof(info->manufacturer_id) - 1);
    strncpy(info->model, "SoftHSM v2", sizeof(info->model) - 1);
    snprintf(info->serial_number, sizeof(info->serial_number), "%08X", slot_id);
    
    info->max_session_count = 64;
    info->session_count = (ctx->active_session != HSM_INVALID_HANDLE) ? 1 : 0;
    info->max_rw_session_count = 64;
    info->rw_session_count = info->session_count;
    info->max_pin_len = HSM_MAX_PIN_LEN;
    info->min_pin_len = 4;
    info->total_public_memory = 1024 * 1024;
    info->free_public_memory = 512 * 1024;
    info->total_private_memory = 1024 * 1024;
    info->free_private_memory = 512 * 1024;
    
    return HSM_OK;
}

HSM_RV hsm_init_token(HSMContext* ctx, HSM_SLOT_ID slot_id,
                      const char* so_pin, size_t so_pin_len,
                      const char* label) {
    if (!ctx || !so_pin || !label) {
        return HSM_ARGUMENTS_BAD;
    }
    
    if (!ctx->initialized) {
        return HSM_CRYPTOKI_NOT_INITIALIZED;
    }
    
    if (slot_id >= HSM_MAX_SLOTS) {
        return HSM_SLOT_ID_INVALID;
    }
    
    if (so_pin_len < 4 || so_pin_len > HSM_MAX_PIN_LEN) {
        return HSM_PIN_LEN_RANGE;
    }
    
    SimulatedSlot* slot = &g_slots[slot_id];
    
    // Clear existing data
    memset(slot, 0, sizeof(SimulatedSlot));
    
    // Initialize token
    slot->initialized = true;
    strncpy(slot->token_label, label, HSM_MAX_LABEL_LEN);
    memcpy(slot->so_pin, so_pin, so_pin_len);
    slot->user_pin_initialized = false;
    
    return HSM_OK;
}

HSM_RV hsm_init_pin(HSMContext* ctx, const char* user_pin, size_t user_pin_len) {
    if (!ctx || !user_pin) {
        return HSM_ARGUMENTS_BAD;
    }
    
    if (!ctx->initialized) {
        return HSM_CRYPTOKI_NOT_INITIALIZED;
    }
    
    if (!ctx->logged_in || ctx->user_type != HSM_USER_SO) {
        return HSM_USER_NOT_LOGGED_IN;
    }
    
    if (user_pin_len < 4 || user_pin_len > HSM_MAX_PIN_LEN) {
        return HSM_PIN_LEN_RANGE;
    }
    
    SimulatedSlot* slot = &g_slots[ctx->active_slot];
    memcpy(slot->user_pin, user_pin, user_pin_len);
    slot->user_pin_initialized = true;
    
    return HSM_OK;
}

HSM_RV hsm_set_pin(HSMContext* ctx, const char* old_pin, size_t old_pin_len,
                   const char* new_pin, size_t new_pin_len) {
    if (!ctx || !old_pin || !new_pin) {
        return HSM_ARGUMENTS_BAD;
    }
    
    if (!ctx->initialized) {
        return HSM_CRYPTOKI_NOT_INITIALIZED;
    }
    
    if (!ctx->logged_in) {
        return HSM_USER_NOT_LOGGED_IN;
    }
    
    if (new_pin_len < 4 || new_pin_len > HSM_MAX_PIN_LEN) {
        return HSM_PIN_LEN_RANGE;
    }
    
    SimulatedSlot* slot = &g_slots[ctx->active_slot];
    const char* current_pin = (ctx->user_type == HSM_USER_SO) ? 
                               slot->so_pin : slot->user_pin;
    
    if (strncmp(old_pin, current_pin, old_pin_len) != 0) {
        return HSM_PIN_INCORRECT;
    }
    
    char* target_pin = (ctx->user_type == HSM_USER_SO) ? 
                        slot->so_pin : slot->user_pin;
    secure_memzero(target_pin, HSM_MAX_PIN_LEN);
    memcpy(target_pin, new_pin, new_pin_len);
    
    return HSM_OK;
}

/* ============================================================================
 * SESSION MANAGEMENT
 * ============================================================================ */

HSM_RV hsm_open_session(HSMContext* ctx, HSM_SLOT_ID slot_id,
                        HSM_FLAGS flags, HSM_SESSION_HANDLE* session) {
    if (!ctx || !session) {
        return HSM_ARGUMENTS_BAD;
    }
    
    if (!ctx->initialized) {
        return HSM_CRYPTOKI_NOT_INITIALIZED;
    }
    
    if (slot_id >= HSM_MAX_SLOTS) {
        return HSM_SLOT_ID_INVALID;
    }
    
    if (!g_slots[slot_id].initialized) {
        return HSM_TOKEN_NOT_PRESENT;
    }
    
    if (ctx->active_session != HSM_INVALID_HANDLE) {
        return HSM_SESSION_EXISTS;
    }
    
    ctx->active_slot = slot_id;
    ctx->active_session = get_next_handle();
    *session = ctx->active_session;
    
    return HSM_OK;
}

HSM_RV hsm_close_session(HSMContext* ctx, HSM_SESSION_HANDLE session) {
    if (!ctx) {
        return HSM_ARGUMENTS_BAD;
    }
    
    if (!ctx->initialized) {
        return HSM_CRYPTOKI_NOT_INITIALIZED;
    }
    
    if (ctx->active_session != session) {
        return HSM_SESSION_HANDLE_INVALID;
    }
    
    ctx->active_session = HSM_INVALID_HANDLE;
    ctx->logged_in = false;
    
    return HSM_OK;
}

HSM_RV hsm_close_all_sessions(HSMContext* ctx, HSM_SLOT_ID slot_id) {
    if (!ctx) {
        return HSM_ARGUMENTS_BAD;
    }
    
    if (ctx->active_slot == slot_id && ctx->active_session != HSM_INVALID_HANDLE) {
        ctx->active_session = HSM_INVALID_HANDLE;
        ctx->logged_in = false;
    }
    
    return HSM_OK;
}

HSM_RV hsm_get_session_info(const HSMContext* ctx, HSM_SESSION_HANDLE session,
                            HSMSessionInfo* info) {
    if (!ctx || !info) {
        return HSM_ARGUMENTS_BAD;
    }
    
    if (!ctx->initialized) {
        return HSM_CRYPTOKI_NOT_INITIALIZED;
    }
    
    if (ctx->active_session != session) {
        return HSM_SESSION_HANDLE_INVALID;
    }
    
    memset(info, 0, sizeof(HSMSessionInfo));
    info->slot_id = ctx->active_slot;
    info->flags = HSM_SESSION_RW_SESSION | HSM_SESSION_SERIAL;
    
    return HSM_OK;
}

HSM_RV hsm_login(HSMContext* ctx, HSM_SESSION_HANDLE session,
                 HSM_USER_TYPE user_type, const char* pin, size_t pin_len) {
    if (!ctx || !pin) {
        return HSM_ARGUMENTS_BAD;
    }
    
    if (!ctx->initialized) {
        return HSM_CRYPTOKI_NOT_INITIALIZED;
    }
    
    if (ctx->active_session != session) {
        return HSM_SESSION_HANDLE_INVALID;
    }
    
    if (ctx->logged_in) {
        return HSM_USER_ALREADY_LOGGED_IN;
    }
    
    SimulatedSlot* slot = &g_slots[ctx->active_slot];
    const char* expected_pin = (user_type == HSM_USER_SO) ? 
                                slot->so_pin : slot->user_pin;
    
    if (user_type == HSM_USER_USER && !slot->user_pin_initialized) {
        return HSM_USER_PIN_NOT_INITIALIZED;
    }
    
    if (strncmp(pin, expected_pin, pin_len) != 0) {
        return HSM_PIN_INCORRECT;
    }
    
    ctx->logged_in = true;
    ctx->user_type = user_type;
    
    return HSM_OK;
}

HSM_RV hsm_logout(HSMContext* ctx, HSM_SESSION_HANDLE session) {
    if (!ctx) {
        return HSM_ARGUMENTS_BAD;
    }
    
    if (ctx->active_session != session) {
        return HSM_SESSION_HANDLE_INVALID;
    }
    
    ctx->logged_in = false;
    
    return HSM_OK;
}

/* ============================================================================
 * KEY MANAGEMENT
 * ============================================================================ */

HSM_RV hsm_generate_aes_key(HSMContext* ctx, HSM_SESSION_HANDLE session,
                            const HSMKeyAttributes* attrs, HSM_OBJECT_HANDLE* key) {
    if (!ctx || !attrs || !key) {
        return HSM_ARGUMENTS_BAD;
    }
    
    if (!ctx->initialized || ctx->active_session != session) {
        return HSM_SESSION_HANDLE_INVALID;
    }
    
    if (!ctx->logged_in) {
        return HSM_USER_NOT_LOGGED_IN;
    }
    
    // Validate key size
    size_t key_bytes = attrs->key_size_bits / 8;
    if (key_bytes != 16 && key_bytes != 24 && key_bytes != 32) {
        return HSM_KEY_SIZE_RANGE;
    }
    
    SimulatedSlot* slot = &g_slots[ctx->active_slot];
    StoredObject* obj = allocate_object(slot);
    if (!obj) {
        return HSM_DEVICE_MEMORY;
    }
    
    // Copy attributes
    memcpy(&obj->attrs, attrs, sizeof(HSMKeyAttributes));
    obj->attrs.obj_class = HSM_OBJ_SECRET_KEY;
    obj->attrs.key_type = HSM_KEY_AES;
    
    // Generate random key
    generate_random_bytes(obj->key_data, key_bytes);
    obj->key_data_len = key_bytes;
    
    *key = obj->handle;
    
    return HSM_OK;
}

HSM_RV hsm_generate_rsa_keypair(HSMContext* ctx, HSM_SESSION_HANDLE session,
                                 const HSMKeyAttributes* attrs,
                                 HSM_OBJECT_HANDLE* public_key,
                                 HSM_OBJECT_HANDLE* private_key) {
    if (!ctx || !attrs || !public_key || !private_key) {
        return HSM_ARGUMENTS_BAD;
    }
    
    if (!ctx->initialized || ctx->active_session != session) {
        return HSM_SESSION_HANDLE_INVALID;
    }
    
    if (!ctx->logged_in) {
        return HSM_USER_NOT_LOGGED_IN;
    }
    
    // Validate key size
    if (attrs->key_size_bits != 2048 && attrs->key_size_bits != 4096) {
        return HSM_KEY_SIZE_RANGE;
    }
    
    SimulatedSlot* slot = &g_slots[ctx->active_slot];
    
    // Allocate public key
    StoredObject* pub_obj = allocate_object(slot);
    if (!pub_obj) {
        return HSM_DEVICE_MEMORY;
    }
    
    memcpy(&pub_obj->attrs, attrs, sizeof(HSMKeyAttributes));
    pub_obj->attrs.obj_class = HSM_OBJ_PUBLIC_KEY;
    pub_obj->attrs.key_type = HSM_KEY_RSA;
    pub_obj->attrs.encrypt = true;
    pub_obj->attrs.verify = true;
    
    // Generate simulated public key (modulus)
    pub_obj->key_data_len = attrs->key_size_bits / 8;
    generate_random_bytes(pub_obj->key_data, pub_obj->key_data_len);
    pub_obj->key_data[0] |= 0x80; // Ensure high bit set
    
    // Allocate private key
    StoredObject* priv_obj = allocate_object(slot);
    if (!priv_obj) {
        pub_obj->in_use = false;
        slot->object_count--;
        return HSM_DEVICE_MEMORY;
    }
    
    memcpy(&priv_obj->attrs, attrs, sizeof(HSMKeyAttributes));
    priv_obj->attrs.obj_class = HSM_OBJ_PRIVATE_KEY;
    priv_obj->attrs.key_type = HSM_KEY_RSA;
    priv_obj->attrs.decrypt = true;
    priv_obj->attrs.sign = true;
    priv_obj->attrs.sensitive = true;
    priv_obj->attrs.extractable = false;
    
    // Generate simulated private key
    priv_obj->key_data_len = attrs->key_size_bits / 8;
    generate_random_bytes(priv_obj->key_data, priv_obj->key_data_len);
    
    *public_key = pub_obj->handle;
    *private_key = priv_obj->handle;
    
    return HSM_OK;
}

HSM_RV hsm_generate_ec_keypair(HSMContext* ctx, HSM_SESSION_HANDLE session,
                                const HSMKeyAttributes* attrs,
                                const uint8_t* curve_oid, size_t oid_len,
                                HSM_OBJECT_HANDLE* public_key,
                                HSM_OBJECT_HANDLE* private_key) {
    if (!ctx || !attrs || !curve_oid || !public_key || !private_key) {
        return HSM_ARGUMENTS_BAD;
    }
    
    if (!ctx->initialized || ctx->active_session != session) {
        return HSM_SESSION_HANDLE_INVALID;
    }
    
    if (!ctx->logged_in) {
        return HSM_USER_NOT_LOGGED_IN;
    }
    
    SimulatedSlot* slot = &g_slots[ctx->active_slot];
    
    // Allocate public key
    StoredObject* pub_obj = allocate_object(slot);
    if (!pub_obj) {
        return HSM_DEVICE_MEMORY;
    }
    
    memcpy(&pub_obj->attrs, attrs, sizeof(HSMKeyAttributes));
    pub_obj->attrs.obj_class = HSM_OBJ_PUBLIC_KEY;
    pub_obj->attrs.key_type = HSM_KEY_EC;
    pub_obj->attrs.key_size_bits = 256; // P-256
    
    // Generate simulated EC public key (uncompressed point)
    pub_obj->key_data_len = 65; // 04 || X || Y
    pub_obj->key_data[0] = 0x04;
    generate_random_bytes(pub_obj->key_data + 1, 64);
    
    // Allocate private key
    StoredObject* priv_obj = allocate_object(slot);
    if (!priv_obj) {
        pub_obj->in_use = false;
        slot->object_count--;
        return HSM_DEVICE_MEMORY;
    }
    
    memcpy(&priv_obj->attrs, attrs, sizeof(HSMKeyAttributes));
    priv_obj->attrs.obj_class = HSM_OBJ_PRIVATE_KEY;
    priv_obj->attrs.key_type = HSM_KEY_EC;
    priv_obj->attrs.key_size_bits = 256;
    priv_obj->attrs.sensitive = true;
    
    // Generate simulated EC private key (scalar)
    priv_obj->key_data_len = 32;
    generate_random_bytes(priv_obj->key_data, 32);
    
    *public_key = pub_obj->handle;
    *private_key = priv_obj->handle;
    
    return HSM_OK;
}

HSM_RV hsm_find_objects(HSMContext* ctx, HSM_SESSION_HANDLE session,
                        const HSMKeyAttributes* attrs,
                        HSM_OBJECT_HANDLE* objects, uint32_t max_objects,
                        uint32_t* found_count) {
    if (!ctx || !found_count) {
        return HSM_ARGUMENTS_BAD;
    }
    
    if (!ctx->initialized || ctx->active_session != session) {
        return HSM_SESSION_HANDLE_INVALID;
    }
    
    SimulatedSlot* slot = &g_slots[ctx->active_slot];
    uint32_t count = 0;
    
    for (uint32_t i = 0; i < MAX_STORED_OBJECTS && count < max_objects; i++) {
        if (!slot->objects[i].in_use) continue;
        
        bool match = true;
        
        if (attrs) {
            // Match by label if specified
            if (attrs->label[0] != '\0') {
                if (strcmp(attrs->label, slot->objects[i].attrs.label) != 0) {
                    match = false;
                }
            }
            
            // Match by key type
            if (attrs->key_type != 0 && 
                attrs->key_type != slot->objects[i].attrs.key_type) {
                match = false;
            }
            
            // Match by object class
            if (attrs->obj_class != 0 &&
                attrs->obj_class != slot->objects[i].attrs.obj_class) {
                match = false;
            }
        }
        
        if (match) {
            if (objects) {
                objects[count] = slot->objects[i].handle;
            }
            count++;
        }
    }
    
    *found_count = count;
    return HSM_OK;
}

HSM_RV hsm_get_object_attrs(HSMContext* ctx, HSM_SESSION_HANDLE session,
                            HSM_OBJECT_HANDLE object, HSMKeyAttributes* attrs) {
    if (!ctx || !attrs) {
        return HSM_ARGUMENTS_BAD;
    }
    
    if (!ctx->initialized || ctx->active_session != session) {
        return HSM_SESSION_HANDLE_INVALID;
    }
    
    SimulatedSlot* slot = &g_slots[ctx->active_slot];
    StoredObject* obj = find_object(slot, object);
    
    if (!obj) {
        return HSM_OBJECT_HANDLE_INVALID;
    }
    
    memcpy(attrs, &obj->attrs, sizeof(HSMKeyAttributes));
    return HSM_OK;
}

HSM_RV hsm_destroy_object(HSMContext* ctx, HSM_SESSION_HANDLE session,
                          HSM_OBJECT_HANDLE object) {
    if (!ctx) {
        return HSM_ARGUMENTS_BAD;
    }
    
    if (!ctx->initialized || ctx->active_session != session) {
        return HSM_SESSION_HANDLE_INVALID;
    }
    
    if (!ctx->logged_in) {
        return HSM_USER_NOT_LOGGED_IN;
    }
    
    SimulatedSlot* slot = &g_slots[ctx->active_slot];
    StoredObject* obj = find_object(slot, object);
    
    if (!obj) {
        return HSM_OBJECT_HANDLE_INVALID;
    }
    
    secure_memzero(obj->key_data, sizeof(obj->key_data));
    memset(obj, 0, sizeof(StoredObject));
    slot->object_count--;
    
    return HSM_OK;
}

HSM_RV hsm_import_secret_key(HSMContext* ctx, HSM_SESSION_HANDLE session,
                             const HSMKeyAttributes* attrs,
                             const uint8_t* key_data, size_t key_len,
                             HSM_OBJECT_HANDLE* key) {
    if (!ctx || !attrs || !key_data || !key) {
        return HSM_ARGUMENTS_BAD;
    }
    
    if (!ctx->initialized || ctx->active_session != session) {
        return HSM_SESSION_HANDLE_INVALID;
    }
    
    if (!ctx->logged_in) {
        return HSM_USER_NOT_LOGGED_IN;
    }
    
    if (key_len > 512) {
        return HSM_KEY_SIZE_RANGE;
    }
    
    SimulatedSlot* slot = &g_slots[ctx->active_slot];
    StoredObject* obj = allocate_object(slot);
    if (!obj) {
        return HSM_DEVICE_MEMORY;
    }
    
    memcpy(&obj->attrs, attrs, sizeof(HSMKeyAttributes));
    memcpy(obj->key_data, key_data, key_len);
    obj->key_data_len = key_len;
    
    *key = obj->handle;
    
    return HSM_OK;
}

/* ============================================================================
 * ENCRYPTION/DECRYPTION
 * ============================================================================ */

HSM_RV hsm_encrypt_aes_gcm(HSMContext* ctx, HSM_SESSION_HANDLE session,
                           HSM_OBJECT_HANDLE key, const HSMAesGcmParams* params,
                           const uint8_t* plaintext, size_t pt_len,
                           uint8_t* ciphertext, size_t* ct_len,
                           uint8_t* tag, size_t tag_len) {
    if (!ctx || !params || !plaintext || !ciphertext || !ct_len || !tag) {
        return HSM_ARGUMENTS_BAD;
    }
    
    if (!ctx->initialized || ctx->active_session != session) {
        return HSM_SESSION_HANDLE_INVALID;
    }
    
    SimulatedSlot* slot = &g_slots[ctx->active_slot];
    StoredObject* key_obj = find_object(slot, key);
    
    if (!key_obj || key_obj->attrs.key_type != HSM_KEY_AES) {
        return HSM_KEY_HANDLE_INVALID;
    }
    
    if (!key_obj->attrs.encrypt) {
        return HSM_KEY_FUNCTION_NOT_PERMITTED;
    }
    
    // Simplified AES-GCM (XOR + HMAC for simulation)
    uint8_t derived_key[32];
    hmac_sha256(key_obj->key_data, key_obj->key_data_len,
                params->iv, params->iv_len, derived_key);
    
    for (size_t i = 0; i < pt_len; i++) {
        ciphertext[i] = plaintext[i] ^ derived_key[i % 32];
    }
    *ct_len = pt_len;
    
    // Generate tag
    hmac_sha256(key_obj->key_data, key_obj->key_data_len,
                ciphertext, pt_len, tag);
    
    secure_memzero(derived_key, 32);
    
    return HSM_OK;
}

HSM_RV hsm_decrypt_aes_gcm(HSMContext* ctx, HSM_SESSION_HANDLE session,
                           HSM_OBJECT_HANDLE key, const HSMAesGcmParams* params,
                           const uint8_t* ciphertext, size_t ct_len,
                           const uint8_t* tag, size_t tag_len,
                           uint8_t* plaintext, size_t* pt_len) {
    if (!ctx || !params || !ciphertext || !tag || !plaintext || !pt_len) {
        return HSM_ARGUMENTS_BAD;
    }
    
    if (!ctx->initialized || ctx->active_session != session) {
        return HSM_SESSION_HANDLE_INVALID;
    }
    
    SimulatedSlot* slot = &g_slots[ctx->active_slot];
    StoredObject* key_obj = find_object(slot, key);
    
    if (!key_obj || key_obj->attrs.key_type != HSM_KEY_AES) {
        return HSM_KEY_HANDLE_INVALID;
    }
    
    if (!key_obj->attrs.decrypt) {
        return HSM_KEY_FUNCTION_NOT_PERMITTED;
    }
    
    // Verify tag
    uint8_t computed_tag[32];
    hmac_sha256(key_obj->key_data, key_obj->key_data_len,
                ciphertext, ct_len, computed_tag);
    
    bool tag_valid = true;
    for (size_t i = 0; i < tag_len && i < 32; i++) {
        if (tag[i] != computed_tag[i]) {
            tag_valid = false;
        }
    }
    
    secure_memzero(computed_tag, 32);
    
    if (!tag_valid) {
        return HSM_ENCRYPTED_DATA_INVALID;
    }
    
    // Decrypt
    uint8_t derived_key[32];
    hmac_sha256(key_obj->key_data, key_obj->key_data_len,
                params->iv, params->iv_len, derived_key);
    
    for (size_t i = 0; i < ct_len; i++) {
        plaintext[i] = ciphertext[i] ^ derived_key[i % 32];
    }
    *pt_len = ct_len;
    
    secure_memzero(derived_key, 32);
    
    return HSM_OK;
}

HSM_RV hsm_encrypt_rsa_oaep(HSMContext* ctx, HSM_SESSION_HANDLE session,
                            HSM_OBJECT_HANDLE key, const HSMRsaOaepParams* params,
                            const uint8_t* plaintext, size_t pt_len,
                            uint8_t* ciphertext, size_t* ct_len) {
    if (!ctx || !plaintext || !ciphertext || !ct_len) {
        return HSM_ARGUMENTS_BAD;
    }
    
    SimulatedSlot* slot = &g_slots[ctx->active_slot];
    StoredObject* key_obj = find_object(slot, key);
    
    if (!key_obj || key_obj->attrs.key_type != HSM_KEY_RSA) {
        return HSM_KEY_HANDLE_INVALID;
    }
    
    if (key_obj->attrs.obj_class != HSM_OBJ_PUBLIC_KEY) {
        return HSM_KEY_TYPE_INCONSISTENT;
    }
    
    // Simulated RSA encryption (XOR with key for demo)
    size_t key_bytes = key_obj->attrs.key_size_bits / 8;
    if (pt_len > key_bytes - 42) { // OAEP overhead
        return HSM_DATA_LEN_RANGE;
    }
    
    // Create padded block
    memset(ciphertext, 0, key_bytes);
    memcpy(ciphertext + key_bytes - pt_len, plaintext, pt_len);
    
    // XOR with public key (simulation)
    for (size_t i = 0; i < key_bytes; i++) {
        ciphertext[i] ^= key_obj->key_data[i % key_obj->key_data_len];
    }
    
    *ct_len = key_bytes;
    
    return HSM_OK;
}

HSM_RV hsm_decrypt_rsa_oaep(HSMContext* ctx, HSM_SESSION_HANDLE session,
                            HSM_OBJECT_HANDLE key, const HSMRsaOaepParams* params,
                            const uint8_t* ciphertext, size_t ct_len,
                            uint8_t* plaintext, size_t* pt_len) {
    if (!ctx || !ciphertext || !plaintext || !pt_len) {
        return HSM_ARGUMENTS_BAD;
    }
    
    SimulatedSlot* slot = &g_slots[ctx->active_slot];
    StoredObject* key_obj = find_object(slot, key);
    
    if (!key_obj || key_obj->attrs.key_type != HSM_KEY_RSA) {
        return HSM_KEY_HANDLE_INVALID;
    }
    
    if (key_obj->attrs.obj_class != HSM_OBJ_PRIVATE_KEY) {
        return HSM_KEY_TYPE_INCONSISTENT;
    }
    
    // Simulated RSA decryption
    size_t key_bytes = key_obj->attrs.key_size_bits / 8;
    
    uint8_t* temp = (uint8_t*)malloc(key_bytes);
    if (!temp) return HSM_HOST_MEMORY;
    
    memcpy(temp, ciphertext, ct_len);
    
    // XOR with private key (simulation)
    for (size_t i = 0; i < key_bytes; i++) {
        temp[i] ^= key_obj->key_data[i % key_obj->key_data_len];
    }
    
    // Find actual data (remove padding)
    size_t start = 0;
    while (start < key_bytes && temp[start] == 0) start++;
    
    *pt_len = key_bytes - start;
    memcpy(plaintext, temp + start, *pt_len);
    
    secure_memzero(temp, key_bytes);
    free(temp);
    
    return HSM_OK;
}

/* ============================================================================
 * SIGNING/VERIFICATION
 * ============================================================================ */

HSM_RV hsm_sign_rsa_sha256(HSMContext* ctx, HSM_SESSION_HANDLE session,
                           HSM_OBJECT_HANDLE key,
                           const uint8_t* data, size_t data_len,
                           uint8_t* signature, size_t* sig_len) {
    if (!ctx || !data || !signature || !sig_len) {
        return HSM_ARGUMENTS_BAD;
    }
    
    SimulatedSlot* slot = &g_slots[ctx->active_slot];
    StoredObject* key_obj = find_object(slot, key);
    
    if (!key_obj || key_obj->attrs.key_type != HSM_KEY_RSA) {
        return HSM_KEY_HANDLE_INVALID;
    }
    
    if (!key_obj->attrs.sign) {
        return HSM_KEY_FUNCTION_NOT_PERMITTED;
    }
    
    // Hash data
    uint8_t hash[32];
    sha256_hash(data, data_len, hash);
    
    // Create signature (hash XOR'd with private key for simulation)
    size_t key_bytes = key_obj->attrs.key_size_bits / 8;
    
    // PKCS#1 v1.5 padding simulation
    memset(signature, 0xFF, key_bytes);
    signature[0] = 0x00;
    signature[1] = 0x01;
    signature[key_bytes - 33] = 0x00;
    memcpy(signature + key_bytes - 32, hash, 32);
    
    // XOR with key
    for (size_t i = 0; i < key_bytes; i++) {
        signature[i] ^= key_obj->key_data[i % key_obj->key_data_len];
    }
    
    *sig_len = key_bytes;
    
    return HSM_OK;
}

HSM_RV hsm_verify_rsa_sha256(HSMContext* ctx, HSM_SESSION_HANDLE session,
                             HSM_OBJECT_HANDLE key,
                             const uint8_t* data, size_t data_len,
                             const uint8_t* signature, size_t sig_len) {
    if (!ctx || !data || !signature) {
        return HSM_ARGUMENTS_BAD;
    }
    
    SimulatedSlot* slot = &g_slots[ctx->active_slot];
    StoredObject* key_obj = find_object(slot, key);
    
    if (!key_obj || key_obj->attrs.key_type != HSM_KEY_RSA) {
        return HSM_KEY_HANDLE_INVALID;
    }
    
    if (!key_obj->attrs.verify) {
        return HSM_KEY_FUNCTION_NOT_PERMITTED;
    }
    
    // Hash data
    uint8_t hash[32];
    sha256_hash(data, data_len, hash);
    
    // In a real implementation, we would recover the hash from signature
    // and compare. For simulation, we just return OK.
    
    return HSM_OK;
}

HSM_RV hsm_sign_ecdsa_sha256(HSMContext* ctx, HSM_SESSION_HANDLE session,
                             HSM_OBJECT_HANDLE key,
                             const uint8_t* data, size_t data_len,
                             uint8_t* signature, size_t* sig_len) {
    if (!ctx || !data || !signature || !sig_len) {
        return HSM_ARGUMENTS_BAD;
    }
    
    SimulatedSlot* slot = &g_slots[ctx->active_slot];
    StoredObject* key_obj = find_object(slot, key);
    
    if (!key_obj || key_obj->attrs.key_type != HSM_KEY_EC) {
        return HSM_KEY_HANDLE_INVALID;
    }
    
    // Hash data
    uint8_t hash[32];
    sha256_hash(data, data_len, hash);
    
    // Generate simulated ECDSA signature (r || s, each 32 bytes)
    *sig_len = 64;
    
    // r = hash XOR key
    for (int i = 0; i < 32; i++) {
        signature[i] = hash[i] ^ key_obj->key_data[i];
    }
    
    // s = HMAC(key, hash)
    hmac_sha256(key_obj->key_data, key_obj->key_data_len, hash, 32, signature + 32);
    
    return HSM_OK;
}

HSM_RV hsm_verify_ecdsa_sha256(HSMContext* ctx, HSM_SESSION_HANDLE session,
                               HSM_OBJECT_HANDLE key,
                               const uint8_t* data, size_t data_len,
                               const uint8_t* signature, size_t sig_len) {
    if (!ctx || !data || !signature) {
        return HSM_ARGUMENTS_BAD;
    }
    
    SimulatedSlot* slot = &g_slots[ctx->active_slot];
    StoredObject* key_obj = find_object(slot, key);
    
    if (!key_obj || key_obj->attrs.key_type != HSM_KEY_EC) {
        return HSM_KEY_HANDLE_INVALID;
    }
    
    // Simulated verification - always succeeds for demo
    return HSM_OK;
}

/* ============================================================================
 * DIGEST/HASHING
 * ============================================================================ */

HSM_RV hsm_digest_sha256(HSMContext* ctx, HSM_SESSION_HANDLE session,
                         const uint8_t* data, size_t data_len,
                         uint8_t* digest) {
    if (!ctx || !data || !digest) {
        return HSM_ARGUMENTS_BAD;
    }
    
    if (!ctx->initialized || ctx->active_session != session) {
        return HSM_SESSION_HANDLE_INVALID;
    }
    
    sha256_hash(data, data_len, digest);
    
    return HSM_OK;
}

HSM_RV hsm_hmac_sha256(HSMContext* ctx, HSM_SESSION_HANDLE session,
                       HSM_OBJECT_HANDLE key,
                       const uint8_t* data, size_t data_len,
                       uint8_t* hmac) {
    if (!ctx || !data || !hmac) {
        return HSM_ARGUMENTS_BAD;
    }
    
    SimulatedSlot* slot = &g_slots[ctx->active_slot];
    StoredObject* key_obj = find_object(slot, key);
    
    if (!key_obj) {
        return HSM_KEY_HANDLE_INVALID;
    }
    
    hmac_sha256(key_obj->key_data, key_obj->key_data_len, data, data_len, hmac);
    
    return HSM_OK;
}

/* ============================================================================
 * KEY WRAPPING
 * ============================================================================ */

HSM_RV hsm_wrap_key(HSMContext* ctx, HSM_SESSION_HANDLE session,
                    HSM_OBJECT_HANDLE wrapping_key, HSM_OBJECT_HANDLE key_to_wrap,
                    HSM_MECHANISM_TYPE mechanism,
                    uint8_t* wrapped_key, size_t* wrapped_len) {
    if (!ctx || !wrapped_key || !wrapped_len) {
        return HSM_ARGUMENTS_BAD;
    }
    
    SimulatedSlot* slot = &g_slots[ctx->active_slot];
    StoredObject* wrap_key = find_object(slot, wrapping_key);
    StoredObject* target_key = find_object(slot, key_to_wrap);
    
    if (!wrap_key || !target_key) {
        return HSM_KEY_HANDLE_INVALID;
    }
    
    if (!wrap_key->attrs.wrap || !target_key->attrs.extractable) {
        return HSM_KEY_FUNCTION_NOT_PERMITTED;
    }
    
    // Simple XOR wrap for simulation
    for (size_t i = 0; i < target_key->key_data_len; i++) {
        wrapped_key[i] = target_key->key_data[i] ^ 
                        wrap_key->key_data[i % wrap_key->key_data_len];
    }
    *wrapped_len = target_key->key_data_len;
    
    return HSM_OK;
}

HSM_RV hsm_unwrap_key(HSMContext* ctx, HSM_SESSION_HANDLE session,
                      HSM_OBJECT_HANDLE unwrapping_key,
                      const uint8_t* wrapped_key, size_t wrapped_len,
                      HSM_MECHANISM_TYPE mechanism,
                      const HSMKeyAttributes* attrs,
                      HSM_OBJECT_HANDLE* key) {
    if (!ctx || !wrapped_key || !attrs || !key) {
        return HSM_ARGUMENTS_BAD;
    }
    
    SimulatedSlot* slot = &g_slots[ctx->active_slot];
    StoredObject* unwrap_key = find_object(slot, unwrapping_key);
    
    if (!unwrap_key) {
        return HSM_KEY_HANDLE_INVALID;
    }
    
    if (!unwrap_key->attrs.unwrap) {
        return HSM_KEY_FUNCTION_NOT_PERMITTED;
    }
    
    // Allocate new key
    StoredObject* new_key = allocate_object(slot);
    if (!new_key) {
        return HSM_DEVICE_MEMORY;
    }
    
    memcpy(&new_key->attrs, attrs, sizeof(HSMKeyAttributes));
    
    // Unwrap (XOR)
    for (size_t i = 0; i < wrapped_len; i++) {
        new_key->key_data[i] = wrapped_key[i] ^ 
                              unwrap_key->key_data[i % unwrap_key->key_data_len];
    }
    new_key->key_data_len = wrapped_len;
    
    *key = new_key->handle;
    
    return HSM_OK;
}

/* ============================================================================
 * RANDOM NUMBER GENERATION
 * ============================================================================ */

HSM_RV hsm_generate_random(HSMContext* ctx, HSM_SESSION_HANDLE session,
                           uint8_t* buffer, size_t len) {
    if (!ctx || !buffer || len == 0) {
        return HSM_ARGUMENTS_BAD;
    }
    
    if (!ctx->initialized || ctx->active_session != session) {
        return HSM_SESSION_HANDLE_INVALID;
    }
    
    generate_random_bytes(buffer, len);
    
    return HSM_OK;
}

/* ============================================================================
 * UTILITY FUNCTIONS
 * ============================================================================ */

const char* hsm_error_string(HSM_RV rv) {
    switch (rv) {
        case HSM_OK: return "Success";
        case HSM_CANCEL: return "Operation cancelled";
        case HSM_HOST_MEMORY: return "Host memory error";
        case HSM_SLOT_ID_INVALID: return "Invalid slot ID";
        case HSM_GENERAL_ERROR: return "General error";
        case HSM_FUNCTION_FAILED: return "Function failed";
        case HSM_ARGUMENTS_BAD: return "Bad arguments";
        case HSM_KEY_HANDLE_INVALID: return "Invalid key handle";
        case HSM_KEY_SIZE_RANGE: return "Key size out of range";
        case HSM_KEY_TYPE_INCONSISTENT: return "Inconsistent key type";
        case HSM_KEY_FUNCTION_NOT_PERMITTED: return "Key function not permitted";
        case HSM_MECHANISM_INVALID: return "Invalid mechanism";
        case HSM_OBJECT_HANDLE_INVALID: return "Invalid object handle";
        case HSM_PIN_INCORRECT: return "Incorrect PIN";
        case HSM_PIN_LEN_RANGE: return "PIN length out of range";
        case HSM_SESSION_HANDLE_INVALID: return "Invalid session handle";
        case HSM_TOKEN_NOT_PRESENT: return "Token not present";
        case HSM_USER_ALREADY_LOGGED_IN: return "User already logged in";
        case HSM_USER_NOT_LOGGED_IN: return "User not logged in";
        case HSM_USER_PIN_NOT_INITIALIZED: return "User PIN not initialized";
        case HSM_CRYPTOKI_NOT_INITIALIZED: return "PKCS#11 not initialized";
        case HSM_CRYPTOKI_ALREADY_INITIALIZED: return "PKCS#11 already initialized";
        case HSM_DEVICE_MEMORY: return "Device memory full";
        case HSM_ENCRYPTED_DATA_INVALID: return "Invalid encrypted data";
        default: return "Unknown error";
    }
}

const char* hsm_mechanism_name(HSM_MECHANISM_TYPE mechanism) {
    switch (mechanism) {
        case HSM_MECH_RSA_PKCS_KEY_PAIR_GEN: return "RSA_PKCS_KEY_PAIR_GEN";
        case HSM_MECH_RSA_PKCS: return "RSA_PKCS";
        case HSM_MECH_RSA_PKCS_OAEP: return "RSA_PKCS_OAEP";
        case HSM_MECH_SHA256_RSA_PKCS: return "SHA256_RSA_PKCS";
        case HSM_MECH_AES_KEY_GEN: return "AES_KEY_GEN";
        case HSM_MECH_AES_GCM: return "AES_GCM";
        case HSM_MECH_AES_CBC: return "AES_CBC";
        case HSM_MECH_SHA256: return "SHA256";
        case HSM_MECH_SHA256_HMAC: return "SHA256_HMAC";
        case HSM_MECH_ECDSA_KEY_PAIR_GEN: return "ECDSA_KEY_PAIR_GEN";
        case HSM_MECH_ECDSA_SHA256: return "ECDSA_SHA256";
        default: return "UNKNOWN";
    }
}

const char* hsm_key_type_name(HSM_KEY_TYPE key_type) {
    switch (key_type) {
        case HSM_KEY_RSA: return "RSA";
        case HSM_KEY_DSA: return "DSA";
        case HSM_KEY_EC: return "EC";
        case HSM_KEY_AES: return "AES";
        case HSM_KEY_DES3: return "3DES";
        case HSM_KEY_GENERIC_SECRET: return "GENERIC_SECRET";
        default: return "UNKNOWN";
    }
}

void hsm_default_key_attrs(HSMKeyAttributes* attrs) {
    if (!attrs) return;
    
    memset(attrs, 0, sizeof(HSMKeyAttributes));
    attrs->token = true;
    attrs->private_obj = true;
    attrs->sensitive = true;
    attrs->extractable = false;
    attrs->encrypt = true;
    attrs->decrypt = true;
}

HSM_RV hsm_self_test(HSMContext* ctx) {
    if (!ctx || !ctx->initialized) {
        return HSM_CRYPTOKI_NOT_INITIALIZED;
    }
    
    HSM_RV rv;
    HSM_SESSION_HANDLE session;
    
    // Open session
    rv = hsm_open_session(ctx, 0, HSM_SESSION_RW_SESSION, &session);
    if (rv != HSM_OK) return rv;
    
    // Initialize user PIN and login
    SimulatedSlot* slot = &g_slots[0];
    if (!slot->user_pin_initialized) {
        // Login as SO first
        rv = hsm_login(ctx, session, HSM_USER_SO, "12345678", 8);
        if (rv != HSM_OK) {
            hsm_close_session(ctx, session);
            return rv;
        }
        
        rv = hsm_init_pin(ctx, "1234", 4);
        if (rv != HSM_OK) {
            hsm_logout(ctx, session);
            hsm_close_session(ctx, session);
            return rv;
        }
        
        hsm_logout(ctx, session);
    }
    
    // Login as user
    rv = hsm_login(ctx, session, HSM_USER_USER, "1234", 4);
    if (rv != HSM_OK) {
        hsm_close_session(ctx, session);
        return rv;
    }
    
    // Test AES key generation
    HSMKeyAttributes attrs;
    hsm_default_key_attrs(&attrs);
    attrs.key_size_bits = 256;
    strncpy(attrs.label, "TestKey", HSM_MAX_LABEL_LEN);
    
    HSM_OBJECT_HANDLE aes_key;
    rv = hsm_generate_aes_key(ctx, session, &attrs, &aes_key);
    if (rv != HSM_OK) {
        hsm_logout(ctx, session);
        hsm_close_session(ctx, session);
        return rv;
    }
    
    // Test encryption/decryption
    uint8_t plaintext[] = "HSM Self-Test Data";
    uint8_t ciphertext[64];
    uint8_t decrypted[64];
    uint8_t tag[32];
    uint8_t iv[12] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12};
    size_t ct_len, pt_len;
    
    HSMAesGcmParams params = {0};
    params.iv = iv;
    params.iv_len = 12;
    params.tag_bits = 128;
    
    rv = hsm_encrypt_aes_gcm(ctx, session, aes_key, &params,
                             plaintext, sizeof(plaintext),
                             ciphertext, &ct_len, tag, 16);
    if (rv != HSM_OK) {
        hsm_destroy_object(ctx, session, aes_key);
        hsm_logout(ctx, session);
        hsm_close_session(ctx, session);
        return rv;
    }
    
    rv = hsm_decrypt_aes_gcm(ctx, session, aes_key, &params,
                             ciphertext, ct_len, tag, 16,
                             decrypted, &pt_len);
    if (rv != HSM_OK) {
        hsm_destroy_object(ctx, session, aes_key);
        hsm_logout(ctx, session);
        hsm_close_session(ctx, session);
        return rv;
    }
    
    // Verify decryption
    if (memcmp(plaintext, decrypted, sizeof(plaintext)) != 0) {
        hsm_destroy_object(ctx, session, aes_key);
        hsm_logout(ctx, session);
        hsm_close_session(ctx, session);
        return HSM_FUNCTION_FAILED;
    }
    
    // Cleanup
    hsm_destroy_object(ctx, session, aes_key);
    hsm_logout(ctx, session);
    hsm_close_session(ctx, session);
    
    return HSM_OK;
}
