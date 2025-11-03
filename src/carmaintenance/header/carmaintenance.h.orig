/**
 * @file carmaintenanceapp.h
 * @brief Car Maintenance header file
 *
 */

#ifndef CARMAINTENANCE_H
#define CARMAINTENANCE_H

#include <stdbool.h>
#define TABLE_SIZE 100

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
  int id; /**< ID of the component */
  char name[50]; /**< Name of the component */
  char status[20]; /**< Status of the component */
} ComponentStatus;

// User data management functions
void save_users_to_file();
void load_users_from_file();

// Service history functions
void log_service();
void view_service_history();
void edit_service_entry();
void delete_service_entry();
void save_service_history();
void load_service_history();

// Maintenance reminders functions
void add_reminder();
void view_reminders();
void edit_reminder();
void delete_reminder();
void save_reminders_to_file();
void load_reminders_from_file();

// Expense logging functions
void log_expense();
void view_expenses();
void generate_expense_report();
void save_expenses_to_file();
void load_expenses_from_file();

// Fuel efficiency report functions
void add_fuel_record();
void generate_fuel_efficiency_report();

// Diagnostic report functions
void add_diagnostic_for_the_car();
void scan_performance_to_car();
void show_error_the_car();
void clear_log_the_car();
void save_diagnostic_data();
void load_diagnostic_data();

// Component status functions
void add_component_status();
void delete_component_status();
void update_component_status();
void view_component_status();
void save_components_to_file();
void load_components_from_file();

// Main menu and authentication menus
void main_menu();
void user_authentication_menu();
void service_history_menu();
void maintenance_reminders_menu();
void expense_logging_menu();
void fuel_efficiency_menu();
void diagnostic_tools_menu();
void component_status_menu();

#endif // CARMAINTENANCE_H
