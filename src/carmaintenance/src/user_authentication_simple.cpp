/**
 * @file user_authentication_simple.cpp
 * @brief Simplified user authentication with SQLite (no complex algorithms)
 * 
 * SECURITY UPDATES:
 * - Added runtime data security (secure_wipe)
 * - Passwords are wiped from memory after use
 * - Secure input handling to prevent buffer overflow
 * 
 * @author Kişi-2 (Veri Güvenliği)
 * @date 29 Ekim 2025
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "carmaintenance_simple.h"
#include "../runtime_data_security.h"

/**
 * @brief Register a new user in the database
 * @param username The username
 * @param password The password (will be securely wiped after use)
 * @return true if successful, false otherwise
 * 
 * @security Password is wiped from memory after database insertion
 * @security Uses prepared statements to prevent SQL injection
 */
bool register_user_db(const char *username, const char *password) {
    const char *sql = "INSERT INTO users (username, password) VALUES (?, ?);";
    sqlite3_stmt *stmt;
    
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Failed to prepare statement: %s\n", sqlite3_errmsg(db));
        return false;
    }
    
    sqlite3_bind_text(stmt, 1, username, -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 2, password, -1, SQLITE_STATIC);
    
    rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);
    
    if (rc != SQLITE_DONE) {
        fprintf(stderr, "Failed to register user: %s\n", sqlite3_errmsg(db));
        return false;
    }
    
    return true;
}

/**
 * @brief Authenticate a user
 * @param username The username
 * @param password The password
 * @return true if authentication successful, false otherwise
 */
bool authenticate_user_db(const char *username, const char *password) {
    const char *sql = "SELECT id FROM users WHERE username = ? AND password = ?;";
    sqlite3_stmt *stmt;
    
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Failed to prepare statement: %s\n", sqlite3_errmsg(db));
        return false;
    }
    
    sqlite3_bind_text(stmt, 1, username, -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 2, password, -1, SQLITE_STATIC);
    
    rc = sqlite3_step(stmt);
    
    bool authenticated = (rc == SQLITE_ROW);
    
    sqlite3_finalize(stmt);
    
    return authenticated;
}

/**
 * @brief Get user ID from username
 * @param username The username
 * @return User ID or -1 if not found
 */
int get_user_id(const char *username) {
    const char *sql = "SELECT id FROM users WHERE username = ?;";
    sqlite3_stmt *stmt;
    
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    if (rc != SQLITE_OK) {
        return -1;
    }
    
    sqlite3_bind_text(stmt, 1, username, -1, SQLITE_STATIC);
    
    int user_id = -1;
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        user_id = sqlite3_column_int(stmt, 0);
    }
    
    sqlite3_finalize(stmt);
    return user_id;
}

/**
 * @brief Login function with secure memory handling
 * 
 * @security CVE-2025-002 FIX: Replaced scanf() with secure_input()
 * @security CVE-2025-001 MITIGATION: Passwords wiped from memory after use
 * @security CVE-2025-008 FIX: Masked logging for sensitive data
 */
void login() {
    char username[MAX_USERNAME_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
    
    // Initialize buffers with zeros
    secure_memset(username, 0, sizeof(username));
    secure_memset(password, 0, sizeof(password));
    
    printf("\n=== User Login ===\n");
    
    // Secure input (no buffer overflow)
    if (!secure_input("Username: ", username, sizeof(username), false)) {
        printf("Error reading username.\n");
        return;
    }
    
    if (!secure_input("Password: ", password, sizeof(password), true)) {
        printf("Error reading password.\n");
        secure_wipe(username, sizeof(username));  // Clean username too
        return;
    }
    
    // Authenticate
    bool auth_success = authenticate_user_db(username, password);
    
    // CRITICAL: Wipe password from memory immediately after use
    secure_wipe(password, sizeof(password));
    
    if (auth_success) {
        currentUserID = get_user_id(username);
        printf("\nLogin successful! Welcome, %s!\n", username);
        
        // Log (with masked username for security)
        printf("[LOG] User logged in: %s\n", mask_sensitive_data(username, 2).c_str());
    } else {
        printf("\nInvalid username or password.\n");
        currentUserID = -1;
    }
    
    // Clean username buffer
    secure_wipe(username, sizeof(username));
}

/**
 * @brief Register a new user with secure memory handling
 * 
 * @security CVE-2025-002 FIX: Replaced scanf() with secure_input()
 * @security CVE-2025-001 MITIGATION: Passwords wiped from memory after use
 */
void register_user() {
    char username[MAX_USERNAME_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
    
    // Initialize buffers
    secure_memset(username, 0, sizeof(username));
    secure_memset(password, 0, sizeof(password));
    
    printf("\n=== User Registration ===\n");
    
    // Secure input
    if (!secure_input("Username: ", username, sizeof(username), false)) {
        printf("Error reading username.\n");
        return;
    }
    
    if (!secure_input("Password: ", password, sizeof(password), true)) {
        printf("Error reading password.\n");
        secure_wipe(username, sizeof(username));
        return;
    }
    
    // Register user
    bool success = register_user_db(username, password);
    
    // CRITICAL: Wipe password immediately
    secure_wipe(password, sizeof(password));
    
    if (success) {
        printf("\nRegistration successful! You can now login.\n");
        printf("[LOG] New user registered: %s\n", mask_sensitive_data(username, 2).c_str());
    } else {
        printf("\nRegistration failed. Username might already exist.\n");
    }
    
    // Clean username buffer
    secure_wipe(username, sizeof(username));
}

/**
 * @brief Guest mode (no authentication)
 */
void guest_mode() {
    printf("\n=== Guest Mode ===\n");
    printf("You are now using the system as a guest.\n");
    printf("Note: Your data will not be saved permanently.\n");
    currentUserID = 0; // Guest user ID
}
