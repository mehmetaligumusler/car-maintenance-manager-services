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
  memset(&newReminder, 0, sizeof(Reminder));
  printf("Enter reminder description: ");
  scanf(" %49[^\n]", newReminder.description);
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
      memset(description, 0, sizeof(description));
      int priority;
      printf("Enter new description: ");
      scanf(" %49[^\n]", description);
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

// ==================== Input/Output Pattern Functions ====================

/**
 * @brief Adds a reminder using input struct (fully testable)
 *
 * @param input Pointer to ReminderInput structure
 * @return ReminderResult with status, reminder_id, and error_msg
 */
ReminderResult add_reminder_from_input(const ReminderInput *input)
{
  ReminderResult result = {REMINDER_FAILED, -1, ""};

  // NULL input check
  if (input == NULL)
  {
    result.status = REMINDER_INVALID_INPUT;
    snprintf(result.error_msg, sizeof(result.error_msg), "Input is NULL");
    return result;
  }

  // Validate description
  if (input->description == NULL)
  {
    result.status = REMINDER_INVALID_INPUT;
    snprintf(result.error_msg, sizeof(result.error_msg), "Description is NULL");
    return result;
  }

  if (strlen(input->description) == 0)
  {
    result.status = REMINDER_INVALID_INPUT;
    snprintf(result.error_msg, sizeof(result.error_msg), "Description is empty");
    return result;
  }

  if (strlen(input->description) >= 50)
  {
    result.status = REMINDER_INVALID_INPUT;
    snprintf(result.error_msg, sizeof(result.error_msg), "Description too long (max 49 chars)");
    return result;
  }

  // Validate priority
  if (input->priority < 0)
  {
    result.status = REMINDER_INVALID_INPUT;
    snprintf(result.error_msg, sizeof(result.error_msg), "Priority cannot be negative");
    return result;
  }

  // Check capacity
  if (reminderCount >= MAX_REMINDERS)
  {
    result.status = REMINDER_FULL;
    snprintf(result.error_msg, sizeof(result.error_msg), "Reminder list is full (max %d)", MAX_REMINDERS);
    return result;
  }

  // Add to database
  int id = db_add_reminder(input->description, input->priority);

  if (id < 0)
  {
    result.status = REMINDER_DB_ERROR;
    snprintf(result.error_msg, sizeof(result.error_msg), "Database error when adding reminder");
    return result;
  }

  // Add to memory
  Reminder newReminder;
  newReminder.id = id;
  strncpy(newReminder.description, input->description, sizeof(newReminder.description) - 1);
  newReminder.description[sizeof(newReminder.description) - 1] = '\0';
  newReminder.priority = input->priority;
  reminders[reminderCount++] = newReminder;
  result.status = REMINDER_SUCCESS;
  result.reminder_id = id;
  result.error_msg[0] = '\0';
  SECURE_LOG("Reminder added via input struct: '%s', priority %d (ID: %d)\n",
             input->description, input->priority, id);
  return result;
}

/**
 * @brief Edits a reminder using input struct (fully testable)
 *
 * @param input Pointer to ReminderEditInput structure
 * @return ReminderResult with status and error_msg
 */
ReminderResult edit_reminder_from_input(const ReminderEditInput *input)
{
  ReminderResult result = {REMINDER_FAILED, -1, ""};

  // NULL input check
  if (input == NULL)
  {
    result.status = REMINDER_INVALID_INPUT;
    snprintf(result.error_msg, sizeof(result.error_msg), "Input is NULL");
    return result;
  }

  // Validate ID
  if (input->id <= 0)
  {
    result.status = REMINDER_INVALID_INPUT;
    snprintf(result.error_msg, sizeof(result.error_msg), "Invalid reminder ID");
    return result;
  }

  // Validate description
  if (input->new_description == NULL)
  {
    result.status = REMINDER_INVALID_INPUT;
    snprintf(result.error_msg, sizeof(result.error_msg), "New description is NULL");
    return result;
  }

  if (strlen(input->new_description) == 0)
  {
    result.status = REMINDER_INVALID_INPUT;
    snprintf(result.error_msg, sizeof(result.error_msg), "New description is empty");
    return result;
  }

  if (strlen(input->new_description) >= 50)
  {
    result.status = REMINDER_INVALID_INPUT;
    snprintf(result.error_msg, sizeof(result.error_msg), "New description too long (max 49 chars)");
    return result;
  }

  // Validate priority
  if (input->new_priority < 0)
  {
    result.status = REMINDER_INVALID_INPUT;
    snprintf(result.error_msg, sizeof(result.error_msg), "Priority cannot be negative");
    return result;
  }

  // Find in memory
  int foundIndex = -1;

  for (int i = 0; i < reminderCount; i++)
  {
    if (reminders[i].id == input->id)
    {
      foundIndex = i;
      break;
    }
  }

  if (foundIndex < 0)
  {
    result.status = REMINDER_NOT_FOUND;
    snprintf(result.error_msg, sizeof(result.error_msg), "Reminder with ID %d not found", input->id);
    return result;
  }

  // Update in database
  if (!db_update_reminder(input->id, input->new_description, input->new_priority))
  {
    result.status = REMINDER_DB_ERROR;
    snprintf(result.error_msg, sizeof(result.error_msg), "Database error when updating reminder");
    return result;
  }

  // Update in memory
  strncpy(reminders[foundIndex].description, input->new_description, sizeof(reminders[foundIndex].description) - 1);
  reminders[foundIndex].description[sizeof(reminders[foundIndex].description) - 1] = '\0';
  reminders[foundIndex].priority = input->new_priority;
  result.status = REMINDER_SUCCESS;
  result.reminder_id = input->id;
  result.error_msg[0] = '\0';
  SECURE_LOG("Reminder %d edited via input struct: '%s', priority %d\n",
             input->id, input->new_description, input->new_priority);
  return result;
}

/**
 * @brief Deletes a reminder using input struct (fully testable)
 *
 * @param input Pointer to ReminderDeleteInput structure
 * @return ReminderResult with status and error_msg
 */
ReminderResult delete_reminder_from_input(const ReminderDeleteInput *input)
{
  ReminderResult result = {REMINDER_FAILED, -1, ""};

  // NULL input check
  if (input == NULL)
  {
    result.status = REMINDER_INVALID_INPUT;
    snprintf(result.error_msg, sizeof(result.error_msg), "Input is NULL");
    return result;
  }

  // Validate ID
  if (input->id <= 0)
  {
    result.status = REMINDER_INVALID_INPUT;
    snprintf(result.error_msg, sizeof(result.error_msg), "Invalid reminder ID");
    return result;
  }

  // First check if reminder exists in memory
  int foundIndex = -1;

  for (int i = 0; i < reminderCount; i++)
  {
    if (reminders[i].id == input->id)
    {
      foundIndex = i;
      break;
    }
  }

  if (foundIndex < 0)
  {
    result.status = REMINDER_NOT_FOUND;
    snprintf(result.error_msg, sizeof(result.error_msg), "Reminder with ID %d not found", input->id);
    return result;
  }

  // Delete from database
  if (!db_delete_reminder(input->id))
  {
    result.status = REMINDER_DB_ERROR;
    snprintf(result.error_msg, sizeof(result.error_msg), "Database error when deleting reminder");
    return result;
  }

  // Remove from memory
  // Shift elements
  for (int j = foundIndex; j < reminderCount - 1; j++)
  {
    reminders[j] = reminders[j + 1];
  }

  reminderCount--;
  secure_memzero(&reminders[reminderCount], sizeof(Reminder));
  result.status = REMINDER_SUCCESS;
  result.reminder_id = input->id;
  result.error_msg[0] = '\0';
  SECURE_LOG("Reminder %d deleted via input struct\n", input->id);
  return result;
}

/**
 * @brief Gets the count of reminders (testable)
 *
 * @return Number of reminders in memory
 */
int get_reminder_count()
{
  return reminderCount;
}

/**
 * @brief Gets a reminder by index (testable)
 *
 * @param index The index in the reminders array
 * @param out_id Output for reminder ID
 * @param out_description Output buffer for description
 * @param desc_size Size of description buffer
 * @param out_priority Output for priority
 * @return REMINDER_SUCCESS if found, REMINDER_NOT_FOUND otherwise
 */
int get_reminder_by_index(int index, int *out_id, char *out_description, size_t desc_size, int *out_priority)
{
  if (index < 0 || index >= reminderCount)
  {
    return REMINDER_NOT_FOUND;
  }

  if (out_id != NULL)
  {
    *out_id = reminders[index].id;
  }

  if (out_description != NULL && desc_size > 0)
  {
    strncpy(out_description, reminders[index].description, desc_size - 1);
    out_description[desc_size - 1] = '\0';
  }

  if (out_priority != NULL)
  {
    *out_priority = reminders[index].priority;
  }

  return REMINDER_SUCCESS;
}
