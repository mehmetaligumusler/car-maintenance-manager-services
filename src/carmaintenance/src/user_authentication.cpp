/**
 * @file user_authentication.cpp
 * @brief Secure user authentication functionality for the Car Maintenance Application
 *
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "carmaintenance.h"
#include "database.h"
#include "secureMemory.h"
#include "crypto.h"

// Global user table
User userTable[TABLE_SIZE];

// Global AES context for password encryption
static AESContext* password_encryption_ctx = nullptr;

/// @brief Salt for password hashing
static uint8_t password_salt[MAX_SALT_SIZE];
static bool salt_initialized = false;

/**
 * @brief Initializes secure password system
 * @return True if successful, false on error
 */
static bool init_password_security() {
    if (!crypto_init()) {
        return false;
    }
    
    if (!salt_initialized) {
        // Use a fixed salt for testing - in production, this should be per-user or random but stored
        const uint8_t fixed_salt[] = {0x12, 0x34, 0x56, 0x78, 0x9A, 0xBC, 0xDE, 0xF0,
                                    0x12, 0x34, 0x56, 0x78, 0x9A, 0xBC, 0xDE, 0xF0};
        memcpy(password_salt, fixed_salt, sizeof(password_salt));
        salt_initialized = true;
    }
    
    if (password_encryption_ctx == nullptr) {
        password_encryption_ctx = aes_context_create(AES_256_KEY_SIZE);
        if (password_encryption_ctx == nullptr) {
            return false;
        }
    }
    
    return true;
}

/**
 * @brief Cleans up secure password system
 */
static void cleanup_password_security() {
    if (password_encryption_ctx != nullptr) {
        aes_context_destroy(password_encryption_ctx);
        password_encryption_ctx = nullptr;
    }
    
    if (salt_initialized) {
        secure_memzero(password_salt, sizeof(password_salt));
        salt_initialized = false;
    }
    
    crypto_cleanup();
}

/**
 * @brief Securely hashes a password with salt
 * @param password Input password
 * @param hashed_password Output buffer for hashed password (must be at least 65 bytes for hex + null)
 * @return True if successful, false on error
 */
static bool hash_password_secure(const char* password, char* hashed_password) {
    if (password == nullptr || hashed_password == nullptr) {
        return false;
    }
    
    if (!init_password_security()) {
        return false;
    }
    
    // Derive key from password using PBKDF2
    uint8_t derived_key[SHA256_HASH_SIZE];
    if (!pbkdf2_derive_key(password, strlen(password), 
                          password_salt, sizeof(password_salt),
                          DEFAULT_PBKDF2_ITERATIONS, 
                          sizeof(derived_key), derived_key)) {
        return false;
    }
    
    // Convert to hex string
    bool result = binary_to_hex(derived_key, sizeof(derived_key), hashed_password, 65);
    
    // Securely clear derived key
    secure_memzero(derived_key, sizeof(derived_key));
    
    return result;
}

/**
 * @brief Securely verifies a password against stored hash
 * @param password Input password to verify
 * @param stored_hash Stored password hash
 * @return True if password matches, false otherwise
 */
static bool verify_password_secure(const char* password, const char* stored_hash) {
    if (password == nullptr || stored_hash == nullptr) {
        return false;
    }
    
    // Hash the input password
    char computed_hash[65];
    if (!hash_password_secure(password, computed_hash)) {
        return false;
    }
    
    // Compare hashes in constant time
    size_t hash_len = strlen(stored_hash);
    if (hash_len != strlen(computed_hash)) {
        secure_memzero(computed_hash, sizeof(computed_hash));
        return false;
    }
    
    int result = secure_memcmp(computed_hash, stored_hash, hash_len);
    
    // Securely clear computed hash
    secure_memzero(computed_hash, sizeof(computed_hash));
    
    return result == 0;
}

/**
 * @brief First hash function for generating index in the hash table.
 * @param key The key (username) to hash.
 * @return Hash index.
 */
int hashFunction1(const char *key) {
  int hash = 0;

  for (int i = 0; key[i] != '\0'; i++) {
    hash = (hash * 31 + key[i]) % TABLE_SIZE;
  }

  return hash;
}

/**
 * @brief Second hash function for resolving collisions.
 * @param key The key (username) to hash.
 * @return Secondary hash index.
 */
int hashFunction2(const char *key) {
  int hash = 0;

  for (int i = 0; key[i] != '\0'; i++) {
    hash = (hash * 17 + key[i]) % (TABLE_SIZE - 1) + 1;
  }

  return hash;
}

/**
 * @brief Generates a unique user ID based on the username.
 * @param username The username to generate ID for.
 * @return Generated user ID.
 */
int generateUserID(const char *username) {
  int id = 0;

  for (int i = 0; username[i] != '\0'; i++) {
    id = (id * 31 + username[i]) % 100000;  // Keep ID within 0-99999
  }

  return id;
}

/**
 * @brief Adds a new user to the hash table with secure password handling.
 * @param username The username of the new user.
 * @param password The password of the new user.
 * @return True if the user was added successfully, false if the username already exists.
 */
bool addUser(const char *username, const char *password) {
  if (username == nullptr || password == nullptr) {
    return false;
  }
  
  // Initialize security system
  if (!init_password_security()) {
    return false;
  }
  
  // Create secure password hash
  char hashed_password[65]; // 64 hex chars + null terminator
  if (!hash_password_secure(password, hashed_password)) {
    return false;
  }
  
  // Add to database with hashed password
  if (!db_add_user(username, hashed_password)) {
    secure_memzero(hashed_password, sizeof(hashed_password));
    return false; // User already exists or error occurred
  }

  // Also add to hash table with hashed password
  int index = hashFunction1(username);
  int step = hashFunction2(username);

  for (int i = 0; i < TABLE_SIZE; i++) {
    int newIndex = (index + i * step) % TABLE_SIZE;

    if (!userTable[newIndex].isOccupied) {
      strcpy(userTable[newIndex].username, username);
      strcpy(userTable[newIndex].password, hashed_password);
      userTable[newIndex].isOccupied = true;
      
      // Securely clear password hash from memory
      secure_memzero(hashed_password, sizeof(hashed_password));
      return true;
    }
  }

  // Securely clear password hash from memory
  secure_memzero(hashed_password, sizeof(hashed_password));
  return false; // Table is full
}

/**
 * @brief Authenticates a user by username and password with secure verification.
 * @param username The username of the user.
 * @param password The password of the user.
 * @return True if authentication succeeds, false otherwise.
 */
bool authenticateUser(const char *username, const char *password) {
  if (username == nullptr || password == nullptr) {
    return false;
  }
  
  // Initialize security system
  if (!init_password_security()) {
    return false;
  }
  
  // First try to authenticate from hash table
  int index = hashFunction1(username);
  int step = hashFunction2(username);
  
  for (int i = 0; i < TABLE_SIZE; i++) {
    int newIndex = (index + i * step) % TABLE_SIZE;
    
    if (userTable[newIndex].isOccupied) {
      if (strcmp(userTable[newIndex].username, username) == 0) {
        // Found user in hash table, verify password
        return verify_password_secure(password, userTable[newIndex].password);
      }
    }
  }
  
  // If not found in hash table, try database
  char stored_hash[128];
  if (db_get_user_password_hash(username, stored_hash, sizeof(stored_hash))) {
    bool result = verify_password_secure(password, stored_hash);
    secure_memzero(stored_hash, sizeof(stored_hash));
    return result;
  }
  
  return false; // User not found
}

/**
 * @brief Prompts for login credentials and attempts to authenticate the user.
 */
void login() {
  // Use secure strings for sensitive data
  SecureString* username_str = secure_string_create(30);
  SecureString* password_str = secure_string_create(30);
  
  if (username_str == nullptr || password_str == nullptr) {
    printf("Memory allocation failed.\n");
    if (username_str) secure_string_destroy(username_str);
    if (password_str) secure_string_destroy(password_str);
    return;
  }
  
  char temp_username[30], temp_password[30];
  
  printf("Username: ");
  scanf("%29s", temp_username);
  printf("Password: ");
  scanf("%29s", temp_password);
  
  // Set secure strings
  secure_string_set(username_str, temp_username);
  secure_string_set(password_str, temp_password);
  
  // Clear temporary buffers
  secure_memzero(temp_username, sizeof(temp_username));
  secure_memzero(temp_password, sizeof(temp_password));
  
  // Authenticate
  bool auth_result = authenticateUser(secure_string_get(username_str), secure_string_get(password_str));
  
  if (auth_result) {
    printf("Login successful.\n");
  } else {
    printf("Invalid credentials.\n");
  }
  
  // Clean up secure strings
  secure_string_destroy(username_str);
  secure_string_destroy(password_str);
}

/**
 * @brief Prompts for new user credentials and registers the user.
 */
void register_user() {
  // Use secure strings for sensitive data
  SecureString* username_str = secure_string_create(30);
  SecureString* password_str = secure_string_create(30);
  
  if (username_str == nullptr || password_str == nullptr) {
    printf("Memory allocation failed.\n");
    if (username_str) secure_string_destroy(username_str);
    if (password_str) secure_string_destroy(password_str);
    return;
  }
  
  char temp_username[30], temp_password[30];
  
  printf("Username: ");
  scanf("%29s", temp_username);
  printf("Password: ");
  scanf("%29s", temp_password);
  
  // Set secure strings
  secure_string_set(username_str, temp_username);
  secure_string_set(password_str, temp_password);
  
  // Clear temporary buffers
  secure_memzero(temp_username, sizeof(temp_username));
  secure_memzero(temp_password, sizeof(temp_password));
  
  // Register user
  bool register_result = addUser(secure_string_get(username_str), secure_string_get(password_str));
  
  if (register_result) {
    printf("User registered successfully.\n");
  } else {
    printf("User registration failed.\n");
  }
  
  // Clean up secure strings
  secure_string_destroy(username_str);
  secure_string_destroy(password_str);
}

/**
 * @brief Activates guest mode.
 */
void guest_mode() {
  printf("Guest mode Activated.\n");
}

/**
 * @brief Saves users to database (deprecated - database saves automatically).
 */
void save_users_to_file() {
  // No longer using binary files, SQLite saves automatically
  // This function kept for backward compatibility
}

/**
 * @brief Loads users from database.
 */
void load_users_from_file() {
  // Load users from database
  db_load_all_users(userTable, TABLE_SIZE);
}

/**
 * @brief Securely clears the user table from memory
 */
void secure_clear_user_table() {
  // Securely zero the entire user table
  secure_memzero(userTable, sizeof(userTable));
  
  // Clean up password security system
  cleanup_password_security();
}

/**
 * @brief Initializes the authentication system
 * @return True if successful, false on error
 */
bool init_authentication_system() {
  // Initialize the secure password system
  if (!init_password_security()) {
    return false;
  }
  
  // Initialize user table
  memset(userTable, 0, sizeof(userTable));
  
  // Load existing users from database
  load_users_from_file();
  
  return true;
}
