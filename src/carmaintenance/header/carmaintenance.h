/**
 * @file carmaintenanceapp.h
 * @brief Car Maintenance header file
 *
 */

#ifndef CARMAINTENANCE_H
#define CARMAINTENANCE_H

#include <stdbool.h>
#include "database.h"
#include "deviceSecurity.h"
#include "secureCommunication.h"
#include "softHsm.h"
#include "crypto.h"

#define TABLE_SIZE 100

// ==================== Return Codes for Testable Functions ====================
// Login/Register return codes
#define LOGIN_SUCCESS 1
#define LOGIN_FAILED 0
#define LOGIN_MEMORY_ERROR -1
#define LOGIN_INVALID_INPUT -2
#define REGISTER_SUCCESS 1
#define REGISTER_FAILED 0
#define REGISTER_DUPLICATE -1
#define REGISTER_INVALID_INPUT -2

// Service operation return codes
#define SERVICE_SUCCESS 1
#define SERVICE_FAILED 0
#define SERVICE_NOT_FOUND -1
#define SERVICE_FULL -2
#define SERVICE_INVALID_INPUT -3
#define SERVICE_DB_ERROR -4

// ==================== Service Input/Output Structures ====================
/**
 * @brief Input structure for service log operations
 */
typedef struct {
  const char *date;     /**< Service date (YYYY-MM-DD format) */
  const char *type;     /**< Service type (e.g., "Oil Change") */
  const char *provider; /**< Service provider name */
  double cost;          /**< Service cost */
} ServiceInput;

/**
 * @brief Output/Result structure for service operations
 */
typedef struct {
  int status;          /**< Result status code (SERVICE_SUCCESS, etc.) */
  int service_id;      /**< Created/affected service ID (-1 if not applicable) */
  char error_msg[128]; /**< Error message if operation failed */
} ServiceResult;

/**
 * @brief Input structure for editing a service
 */
typedef struct {
  int id;                   /**< Service ID to edit */
  const char *new_type;     /**< New service type */
  const char *new_provider; /**< New service provider */
  double new_cost;          /**< New service cost */
} ServiceEditInput;

/**
 * @brief Input structure for deleting a service
 */
typedef struct {
  int id; /**< Service ID to delete */
} ServiceDeleteInput;

// ==================== Authentication Input/Output Structures ====================
/**
 * @brief Input structure for login operations
 */
typedef struct {
  const char *username; /**< Username for login */
  const char *password; /**< Password for login */
} LoginInput;

/**
 * @brief Input structure for registration operations
 */
typedef struct {
  const char *username; /**< Username for new account */
  const char *password; /**< Password for new account */
} RegisterInput;

/**
 * @brief Output/Result structure for authentication operations
 */
typedef struct {
  int status;          /**< Result status code (LOGIN_SUCCESS, etc.) */
  int user_id;         /**< User ID if login successful (-1 otherwise) */
  char error_msg[128]; /**< Error message if operation failed */
} AuthResult;

/**
 * @brief User data structure to store username, password, and occupancy status.
 */
typedef struct {
  char username[30]; /**< Username of the user */
  char password[30]; /**< Password of the user */
  bool isOccupied;   /**< Occupancy status of the user slot */
} User;

/**
 * @brief Global user table.
 */
extern User userTable[TABLE_SIZE];
extern int currentUserID;

/**
 * @brief Hash function 1 for user table.
 * @param key The key to hash.
 * @return The hash value.
 */
int hashFunction1(const char *key);

/**
 * @brief Hash function 2 for user table.
 * @param key The key to hash.
 * @return The hash value.
 */
int hashFunction2(const char *key);

/**
 * @brief Adds a new user to the user table.
 * @param username Username of the new user.
 * @param password Password of the new user.
 * @return True if the user is added successfully, false otherwise.
 */
bool addUser(const char *username, const char *password);

/**
 * @brief Authenticates a user based on username and password (internal testable version).
 * @param userTable Pointer to user table array.
 * @param tableSize Size of the user table.
 * @param username Username of the user.
 * @param password Password of the user.
 * @return True if authentication is successful, false otherwise.
 */
bool authenticateUser_internal(User *userTable, size_t tableSize,
                               const char *username, const char *password);

/**
 * @brief Authenticates a user based on username and password.
 * @param username Username of the user.
 * @param password Password of the user.
 * @return True if authentication is successful, false otherwise.
 */
bool authenticateUser(const char *username, const char *password);

/**
 * @brief Generates a unique user ID based on the username.
 * @param username The username to generate the ID for.
 * @return The generated user ID.
 */
int generateUserID(const char *username);

/**
 * @brief Login function for the user.
 */
void login();

/**
 * @brief Registers a new user.
 */
void register_user();

/**
 * @brief Guest mode login function.
 */
void guest_mode();

/**
 * @brief Structure to hold component status information.
 */
typedef struct {
  int id;          /**< ID of the component */
  char name[50];   /**< Name of the component */
  char status[20]; /**< Status of the component */
} ComponentStatus;

// ==================== User Data Management Functions ====================
/// @brief Saves user data to database
void save_users_to_file();
/// @brief Loads user data from database
void load_users_from_file();
/// @brief Securely clears the user table from memory
void secure_clear_user_table();
/// @brief Initializes the authentication system
bool init_authentication_system();

// ==================== Service History Functions ====================
/// @brief Logs a new service entry
void log_service();
/// @brief Displays all service history
void view_service_history();
/// @brief Edits an existing service entry
void edit_service_entry();
/// @brief Deletes a service entry
void delete_service_entry();
/// @brief Saves service history to database
void save_service_history();
/// @brief Loads service history from database
void load_service_history();

// ==================== Testable Service Functions ====================
/// @brief Logs a service with provided data (testable version)
/// @return SERVICE_SUCCESS on success, error code on failure
int log_service_with_data(const char *date, const char *type, const char *provider, double cost);

/// @brief Edits a service with provided data (testable version)
/// @return SERVICE_SUCCESS on success, SERVICE_NOT_FOUND if ID not found
int edit_service_with_data(int id, const char *newType, const char *newProvider, double newCost);

/// @brief Deletes a service by ID (testable version)
/// @return SERVICE_SUCCESS on success, SERVICE_NOT_FOUND if ID not found
int delete_service_by_id(int id);

// ==================== Input/Output Struct Pattern Functions ====================
/// @brief Logs a service using input struct (fully testable)
/// @param input Pointer to ServiceInput structure
/// @return ServiceResult with status, service_id, and error_msg
ServiceResult log_service_from_input(const ServiceInput *input);

/// @brief Edits a service using input struct (fully testable)
/// @param input Pointer to ServiceEditInput structure
/// @return ServiceResult with status and error_msg
ServiceResult edit_service_from_input(const ServiceEditInput *input);

/// @brief Deletes a service using input struct (fully testable)
/// @param input Pointer to ServiceDeleteInput structure
/// @return ServiceResult with status and error_msg
ServiceResult delete_service_from_input(const ServiceDeleteInput *input);

// ==================== Testable Login/Register Functions ====================
/// @brief Login with credentials (testable version)
/// @return LOGIN_SUCCESS on success, LOGIN_FAILED on failure
int login_with_credentials(const char *username, const char *password);

/// @brief Register user with credentials (testable version)
/// @return LOGIN_SUCCESS on success, LOGIN_FAILED on failure
int register_user_with_credentials(const char *username, const char *password);

// ==================== Auth Input/Output Struct Pattern Functions ====================
/// @brief Login using input struct (fully testable)
/// @param input Pointer to LoginInput structure
/// @return AuthResult with status, user_id, and error_msg
AuthResult login_from_input(const LoginInput *input);

/// @brief Register using input struct (fully testable)
/// @param input Pointer to RegisterInput structure
/// @return AuthResult with status and error_msg
AuthResult register_from_input(const RegisterInput *input);

// ==================== Reminder Input/Output Structures ====================
// Return codes for reminder operations
#define REMINDER_SUCCESS 1
#define REMINDER_FAILED 0
#define REMINDER_NOT_FOUND -1
#define REMINDER_FULL -2
#define REMINDER_INVALID_INPUT -3
#define REMINDER_DB_ERROR -4

/**
 * @brief Input structure for adding a reminder
 */
typedef struct {
  const char *description; /**< Reminder description */
  int priority;            /**< Priority level */
} ReminderInput;

/**
 * @brief Input structure for editing a reminder
 */
typedef struct {
  int id;                      /**< Reminder ID to edit */
  const char *new_description; /**< New description */
  int new_priority;            /**< New priority */
} ReminderEditInput;

/**
 * @brief Input structure for deleting a reminder
 */
typedef struct {
  int id; /**< Reminder ID to delete */
} ReminderDeleteInput;

/**
 * @brief Output/Result structure for reminder operations
 */
typedef struct {
  int status;          /**< Result status code */
  int reminder_id;     /**< Created/affected reminder ID (-1 if N/A) */
  char error_msg[128]; /**< Error message if failed */
} ReminderResult;

// ==================== Maintenance Reminders Functions ====================
/// @brief Adds a new maintenance reminder
void add_reminder();
/// @brief Displays all maintenance reminders
void view_reminders();
/// @brief Edits an existing reminder
void edit_reminder();
/// @brief Deletes a reminder
void delete_reminder();
/// @brief Saves reminders to database
void save_reminders_to_file();
/// @brief Loads reminders from database
void load_reminders_from_file();

// ==================== Reminder Input/Output Pattern Functions ====================
/// @brief Adds a reminder using input struct (fully testable)
/// @param input Pointer to ReminderInput structure
/// @return ReminderResult with status, reminder_id, and error_msg
ReminderResult add_reminder_from_input(const ReminderInput *input);

/// @brief Edits a reminder using input struct (fully testable)
/// @param input Pointer to ReminderEditInput structure
/// @return ReminderResult with status and error_msg
ReminderResult edit_reminder_from_input(const ReminderEditInput *input);

/// @brief Deletes a reminder using input struct (fully testable)
/// @param input Pointer to ReminderDeleteInput structure
/// @return ReminderResult with status and error_msg
ReminderResult delete_reminder_from_input(const ReminderDeleteInput *input);

/// @brief Gets the count of reminders (testable)
/// @return Number of reminders in memory
int get_reminder_count();

/// @brief Gets a reminder by index (testable)
/// @param index The index in the reminders array
/// @param out_id Output for reminder ID
/// @param out_description Output buffer for description
/// @param desc_size Size of description buffer
/// @param out_priority Output for priority
/// @return REMINDER_SUCCESS if found, REMINDER_NOT_FOUND otherwise
int get_reminder_by_index(int index, int *out_id, char *out_description, size_t desc_size, int *out_priority);

// ==================== Expense Logging Functions ====================
/// @brief Logs a new expense
void log_expense();
/// @brief Displays all logged expenses
void view_expenses();
/// @brief Generates an expense report
void generate_expense_report();
/// @brief Saves expenses to database
void save_expenses_to_file();
/// @brief Loads expenses from database
void load_expenses_from_file();

// ==================== Fuel Efficiency Report Functions ====================
/// @brief Adds a new fuel efficiency record
void add_fuel_record();
/// @brief Generates a fuel efficiency report
void generate_fuel_efficiency_report();
/// @brief Saves fuel records to database
void save_fuel_records_to_file();
/// @brief Loads fuel records from database
void load_fuel_records_from_file();

// ==================== Diagnostic Report Functions ====================
/// @brief Adds a diagnostic component for the car
void add_diagnostic_for_the_car();
/// @brief Scans car performance and searches for error patterns
void scan_performance_to_car();
/// @brief Displays all diagnostic errors
void show_error_the_car();
/// @brief Clears all diagnostic logs
void clear_log_the_car();
/// @brief Saves diagnostic data to database
void save_diagnostic_data();
/// @brief Loads diagnostic data from database
void load_diagnostic_data();

// ==================== Component Status Functions ====================
/// @brief Adds a new component status
void add_component_status();
/// @brief Deletes a component status
void delete_component_status();
/// @brief Updates a component status
void update_component_status();
/// @brief Displays all component statuses
void view_component_status();
/// @brief Saves component statuses to database
void save_components_to_file();
/// @brief Loads component statuses from database
void load_components_from_file();

// ==================== Main Menu and Authentication Menus ====================
/// @brief Displays and handles the main menu
void main_menu();
/// @brief Displays and handles the user authentication menu
void user_authentication_menu();
/// @brief Displays and handles the service history menu
void service_history_menu();
/// @brief Displays and handles the maintenance reminders menu
void maintenance_reminders_menu();
/// @brief Displays and handles the expense logging menu
void expense_logging_menu();
/// @brief Displays and handles the fuel efficiency menu
void fuel_efficiency_menu();
/// @brief Displays and handles the diagnostic tools menu
void diagnostic_tools_menu();
/// @brief Displays and handles the component status menu
void component_status_menu();
/// @brief Displays and handles the transmission security menu
void transmission_security_menu();

// Device Security and Transmission Functions

/// @brief Initialize and validate device security before application start
bool init_device_security();

/// @brief Create secure transmission session
bool create_transmission_session();

/// @brief Validate current transmission session
bool validate_current_session();

/// @brief Encrypt data for secure transmission
bool secure_transmit_data(const char *data);

/// @brief Decrypt received transmission data
bool secure_receive_data(const char *encrypted_data, char *output_data, size_t output_size);

/// @brief Sign data using RSA digital signature (Requirement 3.2.1)
bool sign_transmission_data(const uint8_t *data, size_t data_len, DigitalSignature *signature);

/// @brief Verify RSA digital signature
bool verify_transmission_signature(const uint8_t *data, size_t data_len, const DigitalSignature *signature);

/// @brief Establish a secure TLS connection (Requirement 12.1.1)
bool establish_tls_connection(const char *hostname, uint16_t port);

/// @brief Add a certificate pin for a hostname (Requirement 12.2.1)
bool add_certificate_pin(const char *hostname, const uint8_t *fingerprint);

/// @brief Cleanup device security resources
void cleanup_device_security();

// ==================== Test Isolation Functions ====================
// These functions are used to reset global state for test isolation

/// @brief Securely clears user authentication global state
void secure_clear_user_table();

/// @brief Securely clears reminders global state
void secure_clear_reminders();

/// @brief Securely clears service history global state
void secure_clear_services();

/// @brief Securely clears fuel records global state
void secure_clear_fuel_records();

/// @brief Securely clears expenses global state
void secure_clear_expenses();

/// @brief Securely clears diagnostics global state
void secure_clear_diagnostics();

/// @brief Securely clears component status global state
void secure_clear_components();

/// @brief Master function to reset ALL carmaintenance global state
/// This function calls all module-specific clear functions
void reset_all_carmaintenance_state();

#endif // CARMAINTENANCE_H
