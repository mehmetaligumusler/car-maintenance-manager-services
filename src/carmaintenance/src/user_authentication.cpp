/**
 * @file user_authentication.cpp
 * @brief User authentication functionality for the Car Maintenance Application
 *
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "carmaintenance.h"

#define USER_DATA_FILENAME "user_data.bin" /**< File name for user data */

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
  int index = hashFunction1(username);
  int step = hashFunction2(username);

  // Check if the username already exists
  for (int i = 0; i < TABLE_SIZE; i++) {
    int checkIndex = (index + i * step) % TABLE_SIZE;

    if (userTable[checkIndex].isOccupied && strcmp(userTable[checkIndex].username, username) == 0) {
      return false; // Deny if username already exists
    }
  }

  // Add the new user if username does not exist
  for (int i = 0; i < TABLE_SIZE; i++) {
    int newIndex = (index + i * step) % TABLE_SIZE;

    if (!userTable[newIndex].isOccupied) {
      strcpy(userTable[newIndex].username, username);
      strcpy(userTable[newIndex].password, password);
      userTable[newIndex].isOccupied = true;
      save_users_to_file();  // Save to .huf file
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
  load_users_from_file(); // Load latest data from .huf file
  int index = hashFunction1(username);
  int step = hashFunction2(username);

  for (int i = 0; i < TABLE_SIZE; i++) {
    int newIndex = (index + i * step) % TABLE_SIZE;

    if (userTable[newIndex].isOccupied && strcmp(userTable[newIndex].username, username) == 0) {
      return strcmp(userTable[newIndex].password, password) == 0;
    }
  }

  return false; // User not found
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
 * @brief Saves users to a binary file.
 */
void save_users_to_file() {
  FILE *file = fopen(USER_DATA_FILENAME, "wb");

  if (!file) {
    perror("Failed to open file for writing");
    return;
  }

  // Save the entire user table
  fwrite(userTable, sizeof(User), TABLE_SIZE, file);
  fclose(file);
}

/**
 * @brief Loads users from a binary file.
 */
void load_users_from_file() {
  FILE *file = fopen(USER_DATA_FILENAME, "rb");

  if (!file) {
    // File doesn't exist yet, that's okay
    return;
  }

  // Load the entire user table
  fread(userTable, sizeof(User), TABLE_SIZE, file);
  fclose(file);
}
