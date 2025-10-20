/**
 * @file carmaintenance_simple.h
 * @brief Simplified Car Maintenance header file with SQLite
 */

#ifndef CARMAINTENANCE_SIMPLE_H
#define CARMAINTENANCE_SIMPLE_H

#include <sqlite3.h>
#include <stdbool.h>

// Constants
#define MAX_STRING_LENGTH 256
#define MAX_USERNAME_LENGTH 50
#define MAX_PASSWORD_LENGTH 50

// Global variables
extern int currentUserID;
extern sqlite3 *db;

// Database functions
bool init_database();
void close_database();

// User Authentication functions
bool register_user_db(const char *username, const char *password);
bool authenticate_user_db(const char *username, const char *password);
int get_user_id(const char *username);
void login();
void register_user();
void guest_mode();

// Service History functions
void log_service();
void view_service_history();
void edit_service_entry();
void delete_service_entry();

// Maintenance Reminders functions
void add_reminder();
void view_reminders();
void edit_reminder();
void delete_reminder();

// Expense Logging functions
void log_expense();
void view_expenses();
void generate_expense_report();

// Fuel Efficiency functions
void add_fuel_record();
void generate_fuel_efficiency_report();

// Diagnostic Tools functions
void add_diagnostic_for_the_car();
void scan_performance_to_car();
void show_error_the_car();
void clear_log_the_car();

// Component Status functions
void add_component_status();
void delete_component_status();
void update_component_status();
void view_component_status();

// Menu functions
void main_menu();
void user_authentication_menu();
void service_history_menu();
void maintenance_reminders_menu();
void expense_logging_menu();
void fuel_efficiency_menu();
void diagnostic_tools_menu();
void component_status_menu();

// Utility functions
void clear_screen();
void pause_screen();
void print_centered_frame(const char *title);
void print_centered_option(const char *option);

#endif // CARMAINTENANCE_SIMPLE_H
