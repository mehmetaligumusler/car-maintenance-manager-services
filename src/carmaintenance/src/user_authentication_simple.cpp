/**
 * @file user_authentication_simple.cpp
 * @brief Simplified user authentication with SQLite (no complex algorithms)
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "carmaintenance_simple.h"

/**
 * @brief Register a new user in the database
 * @param username The username
 * @param password The password
 * @return true if successful, false otherwise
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
 * @brief Login function
 */
void login() {
    char username[MAX_USERNAME_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
    
    printf("\n=== User Login ===\n");
    printf("Username: ");
    scanf("%49s", username);
    printf("Password: ");
    scanf("%49s", password);
    
    if (authenticate_user_db(username, password)) {
        currentUserID = get_user_id(username);
        printf("\nLogin successful! Welcome, %s!\n", username);
    } else {
        printf("\nInvalid username or password.\n");
        currentUserID = -1;
    }
}

/**
 * @brief Register a new user
 */
void register_user() {
    char username[MAX_USERNAME_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
    
    printf("\n=== User Registration ===\n");
    printf("Username: ");
    scanf("%49s", username);
    printf("Password: ");
    scanf("%49s", password);
    
    if (register_user_db(username, password)) {
        printf("\nRegistration successful! You can now login.\n");
    } else {
        printf("\nRegistration failed. Username might already exist.\n");
    }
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
