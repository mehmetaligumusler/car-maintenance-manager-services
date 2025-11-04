/**
 * @file database.h
 * @brief Header file for SQLite database management
 *
 * This file contains all database operation functions.
 */

#ifndef DATABASE_H
#define DATABASE_H

#include <sqlite3.h>
#include <stdbool.h>
#include <cstddef>
#include <cstdlib>

/**
 * @brief Initializes database connection and creates tables
 * @param dbFilePath Database file path (uses default if NULL)
 * @return True if successful, false otherwise
 */
bool init_database(const char* dbFilePath = nullptr);

/**
 * @brief Closes database connection
 */
void close_database();

/**
 * @brief Returns active database connection
 * @return sqlite3 database pointer
 */
sqlite3* get_database();

// User Authentication Database Functions
/**
 * @brief Creates users table
 * @return True if successful, false otherwise
 */
bool create_users_table();

/**
 * @brief Adds a user
 * @param username Username
 * @param password_hash Pre-hashed password
 * @return True if successful, false otherwise
 */
/**
 * @brief Adds a user to the database with encrypted password storage
 * @param username Username of the user
 * @param password Plain password of the user (will be encrypted)
 * @return True if successful, false otherwise
 */
bool db_add_user(const char* username, const char* password);

/**
 * @brief Retrieves encrypted password hash for a user
 * @param username Username to look up
 * @param password_hash Output buffer for decrypted password hash
 * @param hash_size Size of output buffer
 * @return True if successful and user found
 */
bool db_get_user_password_hash(const char* username, char* password_hash, size_t hash_size);

/**
 * @brief Authenticates a user (deprecated)
 * @param username Username
 * @param password Password
 * @return True if authentication successful, false otherwise
 */
bool db_authenticate_user(const char* username, const char* password);

/**
 * @brief Loads all users
 * @param userTable User table
 * @param tableSize Table size
 */
void db_load_all_users(void* userTable, int tableSize);

// Component Status Database Functions
/**
 * @brief Creates components table
 * @return True if successful, false otherwise
 */
bool create_components_table();

/**
 * @brief Adds a component
 * @param name Component name
 * @param status Component status
 * @return ID of added component, -1 on error
 */
int db_add_component(const char* name, const char* status);

/**
 * @brief Updates component status
 * @param name Component name
 * @param status New status
 * @return True if successful, false otherwise
 */
bool db_update_component(const char* name, const char* status);

/**
 * @brief Deletes a component
 * @param name Component name
 * @return True if successful, false otherwise
 */
bool db_delete_component(const char* name);

/**
 * @brief Loads all components
 * @param components Component array
 * @param maxComponents Maximum number of components
 * @return Number of components loaded
 */
int db_load_components(void* components, int maxComponents);

// Service History Database Functions
/**
 * @brief Creates service history table
 * @return True if successful, false otherwise
 */
bool create_service_history_table();

/**
 * @brief Adds a service record
 * @param date Date
 * @param type Service type
 * @param provider Service provider
 * @param cost Cost
 * @return ID of added service, -1 on error
 */
int db_add_service(const char* date, const char* type, const char* provider, double cost);

/**
 * @brief Updates a service record
 * @param id Service ID
 * @param type New service type
 * @param provider New service provider
 * @param cost New cost
 * @return True if successful, false otherwise
 */
bool db_update_service(int id, const char* type, const char* provider, double cost);

/**
 * @brief Deletes a service record
 * @param id Service ID
 * @return True if successful, false otherwise
 */
bool db_delete_service(int id);

/**
 * @brief Loads all service records
 * @param services Service array
 * @param maxServices Maximum number of services
 * @return Number of services loaded
 */
int db_load_services(void* services, int maxServices);

// Maintenance Reminders Database Functions
/**
 * @brief Creates reminders table
 * @return True if successful, false otherwise
 */
bool create_reminders_table();

/**
 * @brief Adds a reminder
 * @param description Description
 * @param priority Priority
 * @return ID of added reminder, -1 on error
 */
int db_add_reminder(const char* description, int priority);

/**
 * @brief Updates a reminder
 * @param id Reminder ID
 * @param description New description
 * @param priority New priority
 * @return True if successful, false otherwise
 */
bool db_update_reminder(int id, const char* description, int priority);

/**
 * @brief Deletes a reminder
 * @param id Reminder ID
 * @return True if successful, false otherwise
 */
bool db_delete_reminder(int id);

/**
 * @brief Loads all reminders
 * @param reminders Reminder array
 * @param maxReminders Maximum number of reminders
 * @return Number of reminders loaded
 */
int db_load_reminders(void* reminders, int maxReminders);

// Fuel Efficiency Database Functions
/**
 * @brief Creates fuel records table
 * @return True if successful, false otherwise
 */
bool create_fuel_records_table();

/**
 * @brief Adds a fuel record
 * @param distance Distance (km)
 * @param fuel Fuel (liters)
 * @return ID of added record, -1 on error
 */
int db_add_fuel_record(double distance, double fuel);

/**
 * @brief Loads all fuel records
 * @param fuelRecords Fuel records array
 * @param maxRecords Maximum number of records
 * @return Number of records loaded
 */
int db_load_fuel_records(void* fuelRecords, int maxRecords);

// Expense Logging Database Functions
/**
 * @brief Creates expenses table
 * @return True if successful, false otherwise
 */
bool create_expenses_table();

/**
 * @brief Adds an expense record
 * @param category Category
 * @param date Date
 * @param amount Amount
 * @return ID of added expense, -1 on error
 */
int db_add_expense(const char* category, const char* date, double amount);

/**
 * @brief Loads all expense records
 * @param expenses Expense array
 * @param maxExpenses Maximum number of expenses
 * @return Number of expenses loaded
 */
int db_load_expenses(void* expenses, int maxExpenses);

// Diagnostic Tool Database Functions
/**
 * @brief Creates diagnostics table
 * @return True if successful, false otherwise
 */
bool create_diagnostics_table();

/**
 * @brief Creates diagnostic errors log table
 * @return True if successful, false otherwise
 */
bool create_diagnostic_errors_table();

/**
 * @brief Adds a diagnostic record
 * @param id Diagnostic ID
 * @param name Diagnostic name
 * @param enginePerformance Engine performance rating
 * @return True if successful, false otherwise
 */
bool db_add_diagnostic(int id, const char* name, int enginePerformance);

/**
 * @brief Adds a diagnostic error log
 * @param diagnosticId Diagnostic ID
 * @param errorLog Error log
 * @return True if successful, false otherwise
 */
bool db_add_diagnostic_error(int diagnosticId, const char* errorLog);

/**
 * @brief Loads all diagnostic records
 * @param diagnostics Diagnostic array
 * @param maxDiagnostics Maximum number of diagnostics
 * @return Number of diagnostics loaded
 */
int db_load_diagnostics(void* diagnostics, int maxDiagnostics);

/**
 * @brief Clears all diagnostic logs
 */
void db_clear_all_diagnostic_logs();

#endif // DATABASE_H

