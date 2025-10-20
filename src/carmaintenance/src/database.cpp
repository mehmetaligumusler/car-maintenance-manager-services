/**
 * @file database.cpp
 * @brief SQLite database initialization and helper functions
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "carmaintenance_simple.h"

sqlite3 *db = NULL;

/**
 * @brief Initialize SQLite database and create tables
 * @return true if successful, false otherwise
 */
bool init_database() {
    int rc = sqlite3_open("carmaintenance.db", &db);
    
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Cannot open database: %s\n", sqlite3_errmsg(db));
        return false;
    }
    
    // Create Users table
    const char *create_users_table = 
        "CREATE TABLE IF NOT EXISTS users ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "username TEXT UNIQUE NOT NULL,"
        "password TEXT NOT NULL,"
        "created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP"
        ");";
    
    // Create Services table
    const char *create_services_table = 
        "CREATE TABLE IF NOT EXISTS services ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "user_id INTEGER,"
        "service_type TEXT,"
        "description TEXT,"
        "cost REAL,"
        "date TEXT,"
        "mileage INTEGER,"
        "FOREIGN KEY(user_id) REFERENCES users(id)"
        ");";
    
    // Create Reminders table
    const char *create_reminders_table = 
        "CREATE TABLE IF NOT EXISTS reminders ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "user_id INTEGER,"
        "title TEXT,"
        "description TEXT,"
        "due_date TEXT,"
        "due_mileage INTEGER,"
        "is_completed INTEGER DEFAULT 0,"
        "FOREIGN KEY(user_id) REFERENCES users(id)"
        ");";
    
    // Create Expenses table
    const char *create_expenses_table = 
        "CREATE TABLE IF NOT EXISTS expenses ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "user_id INTEGER,"
        "category TEXT,"
        "amount REAL,"
        "description TEXT,"
        "date TEXT,"
        "FOREIGN KEY(user_id) REFERENCES users(id)"
        ");";
    
    // Create Fuel Records table
    const char *create_fuel_table = 
        "CREATE TABLE IF NOT EXISTS fuel_records ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "user_id INTEGER,"
        "date TEXT,"
        "mileage INTEGER,"
        "liters REAL,"
        "cost REAL,"
        "FOREIGN KEY(user_id) REFERENCES users(id)"
        ");";
    
    // Create Diagnostics table
    const char *create_diagnostics_table = 
        "CREATE TABLE IF NOT EXISTS diagnostics ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "user_id INTEGER,"
        "date TEXT,"
        "diagnostic_type TEXT,"
        "error_code TEXT,"
        "description TEXT,"
        "is_resolved INTEGER DEFAULT 0,"
        "FOREIGN KEY(user_id) REFERENCES users(id)"
        ");";
    
    // Create Components table
    const char *create_components_table = 
        "CREATE TABLE IF NOT EXISTS components ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "user_id INTEGER,"
        "component_name TEXT,"
        "status TEXT,"
        "last_checked TEXT,"
        "FOREIGN KEY(user_id) REFERENCES users(id)"
        ");";
    
    char *err_msg = NULL;
    
    // Execute all CREATE TABLE statements
    const char *tables[] = {
        create_users_table,
        create_services_table,
        create_reminders_table,
        create_expenses_table,
        create_fuel_table,
        create_diagnostics_table,
        create_components_table
    };
    
    for (int i = 0; i < 7; i++) {
        rc = sqlite3_exec(db, tables[i], NULL, NULL, &err_msg);
        if (rc != SQLITE_OK) {
            fprintf(stderr, "SQL error: %s\n", err_msg);
            sqlite3_free(err_msg);
            return false;
        }
    }
    
    printf("Database initialized successfully.\n");
    return true;
}

/**
 * @brief Close the database connection
 */
void close_database() {
    if (db) {
        sqlite3_close(db);
        db = NULL;
    }
}
