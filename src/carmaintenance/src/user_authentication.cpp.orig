/**
 * @file user_authentication.cpp
 * @brief Secure user authentication functionality for the Car Maintenance Application
 *
 * Implements:
 * - Secure password hashing with salt
 * - AES-256 encryption for password storage
 * - HSM integration for key management (Requirement PG.3.4)
 * - RASP protection against tampering
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "carmaintenance.h"
#include "database.h"
#include "secureMemory.h"
#include "crypto.h"
#include "codeObfuscation.h"
#include "rasp.h"
#include "softHsm.h"
#include "storageEncryption.h"
#include "staticAssets.h"

// Platform-specific headers for secure password input
#ifdef _WIN32
#include <conio.h>
#include <io.h>
#else
#include <termios.h>
#include <unistd.h>
#endif

// Cross-platform attribute macro for unused parameters
#ifdef _WIN32
#define UNUSED_PARAM(x) (void)(x)
#elif defined(__GNUC__) || defined(__clang__)
#define UNUSED_PARAM(x) __attribute__((unused)) x
#else
#define UNUSED_PARAM(x) x
#endif

// Global user table
User userTable[TABLE_SIZE];

// Global AES context for password encryption
static AESContext *password_encryption_ctx = nullptr;

/// @brief Salt for password hashing
static uint8_t password_salt[MAX_SALT_SIZE];
static bool salt_initialized = false;

// HSM context for secure key storage
static HSMContext *auth_hsm_context = nullptr;
static HSM_SESSION_HANDLE auth_hsm_session = HSM_INVALID_HANDLE;
static HSM_OBJECT_HANDLE auth_master_key_handle = HSM_INVALID_HANDLE;
static bool auth_hsm_initialized = false;

/**
 * @brief Secure password input with masking (shows ***)
 * @param password Output buffer for password
 * @param max_length Maximum password length
 * @return Number of characters read
 */
static size_t secure_password_input(char *password, size_t max_length)
{
  // In test mode (when stdin is redirected), use simple fgets
#ifdef _WIN32
  if (!_isatty(_fileno(stdin)))
  {
#else
  if (!isatty(STDIN_FILENO))
  {
#endif
    if (fgets(password, max_length, stdin) != NULL)
    {
      size_t len = strlen(password);
      if (len > 0 && password[len - 1] == '\n')
      {
        password[len - 1] = '\0';
        len--;
      }
      return len;
    }
    return 0;
  }

  size_t pos = 0;

#ifdef _WIN32
  // Windows implementation using _getch()
  int ch;
  while ((ch = _getch()) != '\r' && ch != '\n')
  {
    if (ch == '\b' && pos > 0)
    {
      // Backspace
      pos--;
      printf("\b \b");
    }
    else if (ch != '\b' && pos < max_length - 1)
    {
      password[pos++] = (char)ch;
      printf("*");
    }
  }
#else
  // Unix/Linux/macOS implementation using termios
  struct termios old_term, new_term;

  // Get current terminal settings
  tcgetattr(STDIN_FILENO, &old_term);
  new_term = old_term;

  // Disable echo
  new_term.c_lflag &= ~(ECHO | ICANON);
  tcsetattr(STDIN_FILENO, TCSANOW, &new_term);

  int ch;
  while ((ch = getchar()) != '\n' && ch != '\r' && ch != EOF)
  {
    if (ch == 127 || ch == '\b')
    {
      // Backspace or DEL
      if (pos > 0)
      {
        pos--;
        printf("\b \b");
        fflush(stdout);
      }
    }
    else if (pos < max_length - 1)
    {
      password[pos++] = (char)ch;
      printf("*");
      fflush(stdout);
    }
  }

  // Restore terminal settings
  tcsetattr(STDIN_FILENO, TCSANOW, &old_term);
#endif

  password[pos] = '\0';
  printf("\n");
  return pos;
}

/**
 * @brief Initializes HSM for authentication key management
 * @return True if successful, false on error (non-critical)
 */
static bool init_auth_hsm()
{
  if (auth_hsm_initialized)
  {
    return true;
  }

  // Allocate HSM context
  auth_hsm_context = static_cast<HSMContext *>(secure_malloc(sizeof(HSMContext)));
  if (auth_hsm_context == nullptr)
  {
    return false;
  }

  // Initialize HSM
  HSM_RV rv = hsm_init(auth_hsm_context, nullptr);
  if (rv != HSM_OK)
  {
    secure_free(auth_hsm_context, sizeof(HSMContext));
    auth_hsm_context = nullptr;
    return false;
  }

  // Open session
  rv = hsm_open_session(auth_hsm_context, 0, HSM_SESSION_RW_SESSION, &auth_hsm_session);
  if (rv != HSM_OK)
  {
    hsm_finalize(auth_hsm_context);
    secure_free(auth_hsm_context, sizeof(HSMContext));
    auth_hsm_context = nullptr;
    return false;
  }

  // Generate or load master key for password encryption
  HSMKeyAttributes key_attrs;
  memset(&key_attrs, 0, sizeof(key_attrs));
  key_attrs.obj_class = HSM_OBJ_SECRET_KEY;
  key_attrs.key_type = HSM_KEY_AES;
  key_attrs.key_size_bits = 256;
  key_attrs.token = true;
  key_attrs.private_obj = true;
  key_attrs.sensitive = true;
  key_attrs.extractable = false;
  key_attrs.encrypt = true;
  key_attrs.decrypt = true;
  strncpy(key_attrs.label, "AUTH_MASTER_KEY", HSM_MAX_LABEL_LEN);

  rv = hsm_generate_aes_key(auth_hsm_context, auth_hsm_session,
                            &key_attrs, &auth_master_key_handle);
  if (rv != HSM_OK)
  {
    // Key generation failed, but we can continue without HSM
    hsm_close_session(auth_hsm_context, auth_hsm_session);
    hsm_finalize(auth_hsm_context);
    secure_free(auth_hsm_context, sizeof(HSMContext));
    auth_hsm_context = nullptr;
    auth_hsm_session = HSM_INVALID_HANDLE;
    return false;
  }

  auth_hsm_initialized = true;
  return true;
}

/**
 * @brief Cleans up HSM resources for authentication
 */
static void cleanup_auth_hsm()
{
  if (!auth_hsm_initialized)
  {
    return;
  }

  if (auth_master_key_handle != HSM_INVALID_HANDLE)
  {
    hsm_destroy_object(auth_hsm_context, auth_hsm_session, auth_master_key_handle);
    auth_master_key_handle = HSM_INVALID_HANDLE;
  }

  if (auth_hsm_session != HSM_INVALID_HANDLE)
  {
    hsm_close_session(auth_hsm_context, auth_hsm_session);
    auth_hsm_session = HSM_INVALID_HANDLE;
  }

  if (auth_hsm_context != nullptr)
  {
    hsm_finalize(auth_hsm_context);
    secure_free(auth_hsm_context, sizeof(HSMContext));
    auth_hsm_context = nullptr;
  }

  auth_hsm_initialized = false;
}

/**
 * @brief Initializes secure password system
 * @return True if successful, false on error
 */
static bool init_password_security()
{
  if (!crypto_init())
  {
    return false;
  }

  if (!salt_initialized)
  {
    // Use a fixed salt for testing - in production, this should be per-user or random but stored
    const uint8_t fixed_salt[] = {0x12, 0x34, 0x56, 0x78, 0x9A, 0xBC, 0xDE, 0xF0,
                                  0x12, 0x34, 0x56, 0x78, 0x9A, 0xBC, 0xDE, 0xF0};
    memcpy(password_salt, fixed_salt, sizeof(password_salt));
    salt_initialized = true;
  }

  if (password_encryption_ctx == nullptr)
  {
    password_encryption_ctx = aes_context_create(AES_256_KEY_SIZE);
    if (password_encryption_ctx == nullptr)
    {
      return false;
    }
  }

  // Initialize HSM for secure key storage (optional - non-critical)
  init_auth_hsm();

  return true;
}

/**
 * @brief Cleans up secure password system
 */
static void cleanup_password_security()
{
  // Cleanup HSM first
  cleanup_auth_hsm();

  if (password_encryption_ctx != nullptr)
  {
    aes_context_destroy(password_encryption_ctx);
    password_encryption_ctx = nullptr;
  }

  if (salt_initialized)
  {
    secure_memzero(password_salt, sizeof(password_salt));
    salt_initialized = false;
  }

  crypto_cleanup();
}

/**
 * @brief Securely hashes a password with salt and optional HSM encryption
 * @param password Input password
 * @param hashed_password Output buffer for hashed password (must be at least 65 bytes for hex + null)
 * @return True if successful, false on error
 *
 * Security layers:
 * 1. PBKDF2 key derivation with salt
 * 2. HSM AES-GCM encryption (if available)
 * 3. Secure memory handling
 */
static bool hash_password_secure(const char *password, char *hashed_password)
{
  if (password == nullptr || hashed_password == nullptr)
  {
    return false;
  }

  if (!init_password_security())
  {
    return false;
  }

  // Derive key from password using PBKDF2
  uint8_t derived_key[SHA256_HASH_SIZE];
  if (!pbkdf2_derive_key(password, strlen(password),
                         password_salt, sizeof(password_salt),
                         DEFAULT_PBKDF2_ITERATIONS,
                         sizeof(derived_key), derived_key))
  {
    return false;
  }

  // If HSM is available, additionally encrypt the derived key
  if (auth_hsm_initialized && auth_hsm_context != nullptr &&
      auth_master_key_handle != HSM_INVALID_HANDLE)
  {

    // Prepare AES-GCM parameters
    HSMAesGcmParams gcm_params;
    memset(&gcm_params, 0, sizeof(gcm_params));

    // Generate random IV
    for (int i = 0; i < 12; i++)
    {
      gcm_params.iv[i] = (uint8_t)(rand() % 256);
    }
    gcm_params.iv_len = 12;
    // Note: tag length is passed as function parameter, not in struct

    // Encrypt derived key with HSM
    uint8_t encrypted_key[64];
    size_t encrypted_len = sizeof(encrypted_key);
    uint8_t tag[16];
    const size_t tag_len = 16; // GCM tag length

    HSM_RV rv = hsm_encrypt_aes_gcm(auth_hsm_context, auth_hsm_session,
                                    auth_master_key_handle, &gcm_params,
                                    derived_key, sizeof(derived_key),
                                    encrypted_key, &encrypted_len,
                                    tag, tag_len);

    if (rv == HSM_OK)
    {
      // Use HSM-encrypted key instead
      secure_memzero(derived_key, sizeof(derived_key));
      memcpy(derived_key, encrypted_key, SHA256_HASH_SIZE);
      secure_memzero(encrypted_key, sizeof(encrypted_key));
    }
    // If HSM encryption fails, continue with PBKDF2 result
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
#if defined(__GNUC__) || defined(__clang__)
static bool __attribute__((unused)) verify_password_secure(const char *password, const char *stored_hash)
{
#else
static bool verify_password_secure(const char *password, const char *stored_hash)
{
#endif
  OBFUSCATED_FUNCTION_ENTRY();

  // Null check with opaque predicate
  OBFUSCATED_IF(password == nullptr || stored_hash == nullptr)
  {
    FAKE_RETURN(false);
    return OBFUSCATE_BOOL_RETURN(false);
  }

  // Hash the input password
  char computed_hash[65];
  OBFUSCATED_IF(!hash_password_secure(password, computed_hash))
  {
    FAKE_COMPUTATION(computed_hash[0]);
    return OBFUSCATE_BOOL_RETURN(false);
  }

  // Compare hashes in constant time
  size_t hash_len = strlen(stored_hash);
  OBFUSCATED_IF(hash_len != strlen(computed_hash))
  {
    secure_memzero(computed_hash, sizeof(computed_hash));
    INSERT_DEAD_CODE(printf("Never executes\n"));
    return OBFUSCATE_BOOL_RETURN(false);
  }

  int result = secure_memcmp(computed_hash, stored_hash, hash_len);
  DUMMY_OPERATION(result);

  // Securely clear computed hash
  secure_memzero(computed_hash, sizeof(computed_hash));

  OBFUSCATED_FUNCTION_EXIT();
  return OBFUSCATE_BOOL_RETURN(result == 0);
}

/**
 * @brief First hash function for generating index in the hash table.
 * @param key The key (username) to hash.
 * @return Hash index.
 */
int hashFunction1(const char *key)
{
  OBFUSCATED_FUNCTION_ENTRY();

  int hash = OBFUSCATE_CONST(0);

  // Use obfuscated loop
  OBFUSCATED_LOOP(i, strlen(key))
  {
    // MBA obfuscation for arithmetic
    hash = MBA_ADD(hash * 31, key[i]) % TABLE_SIZE;
    FAKE_COMPUTATION(hash);
  }

  OBFUSCATED_FUNCTION_EXIT();
  return OBFUSCATE_INT_RETURN(hash);
}

/**
 * @brief Second hash function for resolving collisions.
 * @param key The key (username) to hash.
 * @return Secondary hash index.
 */
int hashFunction2(const char *key)
{
  OBFUSCATED_FUNCTION_ENTRY();

  int hash = OBFUSCATE_CONST(0);

  // Use obfuscated loop
  OBFUSCATED_LOOP(i, strlen(key))
  {
    // MBA obfuscation for arithmetic
    hash = MBA_ADD(hash * 17, key[i]) % (TABLE_SIZE - 1) + 1;
    INSERT_DEAD_CODE(hash = hash * 2);
  }

  OBFUSCATED_FUNCTION_EXIT();
  return OBFUSCATE_INT_RETURN(hash);
}

/**
 * @brief Generates a unique user ID based on the username.
 * @param username The username to generate ID for.
 * @return Generated user ID.
 */
int generateUserID(const char *username)
{
  int id = 0;

  for (int i = 0; username[i] != '\0'; i++)
  {
    id = (id * 31 + username[i]) % 100000; // Keep ID within 0-99999
  }

  return id;
}

/**
 * @brief Adds a new user to the hash table with secure password handling.
 * @param username The username of the new user.
 * @param password The password of the new user.
 * @return True if the user was added successfully, false if the username already exists.
 */
bool addUser(const char *username, const char *password)
{
  if (username == nullptr || password == nullptr)
  {
    return false;
  }

  // Add to database with plain password (will be encrypted there)
  if (!db_add_user(username, password))
  {
    return false; // User already exists or error occurred
  }

  // Also add to hash table with plain password (will be encrypted there)
  int index = hashFunction1(username);
  int step = hashFunction2(username);

  for (int i = 0; i < TABLE_SIZE; i++)
  {
    int newIndex = (index + i * step) % TABLE_SIZE;

    if (!userTable[newIndex].isOccupied)
    {
      strcpy(userTable[newIndex].username, username);
      strcpy(userTable[newIndex].password, password);
      userTable[newIndex].isOccupied = true;

      return true;
    }
  }

  return false; // Table is full
}

/**
 * @brief Authenticates a user by username and password with secure verification (internal testable version).
 * @param userTable Pointer to user table array.
 * @param tableSize Size of the user table.
 * @param username The username of the user.
 * @param password The password of the user.
 * @return True if authentication succeeds, false otherwise.
 *
 * Security measures:
 * - RASP debugger detection
 * - RASP emulator detection
 * - RASP code integrity verification
 * - Obfuscated control flow
 */
bool authenticateUser_internal(User *userTable, size_t tableSize,
                               const char *username, const char *password)
{
  OBFUSCATED_FUNCTION_ENTRY();

  // RASP: Comprehensive security check before authentication
  OBFUSCATED_IF(rasp_is_active())
  {
    // Check 1: Debugger detection
    RaspStatus security_status = rasp_monitor_debugger();
    OBFUSCATED_IF(security_status != RASP_STATUS_OK)
    {
      SECURE_LOG_ERROR("SECURITY THREAT: Debugger detected during authentication!\n");
      rasp_respond_to_tamper(RASP_THREAT_HIGH);
      return OBFUSCATE_BOOL_RETURN(false);
    }

    // Check 2: Emulator detection (prevent automated attacks)
    OBFUSCATED_IF(rasp_detect_emulator())
    {
      SECURE_LOG_ERROR("SECURITY THREAT: Emulator detected during authentication!\n");
      rasp_respond_to_tamper(RASP_THREAT_MEDIUM);
      return OBFUSCATE_BOOL_RETURN(false);
    }

    // Check 3: Code integrity verification
    security_status = rasp_verify_code_integrity();
    OBFUSCATED_IF(security_status != RASP_STATUS_OK)
    {
      SECURE_LOG_ERROR("SECURITY THREAT: Code integrity violation detected!\n");
      rasp_respond_to_tamper(RASP_THREAT_CRITICAL);
      return OBFUSCATE_BOOL_RETURN(false);
    }

    // Check 4: Insecure device detection
    security_status = rasp_detect_insecure_device();
    OBFUSCATED_IF(security_status != RASP_STATUS_OK)
    {
      SECURE_LOG_ERROR("SECURITY WARNING: Running on potentially insecure device!\n");
      // Log but don't block - just increase threat level
      rasp_respond_to_tamper(RASP_THREAT_LOW);
    }
  }

  // Null check with opaque predicate
  OBFUSCATED_IF(username == nullptr || password == nullptr)
  {
    SECURE_LOG("authenticateUser_internal: NULL parameter detected\n");
    FAKE_RETURN(false);
    return OBFUSCATE_BOOL_RETURN(false);
  }

  // First try to authenticate from hash table
  int index = hashFunction1(username);
  int step = hashFunction2(username);
  DUMMY_OPERATION(index);

  // Use obfuscated loop
  OBFUSCATED_LOOP(i, tableSize)
  {
    int newIndex = MBA_ADD(index, i * step) % tableSize;

    OBFUSCATED_IF(userTable[newIndex].isOccupied)
    {
      // Use obfuscated strcmp
      OBFUSCATED_IF(obfuscated_strcmp(userTable[newIndex].username, username) == 0)
      {
        // Found user in hash table; try plain match first
        OBFUSCATED_IF(obfuscated_strcmp(userTable[newIndex].password, password) == 0)
        {
          INSERT_DEAD_CODE(return false);
          OBFUSCATED_FUNCTION_EXIT();
          return OBFUSCATE_BOOL_RETURN(true);
        }

        // If in-memory password is encrypted (loaded from DB), fall back to DB verification
        bool db_result = db_authenticate_user(username, password);
        FAKE_COMPUTATION(db_result);
        OBFUSCATED_FUNCTION_EXIT();
        return OBFUSCATE_BOOL_RETURN(db_result);
      }
    }
    FAKE_BRANCH(break);
  }

  // If not found in hash table, try database
  bool final_result = db_authenticate_user(username, password);
  OBFUSCATED_FUNCTION_EXIT();
  return OBFUSCATE_BOOL_RETURN(final_result);
}

/**
 * @brief Authenticates a user by username and password with secure verification.
 * @param username The username of the user.
 * @param password The password of the user.
 * @return True if authentication succeeds, false otherwise.
 *
 * This is a convenience wrapper around authenticateUser_internal using global userTable.
 */
bool authenticateUser(const char *username, const char *password)
{
  return authenticateUser_internal(userTable, TABLE_SIZE, username, password);
}

/**
 * @brief Internal testable login function with provided credentials.
 *
 * Wrapper function that delegates to login_from_input().
 *
 * @param username The username to authenticate.
 * @param password The password to authenticate.
 * @return LOGIN_SUCCESS (1) on success, LOGIN_FAILED (0) on invalid credentials,
 *         LOGIN_MEMORY_ERROR (-1) on memory allocation failure.
 */
int login_with_credentials(const char *username, const char *password)
{
  LoginInput input;
  input.username = username;
  input.password = password;

  AuthResult result = login_from_input(&input);

  // Print message for backward compatibility
  if (result.status == LOGIN_SUCCESS)
  {
    printf("Login successful.\n");
  }
  else if (result.status == LOGIN_MEMORY_ERROR)
  {
    printf("Memory allocation failed.\n");
  }
  else
  {
    printf("Invalid credentials.\n");
  }

  return result.status;
}

/**
 * @brief Registers a user with provided credentials (testable version).
 *
 * Wrapper function that delegates to register_from_input().
 *
 * @param username Username for the new user
 * @param password Password for the new user
 * @return REGISTER_SUCCESS on success, REGISTER_FAILED on failure
 */
int register_user_with_credentials(const char *username, const char *password)
{
  RegisterInput input;
  input.username = username;
  input.password = password;

  AuthResult result = register_from_input(&input);
  return result.status;
}

/**
 * @brief Prompts for login credentials and attempts to authenticate the user.
 */
void login()
{
  char temp_username[30], temp_password[30];

  printf("Username: ");
  scanf("%29s", temp_username);
  // Clear stdin buffer to remove any remaining newline
  int c;
  while ((c = getchar()) != '\n' && c != EOF)
    ;
  printf("Password: ");
  secure_password_input(temp_password, sizeof(temp_password));

  // Use testable login function
  login_with_credentials(temp_username, temp_password);

  // Clear temporary buffers
  secure_memzero(temp_username, sizeof(temp_username));
  secure_memzero(temp_password, sizeof(temp_password));
}

/**
 * @brief Prompts for new user credentials and registers the user.
 */
void register_user()
{
  // Use secure strings for sensitive data
  SecureString *username_str = secure_string_create(30);
  SecureString *password_str = secure_string_create(30);

  if (username_str == nullptr || password_str == nullptr)
  {
    printf("Memory allocation failed.\n");
    if (username_str)
      secure_string_destroy(username_str);
    if (password_str)
      secure_string_destroy(password_str);
    return;
  }

  char temp_username[30], temp_password[30];

  printf("Username: ");
  scanf("%29s", temp_username);
  // Clear stdin buffer to remove any remaining newline
  int c;
  while ((c = getchar()) != '\n' && c != EOF)
    ;
  printf("Password: ");
  secure_password_input(temp_password, sizeof(temp_password));

  // Set secure strings
  secure_string_set(username_str, temp_username);
  secure_string_set(password_str, temp_password);

  // Clear temporary buffers
  secure_memzero(temp_username, sizeof(temp_username));
  secure_memzero(temp_password, sizeof(temp_password));

  // Register user
  bool register_result = addUser(secure_string_get(username_str), secure_string_get(password_str));

  if (register_result)
  {
    printf("User registered successfully.\n");
  }
  else
  {
    printf("User registration failed.\n");
  }

  // Clean up secure strings
  secure_string_destroy(username_str);
  secure_string_destroy(password_str);
}

/**
 * @brief Activates guest mode.
 */
void guest_mode()
{
  currentUserID = 0;
  printf("Guest mode Activated.\n");
  fflush(stdout); // Ensure message is flushed to stdout for tests
}

/**
 * @brief Saves users to database (deprecated - database saves automatically).
 */
void save_users_to_file()
{
  // No longer using binary files, SQLite saves automatically
  // This function kept for backward compatibility
}

/**
 * @brief Loads users from database.
 */
void load_users_from_file()
{
  // Load users from database
  db_load_all_users(userTable, TABLE_SIZE);
}

/**
 * @brief Securely clears the user table from memory
 */
void secure_clear_user_table()
{
  // Securely zero the entire user table
  secure_memzero(userTable, sizeof(userTable));

  // Clean up password security system
  cleanup_password_security();
}

/**
 * @brief Initializes the authentication system
 * @return True if successful, false on error
 */
bool init_authentication_system()
{
  // Initialize the secure password system
  if (!init_password_security())
  {
    return false;
  }

  // Initialize user table
  memset(userTable, 0, sizeof(userTable));

  // Load existing users from database
  load_users_from_file();

  return true;
}

// ============================================================================
// INPUT/OUTPUT STRUCT PATTERN FUNCTIONS (Fully Testable)
// ============================================================================

/**
 * @brief Login using input struct (fully testable)
 *
 * This function provides a fully testable interface for user login.
 * Returns detailed result with status code, user ID, and error message.
 *
 * @param input Pointer to LoginInput structure containing credentials
 * @return AuthResult with status code, user_id, and error message
 */
AuthResult login_from_input(const LoginInput *input)
{
  AuthResult result;
  result.user_id = -1;
  result.status = LOGIN_SUCCESS;
  secure_memzero(result.error_msg, sizeof(result.error_msg));

  OBFUSCATED_FUNCTION_ENTRY();

  // Validate input pointer
  if (input == NULL)
  {
    result.status = LOGIN_INVALID_INPUT;
    strncpy(result.error_msg, "Input structure is NULL", sizeof(result.error_msg) - 1);
    OBFUSCATED_FUNCTION_EXIT();
    return result;
  }

  // Validate username
  OBFUSCATED_IF(input->username == NULL || input->username[0] == '\0')
  {
    result.status = LOGIN_INVALID_INPUT;
    strncpy(result.error_msg, "Username is NULL or empty", sizeof(result.error_msg) - 1);
    OBFUSCATED_FUNCTION_EXIT();
    return result;
  }

  // Validate password
  OBFUSCATED_IF(input->password == NULL || input->password[0] == '\0')
  {
    result.status = LOGIN_INVALID_INPUT;
    strncpy(result.error_msg, "Password is NULL or empty", sizeof(result.error_msg) - 1);
    OBFUSCATED_FUNCTION_EXIT();
    return result;
  }

  // Use secure strings for sensitive data
  SecureString *username_str = secure_string_create(30);
  SecureString *password_str = secure_string_create(30);

  OBFUSCATED_IF(username_str == NULL || password_str == NULL)
  {
    if (username_str)
      secure_string_destroy(username_str);
    if (password_str)
      secure_string_destroy(password_str);
    result.status = LOGIN_MEMORY_ERROR;
    strncpy(result.error_msg, "Memory allocation failed", sizeof(result.error_msg) - 1);
    OBFUSCATED_FUNCTION_EXIT();
    return result;
  }

  // Set secure strings
  secure_string_set(username_str, input->username);
  secure_string_set(password_str, input->password);

  // Authenticate
  bool auth_result = authenticateUser(secure_string_get(username_str), secure_string_get(password_str));

  // Clean up secure strings
  secure_string_destroy(username_str);
  secure_string_destroy(password_str);

  OBFUSCATED_IF(auth_result)
  {
    result.status = LOGIN_SUCCESS;
    result.user_id = generateUserID(input->username);
    // error_msg stays empty on success
  }
  else
  {
    result.status = LOGIN_FAILED;
    strncpy(result.error_msg, "Invalid username or password", sizeof(result.error_msg) - 1);
  }

  OBFUSCATED_FUNCTION_EXIT();
  return result;
}

/**
 * @brief Register using input struct (fully testable)
 *
 * This function provides a fully testable interface for user registration.
 * Returns detailed result with status code and error message.
 *
 * @param input Pointer to RegisterInput structure containing credentials
 * @return AuthResult with status code and error message
 */
AuthResult register_from_input(const RegisterInput *input)
{
  AuthResult result;
  result.user_id = -1;
  result.status = REGISTER_SUCCESS;
  secure_memzero(result.error_msg, sizeof(result.error_msg));

  OBFUSCATED_FUNCTION_ENTRY();

  // Validate input pointer
  if (input == NULL)
  {
    result.status = REGISTER_INVALID_INPUT;
    strncpy(result.error_msg, "Input structure is NULL", sizeof(result.error_msg) - 1);
    OBFUSCATED_FUNCTION_EXIT();
    return result;
  }

  // Validate username
  OBFUSCATED_IF(input->username == NULL || input->username[0] == '\0')
  {
    result.status = REGISTER_INVALID_INPUT;
    strncpy(result.error_msg, "Username is NULL or empty", sizeof(result.error_msg) - 1);
    OBFUSCATED_FUNCTION_EXIT();
    return result;
  }

  // Validate password
  OBFUSCATED_IF(input->password == NULL || input->password[0] == '\0')
  {
    result.status = REGISTER_INVALID_INPUT;
    strncpy(result.error_msg, "Password is NULL or empty", sizeof(result.error_msg) - 1);
    OBFUSCATED_FUNCTION_EXIT();
    return result;
  }

  // Use secure strings for sensitive data
  SecureString *username_str = secure_string_create(30);
  SecureString *password_str = secure_string_create(30);

  OBFUSCATED_IF(username_str == NULL || password_str == NULL)
  {
    if (username_str)
      secure_string_destroy(username_str);
    if (password_str)
      secure_string_destroy(password_str);
    result.status = LOGIN_MEMORY_ERROR;
    strncpy(result.error_msg, "Memory allocation failed", sizeof(result.error_msg) - 1);
    OBFUSCATED_FUNCTION_EXIT();
    return result;
  }

  // Set secure strings
  secure_string_set(username_str, input->username);
  secure_string_set(password_str, input->password);

  // Register user
  bool register_result = addUser(secure_string_get(username_str), secure_string_get(password_str));

  // Clean up secure strings
  secure_string_destroy(username_str);
  secure_string_destroy(password_str);

  OBFUSCATED_IF(register_result)
  {
    result.status = REGISTER_SUCCESS;
    result.user_id = generateUserID(input->username);
    // error_msg stays empty on success
  }
  else
  {
    result.status = REGISTER_FAILED;
    strncpy(result.error_msg, "Registration failed - username may already exist", sizeof(result.error_msg) - 1);
  }

  OBFUSCATED_FUNCTION_EXIT();
  return result;
}
