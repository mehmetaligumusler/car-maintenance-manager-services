/**
 * @file maintenance_reminders.cpp
 * @brief Maintenance reminder functions for the Car Maintenance System.
 *
 * Security Features:
 * - Code obfuscation (OBFUSCATED_FUNCTION_ENTRY/EXIT, OBFUSCATED_IF/LOOP)
 * - Secure logging (SECURE_LOG)
 * - RASP integration for runtime protection
 * - Secure memory operations
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "carmaintenance.h"
#include "database.h"
#include "codeObfuscation.h"
#include "rasp.h"
#include "secureMemory.h"

#define MAX_REMINDERS 100 /**< Maximum number of reminders */

/**
 * @brief Structure for a maintenance reminder.
 */
typedef struct
{
  int id;               /**< Unique identifier */
  char description[50]; /**< Description of the reminder */
  int priority;         /**< Priority level (e.g., based on mileage or date) */
} Reminder;

/** Array for reminders */
Reminder reminders[MAX_REMINDERS];
int reminderCount = 0;     /**< Current count of reminders */
int currentReminderID = 1; /**< Starting unique identifier for reminders */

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
 *
 * Security: RASP check, obfuscated control flow
 */
void add_reminder()
{
  OBFUSCATED_FUNCTION_ENTRY();

  // RASP: Security check before adding reminder
  OBFUSCATED_IF(rasp_is_active())
  {
    RaspStatus security_status = rasp_perform_security_check();
    OBFUSCATED_IF(security_status != RASP_STATUS_OK)
    {
      SECURE_LOG_ERROR("Security check failed during reminder add\n");
      rasp_respond_to_tamper(RASP_THREAT_LOW);
    }
  }

  OBFUSCATED_IF(reminderCount >= MAX_REMINDERS)
  {
    printf("Reminder list is full.\n");
    SECURE_LOG("Reminder list full (count: %d)\n", reminderCount);
    OBFUSCATED_FUNCTION_EXIT();
    return;
  }

  Reminder newReminder;
  printf("Enter reminder description: ");
  scanf(" %[^\n]s", newReminder.description);
  printf("Enter reminder priority (e.g., mileage or date): ");
  scanf("%d", &newReminder.priority);

  FAKE_COMPUTATION(reminderCount);

  // Add to database
  int id = db_add_reminder(newReminder.description, newReminder.priority);
  OBFUSCATED_IF(id < 0)
  {
    SECURE_LOG_ERROR("Failed to add reminder to database.\n");
    printf("Failed to add reminder to database.\n");
    OBFUSCATED_FUNCTION_EXIT();
    return;
  }

  newReminder.id = id;
  reminders[reminderCount++] = newReminder;
  SECURE_LOG("Reminder added: '%s', priority %d (ID: %d)\n",
             newReminder.description, newReminder.priority, id);
  printf("Reminder added successfully.\n");

  OBFUSCATED_FUNCTION_EXIT();
}

/**
 * @brief Displays all reminders.
 *
 * Security: Obfuscated loop for data display
 */
void view_reminders()
{
  OBFUSCATED_FUNCTION_ENTRY();

  OBFUSCATED_IF(reminderCount == 0)
  {
    printf("No reminders available.\n");
    OBFUSCATED_FUNCTION_EXIT();
    return;
  }

  printf("\n--- Maintenance Reminders ---\n");

  OBFUSCATED_LOOP(i, reminderCount)
  {
    printf("ID: %d, Description: %s, Priority: %d\n", reminders[i].id, reminders[i].description, reminders[i].priority);
    FAKE_COMPUTATION(i);
  }

  SECURE_LOG("Displayed %d reminders\n", reminderCount);
  OBFUSCATED_FUNCTION_EXIT();
}

/**
 * @brief Edits a reminder based on its ID.
 *
 * Security: RASP check, obfuscated comparisons
 */
void edit_reminder()
{
  OBFUSCATED_FUNCTION_ENTRY();

  // RASP: Verify code integrity before editing
  OBFUSCATED_IF(rasp_is_active())
  {
    RaspStatus integrity = rasp_verify_code_integrity();
    OBFUSCATED_IF(integrity != RASP_STATUS_OK)
    {
      SECURE_LOG_ERROR("Code integrity check failed during reminder edit\n");
      rasp_respond_to_tamper(RASP_THREAT_MEDIUM);
    }
  }

  int id;
  printf("Enter the ID of the reminder to edit: ");
  scanf("%d", &id);

  DUMMY_OPERATION(id);

  OBFUSCATED_LOOP(i, reminderCount)
  {
    OBFUSCATED_IF(reminders[i].id == id)
    {
      char description[50];
      int priority;
      printf("Enter new description: ");
      scanf(" %[^\n]s", description);
      printf("Enter new priority: ");
      scanf("%d", &priority);

      // Update in database
      OBFUSCATED_IF(!db_update_reminder(id, description, priority))
      {
        SECURE_LOG_ERROR("Failed to update reminder in database.\n");
        printf("Failed to update reminder in database.\n");
        OBFUSCATED_FUNCTION_EXIT();
        return;
      }

      // Also update in memory using obfuscated memcpy
      obfuscated_memcpy(reminders[i].description, description, strlen(description) + 1);
      reminders[i].priority = priority;
      SECURE_LOG("Reminder %d updated: '%s', priority %d\n", id, description, priority);
      printf("Reminder updated successfully.\n");
      OBFUSCATED_FUNCTION_EXIT();
      return;
    }
    FAKE_BRANCH(break);
  }

  printf("Reminder not found.\n");
  OBFUSCATED_FUNCTION_EXIT();
}

/**
 * @brief Deletes a reminder based on its ID.
 *
 * Security: RASP check, secure memory clearing
 */
void delete_reminder()
{
  OBFUSCATED_FUNCTION_ENTRY();

  // RASP: Check for debugger before deletion
  OBFUSCATED_IF(rasp_is_active())
  {
    OBFUSCATED_IF(rasp_detect_debugger())
    {
      SECURE_LOG_ERROR("Debugger detected during reminder delete\n");
      rasp_respond_to_tamper(RASP_THREAT_MEDIUM);
    }
  }

  int id;
  printf("Enter the ID of the reminder to delete: ");
  scanf("%d", &id);

  FAKE_COMPUTATION(id);

  // Delete from database
  OBFUSCATED_IF(!db_delete_reminder(id))
  {
    SECURE_LOG("Reminder %d not found or failed to delete.\n", id);
    printf("Reminder not found or failed to delete.\n");
    OBFUSCATED_FUNCTION_EXIT();
    return;
  }

  // Also delete from memory
  OBFUSCATED_LOOP(i, reminderCount)
  {
    OBFUSCATED_IF(reminders[i].id == id)
    {
      // Shift all elements after this one to the left
      for (int j = i; j < reminderCount - 1; j++)
      {
        reminders[j] = reminders[j + 1];
      }

      reminderCount--;

      // Securely clear the last element
      secure_memzero(&reminders[reminderCount], sizeof(Reminder));

      SECURE_LOG("Reminder %d deleted successfully.\n", id);
      printf("Reminder deleted successfully.\n");
      OBFUSCATED_FUNCTION_EXIT();
      return;
    }
    FAKE_BRANCH(break);
  }

  OBFUSCATED_FUNCTION_EXIT();
}

/**
 * @brief Saves all reminders to database (deprecated - no longer used).
 *
 * Security: Function kept for backward compatibility only
 */
void save_reminders_to_file()
{
  OBFUSCATED_FUNCTION_ENTRY();
  // No longer using binary files, SQLite saves automatically
  // This function kept for backward compatibility
  SECURE_LOG("save_reminders_to_file called (deprecated)\n");
  OBFUSCATED_FUNCTION_EXIT();
}

/**
 * @brief Loads all reminders from database.
 *
 * Security: RASP check before loading data
 */
void load_reminders_from_file()
{
  OBFUSCATED_FUNCTION_ENTRY();

  // RASP: Security check before loading reminder data
  OBFUSCATED_IF(rasp_is_active())
  {
    OBFUSCATED_IF(rasp_detect_emulator())
    {
      SECURE_LOG_ERROR("Emulator detected during reminder load\n");
      rasp_respond_to_tamper(RASP_THREAT_LOW);
    }
  }

  // Load reminders from database
  reminderCount = db_load_reminders(reminders, MAX_REMINDERS);

  SECURE_LOG("Loaded %d reminders from database\n", reminderCount);

  // Set currentReminderID to one more than the last ID
  OBFUSCATED_IF(reminderCount > 0)
  {
    int maxId = OBFUSCATE_CONST(0);
    OBFUSCATED_LOOP(i, reminderCount)
    {
      OBFUSCATED_IF(reminders[i].id > maxId)
      {
        maxId = reminders[i].id;
      }
      FAKE_COMPUTATION(maxId);
    }
    currentReminderID = MBA_ADD(maxId, 1);
  }

  OBFUSCATED_FUNCTION_EXIT();
}

/**
 * @brief Securely clears all reminders from memory for test isolation
 *
 * This function is used by tests to ensure clean state between test cases.
 * It zeros out the reminders array and resets counter.
 */
void secure_clear_reminders()
{
  secure_memzero(reminders, sizeof(reminders));
  reminderCount = 0;
  currentReminderID = 1;
}
