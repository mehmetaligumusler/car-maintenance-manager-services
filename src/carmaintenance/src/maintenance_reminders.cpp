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

#define MAX_REMINDERS 100  /**< Maximum number of reminders */
#define REMINDERS_FILENAME "maintenance_reminders.bin"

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
  newReminder.id = currentReminderID++;
  printf("Enter reminder description: ");
  scanf(" %[^\n]s", newReminder.description);
  printf("Enter reminder priority (e.g., mileage or date): ");
  scanf("%d", &newReminder.priority);
  reminders[reminderCount++] = newReminder;
  printf("Reminder added successfully.\n");
  save_reminders_to_file();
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
      printf("Enter new description: ");
      scanf(" %[^\n]s", reminders[i].description);
      printf("Enter new priority: ");
      scanf("%d", &reminders[i].priority);
      printf("Reminder updated successfully.\n");
      save_reminders_to_file();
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

  for (int i = 0; i < reminderCount; i++) {
    if (reminders[i].id == id) {
      // Shift all elements after this one to the left
      for (int j = i; j < reminderCount - 1; j++) {
        reminders[j] = reminders[j + 1];
      }

      reminderCount--;
      printf("Reminder deleted successfully.\n");
      save_reminders_to_file();
      return;
    }
  }

  printf("Reminder not found.\n");
}

/**
 * @brief Saves all reminders to a binary file.
 */
void save_reminders_to_file() {
  FILE *file = fopen(REMINDERS_FILENAME, "wb");

  if (!file) {
    perror("Error opening file for writing");
    return;
  }

  fwrite(&reminderCount, sizeof(int), 1, file);
  fwrite(&currentReminderID, sizeof(int), 1, file);
  fwrite(reminders, sizeof(Reminder), reminderCount, file);
  fclose(file);
}

/**
 * @brief Loads all reminders from a binary file.
 */
void load_reminders_from_file() {
  FILE *file = fopen(REMINDERS_FILENAME, "rb");

  if (!file) {
    // File doesn't exist yet, that's okay
    return;
  }

  fread(&reminderCount, sizeof(int), 1, file);
  fread(&currentReminderID, sizeof(int), 1, file);
  fread(reminders, sizeof(Reminder), reminderCount, file);
  fclose(file);
}
