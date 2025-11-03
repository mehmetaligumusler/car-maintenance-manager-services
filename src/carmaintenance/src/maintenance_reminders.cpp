/**
 * @file maintenance_reminders.cpp
 * @brief Maintenance reminder functions for the Car Maintenance System.
 *
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "carmaintenance.h"
#include "database.h"

#define MAX_REMINDERS 100  /**< Maximum number of reminders */

/**
 * @brief Structure for a maintenance reminder.
 */
typedef struct {
  int id;                /**< Unique identifier */
  char description[50];  /**< Description of the reminder */
  int priority;          /**< Priority level (e.g., based on mileage or date) */
} Reminder;

/** Array for reminders */
Reminder reminders[MAX_REMINDERS];
int reminderCount = 0;        /**< Current count of reminders */
int currentReminderID = 1;    /**< Starting unique identifier for reminders */

/**
 * @brief Saves all reminders to a binary file.
 */
void save_reminders_to_file();

/**
 * @brief Loads all reminders from a binary file.
 */
void load_reminders_from_file();

/**
 * @brief Adds a new reminder.
 */
void add_reminder() {
  if (reminderCount >= MAX_REMINDERS) {
    printf("Reminder list is full.\n");
    return;
  }

  Reminder newReminder;
  printf("Enter reminder description: ");
  scanf(" %[^\n]s", newReminder.description);
  printf("Enter reminder priority (e.g., mileage or date): ");
  scanf("%d", &newReminder.priority);
  
  // Add to database
  int id = db_add_reminder(newReminder.description, newReminder.priority);
  if (id < 0) {
    printf("Failed to add reminder to database.\n");
    return;
  }
  
  newReminder.id = id;
  reminders[reminderCount++] = newReminder;
  printf("Reminder added successfully.\n");
}

/**
 * @brief Displays all reminders.
 */
void view_reminders() {
  if (reminderCount == 0) {
    printf("No reminders available.\n");
    return;
  }

  printf("\n--- Maintenance Reminders ---\n");

  for (int i = 0; i < reminderCount; i++) {
    printf("ID: %d, Description: %s, Priority: %d\n", reminders[i].id, reminders[i].description, reminders[i].priority);
  }
}

/**
 * @brief Edits a reminder based on its ID.
 */
void edit_reminder() {
  int id;
  printf("Enter the ID of the reminder to edit: ");
  scanf("%d", &id);

  for (int i = 0; i < reminderCount; i++) {
    if (reminders[i].id == id) {
      char description[50];
      int priority;
      printf("Enter new description: ");
      scanf(" %[^\n]s", description);
      printf("Enter new priority: ");
      scanf("%d", &priority);
      
      // Update in database
      if (!db_update_reminder(id, description, priority)) {
        printf("Failed to update reminder in database.\n");
        return;
      }
      
      // Also update in memory
      strcpy(reminders[i].description, description);
      reminders[i].priority = priority;
      printf("Reminder updated successfully.\n");
      return;
    }
  }

  printf("Reminder not found.\n");
}

/**
 * @brief Deletes a reminder based on its ID.
 */
void delete_reminder() {
  int id;
  printf("Enter the ID of the reminder to delete: ");
  scanf("%d", &id);

  // Delete from database
  if (!db_delete_reminder(id)) {
    printf("Reminder not found or failed to delete.\n");
    return;
  }

  // Also delete from memory
  for (int i = 0; i < reminderCount; i++) {
    if (reminders[i].id == id) {
      // Shift all elements after this one to the left
      for (int j = i; j < reminderCount - 1; j++) {
        reminders[j] = reminders[j + 1];
      }

      reminderCount--;
      printf("Reminder deleted successfully.\n");
      return;
    }
  }
}

/**
 * @brief Saves all reminders to database (deprecated - no longer used).
 */
void save_reminders_to_file() {
  // No longer using binary files, SQLite saves automatically
  // This function kept for backward compatibility
}

/**
 * @brief Loads all reminders from database.
 */
void load_reminders_from_file() {
  // Load reminders from database
  reminderCount = db_load_reminders(reminders, MAX_REMINDERS);
  
  // Set currentReminderID to one more than the last ID
  if (reminderCount > 0) {
    int maxId = 0;
    for (int i = 0; i < reminderCount; i++) {
      if (reminders[i].id > maxId) {
        maxId = reminders[i].id;
      }
    }
    currentReminderID = maxId + 1;
  }
}
