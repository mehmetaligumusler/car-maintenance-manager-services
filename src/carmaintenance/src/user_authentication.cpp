/**
 * @file user_authentication.cpp
 * @brief User authentication functionality for the Car Maintenance Application
 *
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "carmaintenance.h"
#include "database.h"

// Global user table
User userTable[TABLE_SIZE];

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
 * @brief Adds a new user to the hash table.
 * @param username The username of the new user.
 * @param password The password of the new user.
 * @return True if the user was added successfully, false if the username already exists.
 */
bool addUser(const char *username, const char *password) {
  // Add to database first
  if (!db_add_user(username, password)) {
    return false; // User already exists or error occurred
  }

  // Also add to hash table
  int index = hashFunction1(username);
  int step = hashFunction2(username);

  for (int i = 0; i < TABLE_SIZE; i++) {
    int newIndex = (index + i * step) % TABLE_SIZE;

    if (!userTable[newIndex].isOccupied) {
      strcpy(userTable[newIndex].username, username);
      strcpy(userTable[newIndex].password, password);
      userTable[newIndex].isOccupied = true;
      return true;
    }
  }

  return false; // Table is full
}

/**
 * @brief Authenticates a user by username and password.
 * @param username The username of the user.
 * @param password The password of the user.
 * @return True if authentication succeeds, false otherwise.
 */
bool authenticateUser(const char *username, const char *password) {
  // Authenticate directly from database
  return db_authenticate_user(username, password);
}

/**
 * @brief Prompts for login credentials and attempts to authenticate the user.
 */
void login() {
  char username[30], password[30];
  printf("Username: ");
  scanf("%29s", username);
  printf("Password: ");
  scanf("%29s", password);

  if (authenticateUser(username, password)) {
    printf("Login successful.\n");
  } else {
    printf("Invalid credentials.\n");
  }
}

/**
 * @brief Prompts for new user credentials and registers the user.
 */
void register_user() {
  char username[30], password[30];
  printf("Username: ");
  scanf("%29s", username);
  printf("Password: ");
  scanf("%29s", password);

  if (addUser(username, password)) {
    printf("User registered successfully.\n");
  } else {
    printf("User registration failed.\n");
  }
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
