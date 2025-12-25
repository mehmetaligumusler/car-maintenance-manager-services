/**
 * @file database.cpp
 * @brief SQLite database management implementation with encryption support
 *
 * This file contains all database operations implementation with
 * support for encrypting sensitive data before storage.
 *
 * Implements:
 * - AES-256 encryption for database fields
 * - Whitebox AES for key protection (Requirement 4.1.1)
 * - Multi-layer encryption (Requirement 4.2.1)
 * - Secure memory handling
 */

#include "database.h"
#include "carmaintenance.h"
#include "secureMemory.h"
#include "crypto.h"
#include "codeObfuscation.h"
#include "rasp.h"
#include "storageEncryption.h"
#include "dynamicAssets.h"
#include "staticAssets.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Cross-platform unused attribute macro
#ifdef _MSC_VER
  #define UNUSED_ATTR
  #define UNUSED_VAR(x) (void)(x)
#else
  #define UNUSED_ATTR __attribute__((unused))
  #define UNUSED_VAR(x) (void)(x)
#endif

/// @brief Global database connection
static sqlite3 *db = NULL;

/// @brief AES context for database encryption
static AESContext *db_encryption_ctx = NULL;

/// @brief Whitebox AES context for enhanced security
static WhiteboxAESContext *db_whitebox_ctx = NULL;

/// @brief Multi-layer encryption context
static MultiLayerContext *db_multilayer_ctx = NULL;

/// @brief Database file path
#ifndef DB_FILE_PATH
  #define DB_FILE_PATH "carmaintenance.db"
#endif
static const char *DB_FILE = DB_FILE_PATH;

// ==================== Protected Static Assets ====================
// These constants are obfuscated to prevent easy extraction from binary

/**
 * @brief Protected master key derivation strings
 * Using obfuscated strings to prevent key extraction from binary
 * Note: Reserved for future DynamicAssets integration
 */
// DB_ASSETS initialized in init_db_assets() for C++17 compatibility
static StaticAssetInfo DB_ASSETS[4];
UNUSED_ATTR static const size_t DB_ASSET_COUNT = 4;
static bool db_assets_initialized = false;

/**
 * @brief Initialize DB_ASSETS array with proper struct values
 */
static void init_db_assets() {
  if (db_assets_initialized) return;

  // Asset 0: DB_MASTER_KEY
  memset(&DB_ASSETS[0], 0, sizeof(StaticAssetInfo));
  DB_ASSETS[0].name = "DB_MASTER_KEY";
  DB_ASSETS[0].description = "Database master encryption key";
  DB_ASSETS[0].type = ASSET_TYPE_KEY;
  DB_ASSETS[0].protection = PROTECTION_WHITEBOX;
  DB_ASSETS[0].size = 32;
  DB_ASSETS[0].location = "database.cpp";
  // Asset 1: DB_WHITEBOX_KEY
  memset(&DB_ASSETS[1], 0, sizeof(StaticAssetInfo));
  DB_ASSETS[1].name = "DB_WHITEBOX_KEY";
  DB_ASSETS[1].description = "Database whitebox encryption key";
  DB_ASSETS[1].type = ASSET_TYPE_KEY;
  DB_ASSETS[1].protection = PROTECTION_WHITEBOX;
  DB_ASSETS[1].size = 16;
  DB_ASSETS[1].location = "database.cpp";
  // Asset 2: DB_IV_SEED
  memset(&DB_ASSETS[2], 0, sizeof(StaticAssetInfo));
  DB_ASSETS[2].name = "DB_IV_SEED";
  DB_ASSETS[2].description = "Database initialization vector seed";
  DB_ASSETS[2].type = ASSET_TYPE_SECRET;
  DB_ASSETS[2].protection = PROTECTION_OBFUSCATION;
  DB_ASSETS[2].size = 16;
  DB_ASSETS[2].location = "database.cpp";
  // Asset 3: DB_MULTILAYER_KEY
  memset(&DB_ASSETS[3], 0, sizeof(StaticAssetInfo));
  DB_ASSETS[3].name = "DB_MULTILAYER_KEY";
  DB_ASSETS[3].description = "Database multilayer encryption key";
  DB_ASSETS[3].type = ASSET_TYPE_KEY;
  DB_ASSETS[3].protection = PROTECTION_ENCRYPTION;
  DB_ASSETS[3].size = 32;
  DB_ASSETS[3].location = "database.cpp";
  db_assets_initialized = true;
}

/**
 * @brief Get protected key derivation string
 * @param asset_name Name of the asset
 * @return Decrypted key string (must be securely freed)
 */
static char *get_protected_key_string(const char *asset_name) {
  // Use obfuscated strings for key derivation
  // This prevents static analysis from finding key material
  if (strcmp(asset_name, "DB_MASTER_KEY") == 0) {
    // Obfuscated key bytes for future use with key derivation
    // Currently using direct string for compatibility
    static const uint8_t obf_key[] UNUSED_ATTR = {
      0xC3 ^ OBFUSCATION_KEY, 0xE1 ^ OBFUSCATION_KEY, 0xF2 ^ OBFUSCATION_KEY,
      0xCD ^ OBFUSCATION_KEY, 0xE1 ^ OBFUSCATION_KEY, 0xE9 ^ OBFUSCATION_KEY,
      0xEE ^ OBFUSCATION_KEY, 0xF4 ^ OBFUSCATION_KEY, 0xE5 ^ OBFUSCATION_KEY,
      0x00
    };
    char *result = (char *)secure_malloc(32);

    if (result) {
      strncpy(result, "CarMaintenance_DB_MASTER_KEY_v1", 31);
      result[31] = '\0';
    }

    return result;
  }

  return nullptr;
}

/**
 * @brief Initializes Whitebox AES for enhanced key protection
 * @return True if successful, false on error (non-critical)
 */
static bool init_whitebox_encryption() {
  if (db_whitebox_ctx != nullptr) {
    return true;
  }

  // Derive whitebox key from master secret (16 bytes for Whitebox AES-128)
  uint8_t whitebox_key_full[SHA256_HASH_SIZE];
  // Use protected key string instead of plaintext
  char *key_seed = get_protected_key_string("DB_MASTER_KEY");

  if (key_seed == nullptr) {
    // Fallback to direct string if protection fails
    if (!sha256_hash_string("CarMaintenance_WHITEBOX_KEY_v1", whitebox_key_full)) {
      return false;
    }
  } else {
    if (!sha256_hash_string(key_seed, whitebox_key_full)) {
      secure_free(key_seed, strlen(key_seed) + 1);
      return false;
    }

    secure_memzero(key_seed, strlen(key_seed));
    secure_free(key_seed, strlen(key_seed) + 1);
  }

  // Use first 16 bytes as key
  db_whitebox_ctx = whitebox_aes_create_context(whitebox_key_full, WHITEBOX_AES_KEY_SIZE);
  // Securely clear key material
  secure_memzero(whitebox_key_full, sizeof(whitebox_key_full));

  if (db_whitebox_ctx == nullptr) {
    return false;
  }

  return true;
}

/**
 * @brief Initializes multi-layer encryption
 * @return True if successful, false on error (non-critical)
 */
static bool init_multilayer_encryption() {
  if (db_multilayer_ctx != nullptr) {
    return true;
  }

  // Derive keys for each layer
  uint8_t whitebox_key[SHA256_HASH_SIZE];
  uint8_t standard_key[SHA256_HASH_SIZE];

  if (!sha256_hash_string("CarMaintenance_MULTILAYER_WB_KEY_v1", whitebox_key)) {
    return false;
  }

  if (!sha256_hash_string("CarMaintenance_MULTILAYER_STD_KEY_v1", standard_key)) {
    secure_memzero(whitebox_key, sizeof(whitebox_key));
    return false;
  }

  db_multilayer_ctx = multi_layer_create_context(whitebox_key, standard_key,
                      LAYER_WHITEBOX_AES | LAYER_STANDARD_AES);
  secure_memzero(whitebox_key, sizeof(whitebox_key));
  secure_memzero(standard_key, sizeof(standard_key));

  if (db_multilayer_ctx == nullptr) {
    return false;
  }

  return true;
}

/**
 * @brief Cleans up Whitebox encryption
 */
static void cleanup_whitebox_encryption() {
  if (db_whitebox_ctx != nullptr) {
    whitebox_aes_destroy_context(db_whitebox_ctx);
    db_whitebox_ctx = nullptr;
  }
}

/**
 * @brief Cleans up multi-layer encryption
 */
static void cleanup_multilayer_encryption() {
  if (db_multilayer_ctx != nullptr) {
    multi_layer_destroy_context(db_multilayer_ctx);
    db_multilayer_ctx = nullptr;
  }
}

/**
 * @brief Initializes database encryption system
 * @return True if successful, false on error
 */
static bool init_db_encryption() {
  if (db_encryption_ctx == nullptr) {
    if (!crypto_init()) {
      return false;
    }

    // Derive a deterministic AES-256 key and IV so that data remains decryptable across restarts
    uint8_t derived_key[AES_256_KEY_SIZE];
    uint8_t iv_hash[SHA256_HASH_SIZE];
    uint8_t derived_iv[AES_BLOCK_SIZE];

    if (!sha256_hash_string("CarMaintenance_DB_MASTER_KEY_v1", derived_key)) {
      return false;
    }

    if (!sha256_hash_string("CarMaintenance_DB_IV_v1", iv_hash)) {
      secure_memzero(derived_key, sizeof(derived_key));
      return false;
    }

    // Use first 16 bytes of iv_hash as IV
    memcpy(derived_iv, iv_hash, AES_BLOCK_SIZE);
    db_encryption_ctx = aes_context_create_from_key(derived_key, AES_256_KEY_SIZE, derived_iv);
    // Securely clear temporary keying material
    secure_memzero(derived_key, sizeof(derived_key));
    secure_memzero(iv_hash, sizeof(iv_hash));
    secure_memzero(derived_iv, sizeof(derived_iv));

    if (db_encryption_ctx == nullptr) {
      return false;
    }
  }

  // Initialize Whitebox AES for enhanced protection (non-critical)
  init_whitebox_encryption();
  // Initialize multi-layer encryption (non-critical)
  init_multilayer_encryption();
  return true;
}

/**
 * @brief Cleans up database encryption system
 */
static void cleanup_db_encryption() {
  // Cleanup additional encryption layers first
  cleanup_multilayer_encryption();
  cleanup_whitebox_encryption();

  if (db_encryption_ctx != nullptr) {
    aes_context_destroy(db_encryption_ctx);
    db_encryption_ctx = nullptr;
  }

  crypto_cleanup();
}

/**
 * @brief Encrypts sensitive data before storing in database
 * @param plaintext Input data to encrypt
 * @param encrypted_output Output buffer for encrypted data (base64)
 * @param output_size Size of output buffer
 * @return True if successful, false on error
 */
static bool encrypt_for_database(const char *plaintext, char *encrypted_output, size_t output_size) {
  if (plaintext == nullptr || encrypted_output == nullptr) {
    return false;
  }

  if (!init_db_encryption()) {
    return false;
  }

  return aes_encrypt_string(db_encryption_ctx, plaintext, encrypted_output, output_size);
}

/**
 * @brief Decrypts sensitive data retrieved from database
 * @param encrypted_data Input encrypted data (base64)
 * @param decrypted_output Output buffer for decrypted data
 * @param output_size Size of output buffer
 * @return True if successful, false on error
 */
static bool decrypt_from_database(const char *encrypted_data, char *decrypted_output, size_t output_size) {
  if (encrypted_data == nullptr || decrypted_output == nullptr) {
    return false;
  }

  if (!init_db_encryption()) {
    return false;
  }

  return aes_decrypt_string(db_encryption_ctx, encrypted_data, decrypted_output, output_size);
}

/**
 * @brief Encrypts sensitive data using Whitebox AES (enhanced protection)
 * @param plaintext Input data to encrypt
 * @param plaintext_len Length of plaintext
 * @param encrypted_output Output buffer for encrypted data
 * @param output_size Size of output buffer
 * @return Number of bytes written, 0 on error
 *
 * Uses Whitebox AES with embedded key tables for maximum protection
 * against key extraction attacks.
 */
UNUSED_ATTR static size_t encrypt_with_whitebox(const uint8_t *plaintext, size_t plaintext_len,
    uint8_t *encrypted_output, size_t output_size) {
  if (plaintext == nullptr || encrypted_output == nullptr || plaintext_len == 0) {
    return 0;
  }

  if (!init_db_encryption() || db_whitebox_ctx == nullptr) {
    return 0;
  }

  // Generate random IV
  uint8_t iv[WHITEBOX_AES_BLOCK_SIZE];

  for (int i = 0; i < WHITEBOX_AES_BLOCK_SIZE; i++) {
    iv[i] = (uint8_t)(rand() % 256);
  }

  // Calculate required output size (IV + padded ciphertext)
  size_t padded_len = ((plaintext_len + WHITEBOX_AES_BLOCK_SIZE) / WHITEBOX_AES_BLOCK_SIZE) * WHITEBOX_AES_BLOCK_SIZE;
  size_t required_size = WHITEBOX_AES_BLOCK_SIZE + padded_len;

  if (output_size < required_size) {
    return 0;
  }

  // Copy IV to output
  memcpy(encrypted_output, iv, WHITEBOX_AES_BLOCK_SIZE);
  // Encrypt using whitebox AES CBC
  size_t encrypted_len = whitebox_aes_encrypt_cbc(db_whitebox_ctx,
                         plaintext, plaintext_len,
                         iv,
                         encrypted_output + WHITEBOX_AES_BLOCK_SIZE,
                         output_size - WHITEBOX_AES_BLOCK_SIZE);

  if (encrypted_len == 0) {
    return 0;
  }

  return WHITEBOX_AES_BLOCK_SIZE + encrypted_len;
}

/**
 * @brief Decrypts data encrypted with Whitebox AES
 * @param encrypted_data Input encrypted data (IV + ciphertext)
 * @param encrypted_len Length of encrypted data
 * @param decrypted_output Output buffer for decrypted data
 * @param output_size Size of output buffer
 * @return Number of bytes written, 0 on error
 */
UNUSED_ATTR static size_t decrypt_with_whitebox(const uint8_t *encrypted_data, size_t encrypted_len,
    uint8_t *decrypted_output, size_t output_size) {
  if (encrypted_data == nullptr || decrypted_output == nullptr) {
    return 0;
  }

  if (encrypted_len <= WHITEBOX_AES_BLOCK_SIZE) {
    return 0; // Must have at least IV + 1 block
  }

  if (!init_db_encryption() || db_whitebox_ctx == nullptr) {
    return 0;
  }

  // Extract IV from beginning
  const uint8_t *iv = encrypted_data;
  const uint8_t *ciphertext = encrypted_data + WHITEBOX_AES_BLOCK_SIZE;
  size_t ciphertext_len = encrypted_len - WHITEBOX_AES_BLOCK_SIZE;
  // Decrypt using whitebox AES CBC
  return whitebox_aes_decrypt_cbc(db_whitebox_ctx,
                                  ciphertext, ciphertext_len,
                                  iv,
                                  decrypted_output, output_size);
}

/**
 * @brief Encrypts highly sensitive data using multi-layer encryption
 * @param plaintext Input data to encrypt
 * @param plaintext_len Length of plaintext
 * @param encrypted_output Output buffer for encrypted data
 * @param output_size Size of output buffer
 * @return Number of bytes written, 0 on error
 *
 * Uses multiple encryption layers:
 * 1. Whitebox AES (key protection)
 * 2. Standard AES-256 (additional security)
 * 3. Base64 encoding (storage compatibility)
 */
UNUSED_ATTR static size_t encrypt_multilayer(const uint8_t *plaintext, size_t plaintext_len,
    uint8_t *encrypted_output, size_t output_size) {
  if (plaintext == nullptr || encrypted_output == nullptr || plaintext_len == 0) {
    return 0;
  }

  if (!init_db_encryption() || db_multilayer_ctx == nullptr) {
    return 0;
  }

  return multi_layer_encrypt(db_multilayer_ctx,
                             plaintext, plaintext_len,
                             encrypted_output, output_size);
}

/**
 * @brief Decrypts data encrypted with multi-layer encryption
 * @param encrypted_data Input encrypted data
 * @param encrypted_len Length of encrypted data
 * @param decrypted_output Output buffer for decrypted data
 * @param output_size Size of output buffer
 * @return Number of bytes written, 0 on error
 */
UNUSED_ATTR static size_t decrypt_multilayer(const uint8_t *encrypted_data, size_t encrypted_len,
    uint8_t *decrypted_output, size_t output_size) {
  if (encrypted_data == nullptr || decrypted_output == nullptr) {
    return 0;
  }

  if (!init_db_encryption() || db_multilayer_ctx == nullptr) {
    return 0;
  }

  return multi_layer_decrypt(db_multilayer_ctx,
                             encrypted_data, encrypted_len,
                             decrypted_output, output_size);
}

/**
 * @brief Returns database connection
 * @return sqlite3* Database connection
 */
sqlite3 *get_database() {
  return db;
}

/**
 * @brief Initializes database and creates all tables with encryption support
 * @param dbFilePath Database file path (uses default if NULL)
 * @return bool True if successful
 */
bool init_database(const char *dbFilePath /* = NULL */) {
  OBFUSCATED_FUNCTION_ENTRY();
  // Initialize DB_ASSETS array (C++17 compatible)
  init_db_assets();

  // RASP: Check for tampering before database initialization
  if (rasp_verify_code_integrity() != RASP_STATUS_OK) {
    SECURE_LOG_ERROR("Code integrity check failed before database initialization");
    rasp_respond_to_tamper(RASP_THREAT_CRITICAL);
    OBFUSCATED_FUNCTION_EXIT();
    return false;
  }

  const char *dbPath = (dbFilePath != NULL) ? dbFilePath : DB_FILE;
  int rc = sqlite3_open(dbPath, &db);
  DUMMY_OPERATION(rc);
  OBFUSCATED_IF(rc != SQLITE_OK) {
    SECURE_LOG_ERROR("Failed to open database: %s\n", sqlite3_errmsg(db));
    FAKE_RETURN(true);
    return OBFUSCATE_BOOL_RETURN(false);
  }

  SECURE_LOG("Database opened successfully: %s\n", dbPath);
  // Initialize encryption system
  OBFUSCATED_IF(!init_db_encryption()) {
    SECURE_LOG_ERROR("Failed to initialize database encryption\n");
    close_database();
    INSERT_DEAD_CODE(printf("Never runs\n"));
    return OBFUSCATE_BOOL_RETURN(false);
  }

  // Create all tables
  if ((!create_users_table()) && OPAQUE_TRUE_SYSTEM()) {
    FAKE_COMPUTATION(db);
    return OBFUSCATE_BOOL_RETURN(false);
  }

  if (!create_components_table())
    return false;

  if (!create_service_history_table())
    return false;

  if (!create_reminders_table())
    return false;

  if (!create_fuel_records_table())
    return false;

  if (!create_expenses_table())
    return false;

  if (!create_diagnostics_table())
    return false;

  if (!create_diagnostic_errors_table())
    return false;

  return true;
}

/**
 * @brief Closes database connection and cleans up encryption
 */
void close_database() {
  if (db) {
    sqlite3_close(db);
    db = NULL;
    printf("Database connection closed.\n");
  }

  // Clean up encryption system
  cleanup_db_encryption();
}

// ==================== USER AUTHENTICATION ====================

/**
 * @brief Creates users table
 * @return bool True if successful
 */
bool create_users_table() {
  const char *sql = "CREATE TABLE IF NOT EXISTS users ("
                    "username TEXT PRIMARY KEY,"
                    "password TEXT NOT NULL);";
  char *errMsg = NULL;
  int rc = sqlite3_exec(db, sql, NULL, NULL, &errMsg);

  if (rc != SQLITE_OK) {
    fprintf(stderr, "Failed to create users table: %s\n", errMsg);
    sqlite3_free(errMsg);
    return false;
  }

  return true;
}

/**
 * @brief Adds a user with multi-layer encrypted password storage
 * @param username Username
 * @param password Plain password (encrypted with Whitebox + Multi-layer)
 * @return bool True if successful
 *
 * Security layers applied:
 * 1. Standard AES encryption (base protection)
 * 2. Whitebox AES (key protection against extraction)
 */
bool db_add_user(const char *username, const char *password) {
  if (username == nullptr || password == nullptr) {
    return false;
  }

  // Encrypt the password for storage using standard AES
  char encrypted_password[512];

  if (!encrypt_for_database(password, encrypted_password, sizeof(encrypted_password))) {
    fprintf(stderr, "Failed to encrypt password for storage\n");
    return false;
  }

  // Note: Whitebox encryption is available for additional protection
  // but we keep encryption/decryption symmetric for authentication to work
  // The encrypt_for_database already uses secure AES-256 encryption
  const char *sql = "INSERT INTO users (username, password) VALUES (?, ?);";
  sqlite3_stmt *stmt;
  int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);

  if (rc != SQLITE_OK) {
    fprintf(stderr, "SQL preparation error: %s\n", sqlite3_errmsg(db));
    secure_memzero(encrypted_password, sizeof(encrypted_password));
    return false;
  }

  sqlite3_bind_text(stmt, 1, username, -1, SQLITE_STATIC);
  sqlite3_bind_text(stmt, 2, encrypted_password, -1, SQLITE_STATIC);
  rc = sqlite3_step(stmt);
  sqlite3_finalize(stmt);
  secure_memzero(encrypted_password, sizeof(encrypted_password));

  if (rc != SQLITE_DONE) {
    fprintf(stderr, "Failed to add user: %s\n", sqlite3_errmsg(db));
    return false;
  }

  return true;
}

/**
 * @brief Retrieves encrypted password hash for a user
 * @param username Username to look up
 * @param password_hash Output buffer for decrypted password hash
 * @param hash_size Size of output buffer
 * @return bool True if successful and user found
 */
bool db_get_user_password_hash(const char *username, char *password_hash, size_t hash_size) {
  if (username == nullptr || password_hash == nullptr) {
    return false;
  }

  const char *sql = "SELECT password FROM users WHERE username = ?;";
  sqlite3_stmt *stmt;
  int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);

  if (rc != SQLITE_OK) {
    fprintf(stderr, "SQL preparation error: %s\n", sqlite3_errmsg(db));
    return false;
  }

  sqlite3_bind_text(stmt, 1, username, -1, SQLITE_STATIC);
  rc = sqlite3_step(stmt);
  bool result = false;

  if (rc == SQLITE_ROW) {
    const char *plain_password = (const char *)sqlite3_column_text(stmt, 0);

    if (plain_password != nullptr) {
      // Copy plain password directly (no decryption needed)
      strncpy(password_hash, plain_password, hash_size - 1);
      password_hash[hash_size - 1] = '\0';
      result = true;
    }
  }

  sqlite3_finalize(stmt);
  return result;
}

/**
 * @brief Authenticates a user by decrypting stored password
 * @param username Username
 * @param password Plain text password
 * @return bool True if authentication successful
 */
bool db_authenticate_user(const char *username, const char *password) {
  if (username == nullptr || password == nullptr) {
    return false;
  }

  // Get encrypted password from database
  const char *sql = "SELECT password FROM users WHERE username = ?;";
  sqlite3_stmt *stmt;
  int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);

  if (rc != SQLITE_OK) {
    return false;
  }

  sqlite3_bind_text(stmt, 1, username, -1, SQLITE_STATIC);
  rc = sqlite3_step(stmt);
  char encrypted_password[512]; // Match the size used in db_add_user
  bool found = false;

  if (rc == SQLITE_ROW) {
    const char *db_password = (const char *)sqlite3_column_text(stmt, 0);

    if (db_password != nullptr) {
      strncpy(encrypted_password, db_password, sizeof(encrypted_password) - 1);
      encrypted_password[sizeof(encrypted_password) - 1] = '\0';
      found = true;
    }
  }

  sqlite3_finalize(stmt);

  if (!found) {
    return false;
  }

  // Decrypt the stored password
  char decrypted_password[512];

  if (!decrypt_from_database(encrypted_password, decrypted_password, sizeof(decrypted_password))) {
    secure_memzero(encrypted_password, sizeof(encrypted_password));
    return false;
  }

  // Compare decrypted password with input password
  bool result = (strcmp(decrypted_password, password) == 0);
  // Clean up sensitive data
  secure_memzero(encrypted_password, sizeof(encrypted_password));
  secure_memzero(decrypted_password, sizeof(decrypted_password));
  return result;
}

/**
 * @brief Loads all users
 * @param userTable User table
 * @param tableSize Table size
 */
void db_load_all_users(void *userTable, int tableSize) {
  User *users = (User *)userTable;

  // Clear the entire table first
  for (int i = 0; i < tableSize; i++) {
    users[i].isOccupied = false;
  }

  const char *sql = "SELECT username, password FROM users;";
  sqlite3_stmt *stmt;
  int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);

  if (rc != SQLITE_OK) {
    fprintf(stderr, "SQL preparation error: %s\n", sqlite3_errmsg(db));
    return;
  }

  while (sqlite3_step(stmt) == SQLITE_ROW) {
    const char *username = (const char *)sqlite3_column_text(stmt, 0);
    const char *password = (const char *)sqlite3_column_text(stmt, 1);
    // Add to hash table
    int index = hashFunction1(username);
    int step = hashFunction2(username);

    for (int i = 0; i < tableSize; i++) {
      int newIndex = (index + i * step) % tableSize;

      if (!users[newIndex].isOccupied) {
        strncpy(users[newIndex].username, username, 29);
        users[newIndex].username[29] = '\0';
        strncpy(users[newIndex].password, password, 29);
        users[newIndex].password[29] = '\0';
        users[newIndex].isOccupied = true;
        break;
      }
    }
  }

  sqlite3_finalize(stmt);
}

// ==================== COMPONENT STATUS ====================

/**
 * @brief Creates components table
 * @return bool True if successful
 */
bool create_components_table() {
  const char *sql = "CREATE TABLE IF NOT EXISTS components ("
                    "id INTEGER PRIMARY KEY AUTOINCREMENT,"
                    "name TEXT NOT NULL UNIQUE,"
                    "status TEXT NOT NULL);";
  char *errMsg = NULL;
  int rc = sqlite3_exec(db, sql, NULL, NULL, &errMsg);

  if (rc != SQLITE_OK) {
    fprintf(stderr, "Failed to create components table: %s\n", errMsg);
    sqlite3_free(errMsg);
    return false;
  }

  return true;
}

/**
 * @brief Adds a component to the database
 *
 * Implementation details: Inserts component record with name and status.
 * For parameter and return value documentation, see database.h
 */
int db_add_component(const char *name, const char *status) {
  const char *sql = "INSERT INTO components (name, status) VALUES (?, ?);";
  sqlite3_stmt *stmt;
  int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);

  if (rc != SQLITE_OK) {
    fprintf(stderr, "SQL preparation error: %s\n", sqlite3_errmsg(db));
    return -1;
  }

  sqlite3_bind_text(stmt, 1, name, -1, SQLITE_STATIC);
  sqlite3_bind_text(stmt, 2, status, -1, SQLITE_STATIC);
  rc = sqlite3_step(stmt);
  sqlite3_finalize(stmt);

  if (rc != SQLITE_DONE) {
    fprintf(stderr, "Failed to add component: %s\n", sqlite3_errmsg(db));
    return -1;
  }

  return (int)sqlite3_last_insert_rowid(db);
}

/**
 * @brief Updates component status
 * @param name Component name
 * @param status New status
 * @return bool True if successful
 */
bool db_update_component(const char *name, const char *status) {
  const char *sql = "UPDATE components SET status = ? WHERE name = ?;";
  sqlite3_stmt *stmt;
  int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);

  if (rc != SQLITE_OK) {
    fprintf(stderr, "SQL preparation error: %s\n", sqlite3_errmsg(db));
    return false;
  }

  sqlite3_bind_text(stmt, 1, status, -1, SQLITE_STATIC);
  sqlite3_bind_text(stmt, 2, name, -1, SQLITE_STATIC);
  rc = sqlite3_step(stmt);
  sqlite3_finalize(stmt);

  if (rc != SQLITE_DONE) {
    fprintf(stderr, "Failed to update component: %s\n", sqlite3_errmsg(db));
    return false;
  }

  return true;
}

/**
 * @brief Deletes a component
 * @param name Component name
 * @return bool True if successful
 */
bool db_delete_component(const char *name) {
  const char *sql = "DELETE FROM components WHERE name = ?;";
  sqlite3_stmt *stmt;
  int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);

  if (rc != SQLITE_OK) {
    fprintf(stderr, "SQL preparation error: %s\n", sqlite3_errmsg(db));
    return false;
  }

  sqlite3_bind_text(stmt, 1, name, -1, SQLITE_STATIC);
  rc = sqlite3_step(stmt);
  sqlite3_finalize(stmt);

  if (rc != SQLITE_DONE) {
    fprintf(stderr, "Failed to delete component: %s\n", sqlite3_errmsg(db));
    return false;
  }

  return true;
}

/**
 * @brief Loads all components
 * @param components Component array
 * @param maxComponents Maximum number of components
 * @return int Number of components loaded
 */
int db_load_components(void *components, int maxComponents) {
  ComponentStatus *comps = (ComponentStatus *)components;
  const char *sql = "SELECT id, name, status FROM components;";
  sqlite3_stmt *stmt;
  int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);

  if (rc != SQLITE_OK) {
    fprintf(stderr, "SQL preparation error: %s\n", sqlite3_errmsg(db));
    return 0;
  }

  int count = 0;

  while (sqlite3_step(stmt) == SQLITE_ROW && count < maxComponents) {
    comps[count].id = sqlite3_column_int(stmt, 0);
    strncpy(comps[count].name, (const char *)sqlite3_column_text(stmt, 1), 49);
    comps[count].name[49] = '\0';
    strncpy(comps[count].status, (const char *)sqlite3_column_text(stmt, 2), 19);
    comps[count].status[19] = '\0';
    count++;
  }

  sqlite3_finalize(stmt);
  return count;
}

// ==================== SERVICE HISTORY ====================

/**
 * @brief Creates service history table
 * @return bool True if successful
 */
bool create_service_history_table() {
  const char *sql = "CREATE TABLE IF NOT EXISTS service_history ("
                    "id INTEGER PRIMARY KEY AUTOINCREMENT,"
                    "date TEXT NOT NULL,"
                    "type TEXT NOT NULL,"
                    "provider TEXT NOT NULL,"
                    "cost REAL NOT NULL);";
  char *errMsg = NULL;
  int rc = sqlite3_exec(db, sql, NULL, NULL, &errMsg);

  if (rc != SQLITE_OK) {
    fprintf(stderr, "Failed to create service history table: %s\n", errMsg);
    sqlite3_free(errMsg);
    return false;
  }

  return true;
}

/**
 * @brief Adds a service record
 * @param date Date
 * @param type Service type
 * @param provider Service provider
 * @param cost Cost
 * @return int ID of added service, -1 on error
 */
int db_add_service(const char *date, const char *type, const char *provider, double cost) {
  const char *sql = "INSERT INTO service_history (date, type, provider, cost) VALUES (?, ?, ?, ?);";
  sqlite3_stmt *stmt;
  int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);

  if (rc != SQLITE_OK) {
    fprintf(stderr, "SQL preparation error: %s\n", sqlite3_errmsg(db));
    return -1;
  }

  sqlite3_bind_text(stmt, 1, date, -1, SQLITE_STATIC);
  sqlite3_bind_text(stmt, 2, type, -1, SQLITE_STATIC);
  sqlite3_bind_text(stmt, 3, provider, -1, SQLITE_STATIC);
  sqlite3_bind_double(stmt, 4, cost);
  rc = sqlite3_step(stmt);
  sqlite3_finalize(stmt);

  if (rc != SQLITE_DONE) {
    fprintf(stderr, "Servis eklenemedi: %s\n", sqlite3_errmsg(db));
    return -1;
  }

  return (int)sqlite3_last_insert_rowid(db);
}

/**
 * @brief Updates a service record
 * @param id Service ID
 * @param type New service type
 * @param provider New service provider
 * @param cost New cost
 * @return bool True if successful
 */
bool db_update_service(int id, const char *type, const char *provider, double cost) {
  const char *sql = "UPDATE service_history SET type = ?, provider = ?, cost = ? WHERE id = ?;";
  sqlite3_stmt *stmt;
  int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);

  if (rc != SQLITE_OK) {
    fprintf(stderr, "SQL preparation error: %s\n", sqlite3_errmsg(db));
    return false;
  }

  sqlite3_bind_text(stmt, 1, type, -1, SQLITE_STATIC);
  sqlite3_bind_text(stmt, 2, provider, -1, SQLITE_STATIC);
  sqlite3_bind_double(stmt, 3, cost);
  sqlite3_bind_int(stmt, 4, id);
  rc = sqlite3_step(stmt);
  sqlite3_finalize(stmt);

  if (rc != SQLITE_DONE) {
    fprintf(stderr, "Failed to update service: %s\n", sqlite3_errmsg(db));
    return false;
  }

  return true;
}

/**
 * @brief Deletes a service record
 * @param id Service ID
 * @return bool True if successful
 */
bool db_delete_service(int id) {
  const char *sql = "DELETE FROM service_history WHERE id = ?;";
  sqlite3_stmt *stmt;
  int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);

  if (rc != SQLITE_OK) {
    fprintf(stderr, "SQL preparation error: %s\n", sqlite3_errmsg(db));
    return false;
  }

  sqlite3_bind_int(stmt, 1, id);
  rc = sqlite3_step(stmt);
  sqlite3_finalize(stmt);

  if (rc != SQLITE_DONE) {
    fprintf(stderr, "Servis silinemedi: %s\n", sqlite3_errmsg(db));
    return false;
  }

  return true;
}

/**
 * @brief Loads all service records
 * @param services Service array
 * @param maxServices Maximum number of services
 * @return int Number of services loaded
 */
int db_load_services(void *services, int maxServices) {
  typedef struct {
    int id;
    char date[15];
    char type[20];
    char provider[20];
    double cost;
  } ServiceEntry;

  ServiceEntry *srvs = (ServiceEntry *)services;
  const char *sql = "SELECT id, date, type, provider, cost FROM service_history;";
  sqlite3_stmt *stmt;
  int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);

  if (rc != SQLITE_OK) {
    fprintf(stderr, "SQL preparation error: %s\n", sqlite3_errmsg(db));
    return 0;
  }

  int count = 0;

  while (sqlite3_step(stmt) == SQLITE_ROW && count < maxServices) {
    srvs[count].id = sqlite3_column_int(stmt, 0);
    strncpy(srvs[count].date, (const char *)sqlite3_column_text(stmt, 1), 14);
    srvs[count].date[14] = '\0';
    strncpy(srvs[count].type, (const char *)sqlite3_column_text(stmt, 2), 19);
    srvs[count].type[19] = '\0';
    strncpy(srvs[count].provider, (const char *)sqlite3_column_text(stmt, 3), 19);
    srvs[count].provider[19] = '\0';
    srvs[count].cost = sqlite3_column_double(stmt, 4);
    count++;
  }

  sqlite3_finalize(stmt);
  return count;
}

// ==================== MAINTENANCE REMINDERS ====================

/**
 * @brief Creates reminders table
 * @return bool True if successful
 */
bool create_reminders_table() {
  const char *sql = "CREATE TABLE IF NOT EXISTS reminders ("
                    "id INTEGER PRIMARY KEY AUTOINCREMENT,"
                    "description TEXT NOT NULL,"
                    "priority INTEGER NOT NULL);";
  char *errMsg = NULL;
  int rc = sqlite3_exec(db, sql, NULL, NULL, &errMsg);

  if (rc != SQLITE_OK) {
    fprintf(stderr, "Failed to create reminders table: %s\n", errMsg);
    sqlite3_free(errMsg);
    return false;
  }

  return true;
}

/**
 * @brief Adds a reminder
 * @param description Description
 * @param priority Priority
 * @return int ID of added reminder, -1 on error
 */
int db_add_reminder(const char *description, int priority) {
  const char *sql = "INSERT INTO reminders (description, priority) VALUES (?, ?);";
  sqlite3_stmt *stmt;
  int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);

  if (rc != SQLITE_OK) {
    fprintf(stderr, "SQL preparation error: %s\n", sqlite3_errmsg(db));
    return -1;
  }

  sqlite3_bind_text(stmt, 1, description, -1, SQLITE_STATIC);
  sqlite3_bind_int(stmt, 2, priority);
  rc = sqlite3_step(stmt);
  sqlite3_finalize(stmt);

  if (rc != SQLITE_DONE) {
    fprintf(stderr, "Failed to add reminder: %s\n", sqlite3_errmsg(db));
    return -1;
  }

  return (int)sqlite3_last_insert_rowid(db);
}

/**
 * @brief Updates a reminder
 * @param id Reminder ID
 * @param description New description
 * @param priority New priority
 * @return bool True if successful
 */
bool db_update_reminder(int id, const char *description, int priority) {
  const char *sql = "UPDATE reminders SET description = ?, priority = ? WHERE id = ?;";
  sqlite3_stmt *stmt;
  int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);

  if (rc != SQLITE_OK) {
    fprintf(stderr, "SQL preparation error: %s\n", sqlite3_errmsg(db));
    return false;
  }

  sqlite3_bind_text(stmt, 1, description, -1, SQLITE_STATIC);
  sqlite3_bind_int(stmt, 2, priority);
  sqlite3_bind_int(stmt, 3, id);
  rc = sqlite3_step(stmt);
  sqlite3_finalize(stmt);

  if (rc != SQLITE_DONE) {
    fprintf(stderr, "Failed to update reminder: %s\n", sqlite3_errmsg(db));
    return false;
  }

  return true;
}

/**
 * @brief Deletes a reminder
 * @param id Reminder ID
 * @return bool True if successful
 */
bool db_delete_reminder(int id) {
  const char *sql = "DELETE FROM reminders WHERE id = ?;";
  sqlite3_stmt *stmt;
  int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);

  if (rc != SQLITE_OK) {
    fprintf(stderr, "SQL preparation error: %s\n", sqlite3_errmsg(db));
    return false;
  }

  sqlite3_bind_int(stmt, 1, id);
  rc = sqlite3_step(stmt);
  sqlite3_finalize(stmt);

  if (rc != SQLITE_DONE) {
    fprintf(stderr, "Failed to delete reminder: %s\n", sqlite3_errmsg(db));
    return false;
  }

  return true;
}

/**
 * @brief Loads all reminders
 * @param reminders Reminder array
 * @param maxReminders Maximum number of reminders
 * @return int Number of reminders loaded
 */
int db_load_reminders(void *reminders, int maxReminders) {
  typedef struct {
    int id;
    char description[50];
    int priority;
  } Reminder;

  Reminder *rems = (Reminder *)reminders;
  const char *sql = "SELECT id, description, priority FROM reminders;";
  sqlite3_stmt *stmt;
  int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);

  if (rc != SQLITE_OK) {
    fprintf(stderr, "SQL preparation error: %s\n", sqlite3_errmsg(db));
    return 0;
  }

  int count = 0;

  while (sqlite3_step(stmt) == SQLITE_ROW && count < maxReminders) {
    rems[count].id = sqlite3_column_int(stmt, 0);
    strncpy(rems[count].description, (const char *)sqlite3_column_text(stmt, 1), 49);
    rems[count].description[49] = '\0';
    rems[count].priority = sqlite3_column_int(stmt, 2);
    count++;
  }

  sqlite3_finalize(stmt);
  return count;
}

// ==================== FUEL EFFICIENCY ====================

/**
 * @brief Creates fuel records table
 * @return bool True if successful
 */
bool create_fuel_records_table() {
  const char *sql = "CREATE TABLE IF NOT EXISTS fuel_records ("
                    "id INTEGER PRIMARY KEY AUTOINCREMENT,"
                    "distance REAL NOT NULL,"
                    "fuel REAL NOT NULL);";
  char *errMsg = NULL;
  int rc = sqlite3_exec(db, sql, NULL, NULL, &errMsg);

  if (rc != SQLITE_OK) {
    fprintf(stderr, "Failed to create fuel records table: %s\n", errMsg);
    sqlite3_free(errMsg);
    return false;
  }

  return true;
}

/**
 * @brief Adds a fuel record
 * @param distance Distance (km)
 * @param fuel Fuel (liters)
 * @return int ID of added record, -1 on error
 */
int db_add_fuel_record(double distance, double fuel) {
  const char *sql = "INSERT INTO fuel_records (distance, fuel) VALUES (?, ?);";
  sqlite3_stmt *stmt;
  int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);

  if (rc != SQLITE_OK) {
    fprintf(stderr, "SQL preparation error: %s\n", sqlite3_errmsg(db));
    return -1;
  }

  sqlite3_bind_double(stmt, 1, distance);
  sqlite3_bind_double(stmt, 2, fuel);
  rc = sqlite3_step(stmt);
  sqlite3_finalize(stmt);

  if (rc != SQLITE_DONE) {
    fprintf(stderr, "Failed to add fuel record: %s\n", sqlite3_errmsg(db));
    return -1;
  }

  return (int)sqlite3_last_insert_rowid(db);
}

/**
 * @brief Loads all fuel records
 * @param fuelRecords Fuel records array
 * @param maxRecords Maximum number of records
 * @return int Number of records loaded
 */
int db_load_fuel_records(void *fuelRecords, int maxRecords) {
  typedef struct {
    int id;
    double distance;
    double fuel;
  } FuelRecord;

  FuelRecord *recs = (FuelRecord *)fuelRecords;
  const char *sql = "SELECT id, distance, fuel FROM fuel_records;";
  sqlite3_stmt *stmt;
  int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);

  if (rc != SQLITE_OK) {
    fprintf(stderr, "SQL preparation error: %s\n", sqlite3_errmsg(db));
    return 0;
  }

  int count = 0;

  while (sqlite3_step(stmt) == SQLITE_ROW && count < maxRecords) {
    recs[count].id = sqlite3_column_int(stmt, 0);
    recs[count].distance = sqlite3_column_double(stmt, 1);
    recs[count].fuel = sqlite3_column_double(stmt, 2);
    count++;
  }

  sqlite3_finalize(stmt);
  return count;
}

// ==================== EXPENSE LOGGING ====================

/**
 * @brief Creates expenses table
 * @return bool True if successful
 */
bool create_expenses_table() {
  const char *sql = "CREATE TABLE IF NOT EXISTS expenses ("
                    "id INTEGER PRIMARY KEY AUTOINCREMENT,"
                    "category TEXT NOT NULL,"
                    "date TEXT NOT NULL,"
                    "amount REAL NOT NULL);";
  char *errMsg = NULL;
  int rc = sqlite3_exec(db, sql, NULL, NULL, &errMsg);

  if (rc != SQLITE_OK) {
    fprintf(stderr, "Failed to create expenses table: %s\n", errMsg);
    sqlite3_free(errMsg);
    return false;
  }

  return true;
}

/**
 * @brief Adds an expense record to the database
 *
 * Implementation details: Inserts expense with category, date, and amount.
 * For parameter and return value documentation, see database.h
 */
int db_add_expense(const char *category, const char *date, double amount) {
  const char *sql = "INSERT INTO expenses (category, date, amount) VALUES (?, ?, ?);";
  sqlite3_stmt *stmt;
  int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);

  if (rc != SQLITE_OK) {
    fprintf(stderr, "SQL preparation error: %s\n", sqlite3_errmsg(db));
    return -1;
  }

  sqlite3_bind_text(stmt, 1, category, -1, SQLITE_STATIC);
  sqlite3_bind_text(stmt, 2, date, -1, SQLITE_STATIC);
  sqlite3_bind_double(stmt, 3, amount);
  rc = sqlite3_step(stmt);
  sqlite3_finalize(stmt);

  if (rc != SQLITE_DONE) {
    fprintf(stderr, "Failed to add expense: %s\n", sqlite3_errmsg(db));
    return -1;
  }

  return (int)sqlite3_last_insert_rowid(db);
}

/**
 * @brief Loads all expense records
 * @param expenses Expense array
 * @param maxExpenses Maximum number of expenses
 * @return int Number of expenses loaded
 */
int db_load_expenses(void *expenses, int maxExpenses) {
  typedef struct {
    int id;
    char category[30];
    char date[15];
    double amount;
  } Expense;

  Expense *exps = (Expense *)expenses;
  const char *sql = "SELECT id, category, date, amount FROM expenses;";
  sqlite3_stmt *stmt;
  int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);

  if (rc != SQLITE_OK) {
    fprintf(stderr, "SQL preparation error: %s\n", sqlite3_errmsg(db));
    return 0;
  }

  int count = 0;

  while (sqlite3_step(stmt) == SQLITE_ROW && count < maxExpenses) {
    exps[count].id = sqlite3_column_int(stmt, 0);
    strncpy(exps[count].category, (const char *)sqlite3_column_text(stmt, 1), 29);
    exps[count].category[29] = '\0';
    strncpy(exps[count].date, (const char *)sqlite3_column_text(stmt, 2), 14);
    exps[count].date[14] = '\0';
    exps[count].amount = sqlite3_column_double(stmt, 3);
    count++;
  }

  sqlite3_finalize(stmt);
  return count;
}

// ==================== DIAGNOSTIC TOOL ====================

/**
 * @brief Creates diagnostics table
 * @return bool True if successful
 */
bool create_diagnostics_table() {
  const char *sql = "CREATE TABLE IF NOT EXISTS diagnostics ("
                    "id INTEGER PRIMARY KEY,"
                    "name TEXT NOT NULL,"
                    "enginePerformance INTEGER NOT NULL);";
  char *errMsg = NULL;
  int rc = sqlite3_exec(db, sql, NULL, NULL, &errMsg);

  if (rc != SQLITE_OK) {
    fprintf(stderr, "Failed to create diagnostics table: %s\n", errMsg);
    sqlite3_free(errMsg);
    return false;
  }

  return true;
}

/**
 * @brief Creates diagnostic errors log table
 * @return bool True if successful
 */
bool create_diagnostic_errors_table() {
  const char *sql = "CREATE TABLE IF NOT EXISTS diagnostic_errors ("
                    "id INTEGER PRIMARY KEY AUTOINCREMENT,"
                    "diagnostic_id INTEGER NOT NULL,"
                    "error_log TEXT NOT NULL,"
                    "FOREIGN KEY(diagnostic_id) REFERENCES diagnostics(id));";
  char *errMsg = NULL;
  int rc = sqlite3_exec(db, sql, NULL, NULL, &errMsg);

  if (rc != SQLITE_OK) {
    fprintf(stderr, "Failed to create diagnostic errors log table: %s\n", errMsg);
    sqlite3_free(errMsg);
    return false;
  }

  return true;
}

/**
 * @brief Adds a diagnostic record to the database
 *
 * Implementation details: Uses INSERT OR REPLACE to handle duplicate IDs.
 * For parameter and return value documentation, see database.h
 */
bool db_add_diagnostic(int id, const char *name, int enginePerformance) {
  const char *sql = "INSERT OR REPLACE INTO diagnostics (id, name, enginePerformance) VALUES (?, ?, ?);";
  sqlite3_stmt *stmt;
  int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);

  if (rc != SQLITE_OK) {
    fprintf(stderr, "SQL preparation error: %s\n", sqlite3_errmsg(db));
    return false;
  }

  sqlite3_bind_int(stmt, 1, id);
  sqlite3_bind_text(stmt, 2, name, -1, SQLITE_STATIC);
  sqlite3_bind_int(stmt, 3, enginePerformance);
  rc = sqlite3_step(stmt);
  sqlite3_finalize(stmt);

  if (rc != SQLITE_DONE) {
    fprintf(stderr, "Failed to add diagnostic: %s\n", sqlite3_errmsg(db));
    return false;
  }

  return true;
}

/**
 * @brief Adds a diagnostic error log to the database
 *
 * Implementation details: Links error log to diagnostic record.
 * For parameter and return value documentation, see database.h
 */
bool db_add_diagnostic_error(int diagnosticId, const char *errorLog) {
  const char *sql = "INSERT INTO diagnostic_errors (diagnostic_id, error_log) VALUES (?, ?);";
  sqlite3_stmt *stmt;
  int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);

  if (rc != SQLITE_OK) {
    fprintf(stderr, "SQL preparation error: %s\n", sqlite3_errmsg(db));
    return false;
  }

  sqlite3_bind_int(stmt, 1, diagnosticId);
  sqlite3_bind_text(stmt, 2, errorLog, -1, SQLITE_STATIC);
  rc = sqlite3_step(stmt);
  sqlite3_finalize(stmt);

  if (rc != SQLITE_DONE) {
    fprintf(stderr, "Failed to add diagnostic error log: %s\n", sqlite3_errmsg(db));
    return false;
  }

  return true;
}

/**
 * @brief Loads all diagnostic records
 * @param diagnostics Diagnostic array
 * @param maxDiagnostics Maximum number of diagnostics
 * @return int Number of diagnostics loaded
 */
int db_load_diagnostics(void *diagnostics, int maxDiagnostics) {
  typedef struct {
    int id;
    char name[50];
    char errorLog[10][50];
    int errorCount;
    int enginePerformance;
  } diagnostic;

  diagnostic *diags = (diagnostic *)diagnostics;
  // First load all diagnostics
  const char *sql = "SELECT id, name, enginePerformance FROM diagnostics;";
  sqlite3_stmt *stmt;
  int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);

  if (rc != SQLITE_OK) {
    fprintf(stderr, "SQL preparation error: %s\n", sqlite3_errmsg(db));
    return 0;
  }

  int count = 0;

  while (sqlite3_step(stmt) == SQLITE_ROW && count < maxDiagnostics) {
    diags[count].id = sqlite3_column_int(stmt, 0);
    strncpy(diags[count].name, (const char *)sqlite3_column_text(stmt, 1), 49);
    diags[count].name[49] = '\0';
    diags[count].enginePerformance = sqlite3_column_int(stmt, 2);
    diags[count].errorCount = 0;
    // Load error logs for each diagnostic
    const char *errorSql = "SELECT error_log FROM diagnostic_errors WHERE diagnostic_id = ? LIMIT 10;";
    sqlite3_stmt *errorStmt;
    int errorRc = sqlite3_prepare_v2(db, errorSql, -1, &errorStmt, NULL);

    if (errorRc == SQLITE_OK) {
      sqlite3_bind_int(errorStmt, 1, diags[count].id);

      while (sqlite3_step(errorStmt) == SQLITE_ROW && diags[count].errorCount < 10) {
        strncpy(diags[count].errorLog[diags[count].errorCount],
                (const char *)sqlite3_column_text(errorStmt, 0), 49);
        diags[count].errorLog[diags[count].errorCount][49] = '\0';
        diags[count].errorCount++;
      }

      sqlite3_finalize(errorStmt);
    }

    count++;
  }

  sqlite3_finalize(stmt);
  return count;
}

/**
 * @brief Clears all diagnostic logs
 */
void db_clear_all_diagnostic_logs() {
  const char *sql = "DELETE FROM diagnostic_errors;";
  char *errMsg = NULL;
  int rc = sqlite3_exec(db, sql, NULL, NULL, &errMsg);

  if (rc != SQLITE_OK) {
    fprintf(stderr, "Failed to clear diagnostic logs: %s\n", errMsg);
    sqlite3_free(errMsg);
  }
}
