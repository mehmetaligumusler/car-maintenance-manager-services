/**
 * @file service_history.cpp
 * @brief Service history logging and management functions.
 *
 * Security Features:
 * - RASP (Runtime Application Self-Protection) checks
 * - Code obfuscation with MBA and opaque predicates
 * - Secure memory handling
 * - Controlled logging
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

#define MAX_SERVICES 100 /**< Maximum number of service entries */

/**
 * @brief Structure for a service entry.
 */
typedef struct
{
  int id;            /**< Unique identifier */
  char date[15];     /**< Date of the service */
  char type[20];     /**< Type of service */
  char provider[20]; /**< Service provider */
  double cost;       /**< Cost of the service */
} ServiceEntry;

ServiceEntry serviceHistory[MAX_SERVICES]; /**< Array to store service entries */
int serviceCount = 0;                      /**< Current count of service entries */
int currentID = 1;                         /**< Starting unique ID for service entries */

/**
 * @brief Internal testable log service function with provided data.
 *
 * @param date Service date string
 * @param type Service type string
 * @param provider Service provider string
 * @param cost Service cost
 * @return SERVICE_SUCCESS on success, SERVICE_FULL if history is full,
 *         SERVICE_INVALID_INPUT for invalid data, SERVICE_DB_ERROR on database failure
 */
int log_service_with_data(const char *date, const char *type, const char *provider, double cost)
{
  OBFUSCATED_FUNCTION_ENTRY();

  // RASP: Security check before logging service
  OBFUSCATED_IF(rasp_is_active())
  {
    RaspStatus security_status = rasp_perform_security_check();
    OBFUSCATED_IF(security_status != RASP_STATUS_OK)
    {
      SECURE_LOG_ERROR("Security check failed during service log\n");
      rasp_respond_to_tamper(RASP_THREAT_LOW);
    }
  }

  // Check if service history is full
  OBFUSCATED_IF(serviceCount >= MAX_SERVICES)
  {
    SECURE_LOG("Service history full (count: %d)\n", serviceCount);
    OBFUSCATED_FUNCTION_EXIT();
    return SERVICE_FULL;
  }

  // Validate input parameters
  OBFUSCATED_IF(date == NULL || date[0] == '\0')
  {
    OBFUSCATED_FUNCTION_EXIT();
    return SERVICE_INVALID_INPUT;
  }

  OBFUSCATED_IF(type == NULL || type[0] == '\0')
  {
    OBFUSCATED_FUNCTION_EXIT();
    return SERVICE_INVALID_INPUT;
  }

  OBFUSCATED_IF(provider == NULL || provider[0] == '\0')
  {
    OBFUSCATED_FUNCTION_EXIT();
    return SERVICE_INVALID_INPUT;
  }

  ServiceEntry newEntry;
  secure_memzero(&newEntry, sizeof(newEntry));

  // Copy data safely with truncation
  strncpy(newEntry.date, date, sizeof(newEntry.date) - 1);
  newEntry.date[sizeof(newEntry.date) - 1] = '\0';

  strncpy(newEntry.type, type, sizeof(newEntry.type) - 1);
  newEntry.type[sizeof(newEntry.type) - 1] = '\0';

  strncpy(newEntry.provider, provider, sizeof(newEntry.provider) - 1);
  newEntry.provider[sizeof(newEntry.provider) - 1] = '\0';

  newEntry.cost = cost;

  FAKE_COMPUTATION(serviceCount);

  // Add to database
  int id = db_add_service(newEntry.date, newEntry.type, newEntry.provider, newEntry.cost);
  OBFUSCATED_IF(id < 0)
  {
    SECURE_LOG_ERROR("Failed to add service to database.\n");
    OBFUSCATED_FUNCTION_EXIT();
    return SERVICE_DB_ERROR;
  }

  newEntry.id = id;
  serviceHistory[serviceCount++] = newEntry;
  SECURE_LOG("Service logged: '%s', cost %.2f (ID: %d)\n", newEntry.type, newEntry.cost, id);

  OBFUSCATED_FUNCTION_EXIT();
  return SERVICE_SUCCESS;
}

/**
 * @brief Logs a new service entry.
 *
 * Security: RASP check, obfuscated control flow, secure memory
 */
void log_service()
{
  OBFUSCATED_FUNCTION_ENTRY();

  // RASP: Security check before logging service
  OBFUSCATED_IF(rasp_is_active())
  {
    RaspStatus security_status = rasp_perform_security_check();
    OBFUSCATED_IF(security_status != RASP_STATUS_OK)
    {
      SECURE_LOG_ERROR("Security check failed during service log\n");
      rasp_respond_to_tamper(RASP_THREAT_LOW);
    }
  }

  OBFUSCATED_IF(serviceCount >= MAX_SERVICES)
  {
    printf("Service history is full.\n");
    SECURE_LOG("Service history full (count: %d)\n", serviceCount);
    OBFUSCATED_FUNCTION_EXIT();
    return;
  }

  ServiceEntry newEntry;
  secure_memzero(&newEntry, sizeof(newEntry));

  char buffer[64];
  secure_memzero(buffer, sizeof(buffer));

  printf("Enter service date: ");
  OBFUSCATED_IF(!fgets(buffer, sizeof(buffer), stdin))
  {
    printf("Invalid service date.\n");
    OBFUSCATED_FUNCTION_EXIT();
    return;
  }
  buffer[strcspn(buffer, "\r\n")] = '\0';
  OBFUSCATED_IF(buffer[0] == '\0')
  {
    printf("Invalid service date.\n");
    OBFUSCATED_FUNCTION_EXIT();
    return;
  }
  obfuscated_memcpy(newEntry.date, buffer, strlen(buffer) + 1);
  newEntry.date[sizeof(newEntry.date) - 1] = '\0';

  FAKE_COMPUTATION(serviceCount);

  printf("Enter service type: ");
  OBFUSCATED_IF(!fgets(buffer, sizeof(buffer), stdin))
  {
    printf("Invalid service type.\n");
    OBFUSCATED_FUNCTION_EXIT();
    return;
  }
  buffer[strcspn(buffer, "\r\n")] = '\0';
  OBFUSCATED_IF(buffer[0] == '\0')
  {
    printf("Invalid service type.\n");
    OBFUSCATED_FUNCTION_EXIT();
    return;
  }
  obfuscated_memcpy(newEntry.type, buffer, strlen(buffer) + 1);
  newEntry.type[sizeof(newEntry.type) - 1] = '\0';

  printf("Enter service provider: ");
  OBFUSCATED_IF(!fgets(buffer, sizeof(buffer), stdin))
  {
    printf("Invalid service provider.\n");
    OBFUSCATED_FUNCTION_EXIT();
    return;
  }
  buffer[strcspn(buffer, "\r\n")] = '\0';
  OBFUSCATED_IF(buffer[0] == '\0')
  {
    printf("Invalid service provider.\n");
    OBFUSCATED_FUNCTION_EXIT();
    return;
  }
  obfuscated_memcpy(newEntry.provider, buffer, strlen(buffer) + 1);
  newEntry.provider[sizeof(newEntry.provider) - 1] = '\0';

  printf("Enter service cost: ");
  OBFUSCATED_IF(!fgets(buffer, sizeof(buffer), stdin))
  {
    printf("Invalid service cost.\n");
    OBFUSCATED_FUNCTION_EXIT();
    return;
  }
  buffer[strcspn(buffer, "\r\n")] = '\0';
  OBFUSCATED_IF(buffer[0] == '\0')
  {
    printf("Invalid service cost.\n");
    OBFUSCATED_FUNCTION_EXIT();
    return;
  }

  char *endPtr = NULL;
  newEntry.cost = strtod(buffer, &endPtr);
  OBFUSCATED_IF(endPtr == buffer || *endPtr != '\0')
  {
    printf("Invalid service cost.\n");
    OBFUSCATED_FUNCTION_EXIT();
    return;
  }

  // Secure clear buffer after use
  secure_memzero(buffer, sizeof(buffer));

  // Add to database
  int id = db_add_service(newEntry.date, newEntry.type, newEntry.provider, newEntry.cost);
  OBFUSCATED_IF(id < 0)
  {
    SECURE_LOG_ERROR("Failed to add service to database.\n");
    printf("Failed to add service to database.\n");
    OBFUSCATED_FUNCTION_EXIT();
    return;
  }

  newEntry.id = id;
  serviceHistory[serviceCount++] = newEntry;
  SECURE_LOG("Service logged: '%s', cost %.2f (ID: %d)\n", newEntry.type, newEntry.cost, id);
  printf("Service logged successfully.\n");

  OBFUSCATED_FUNCTION_EXIT();
}

/**
 * @brief Internal testable edit service function with provided data.
 *
 * @param id Service ID to edit
 * @param newType New service type
 * @param newProvider New service provider
 * @param newCost New service cost
 * @return SERVICE_SUCCESS on success, SERVICE_NOT_FOUND if ID not found,
 *         SERVICE_DB_ERROR on database failure
 */
int edit_service_with_data(int id, const char *newType, const char *newProvider, double newCost)
{
  OBFUSCATED_FUNCTION_ENTRY();

  // RASP: Verify code integrity before editing
  OBFUSCATED_IF(rasp_is_active())
  {
    RaspStatus integrity = rasp_verify_code_integrity();
    OBFUSCATED_IF(integrity != RASP_STATUS_OK)
    {
      SECURE_LOG_ERROR("Code integrity check failed during service edit\n");
      rasp_respond_to_tamper(RASP_THREAT_MEDIUM);
    }
  }

  // Validate input
  OBFUSCATED_IF(newType == NULL || newProvider == NULL)
  {
    OBFUSCATED_FUNCTION_EXIT();
    return SERVICE_INVALID_INPUT;
  }

  DUMMY_OPERATION(id);

  // Find service in memory
  OBFUSCATED_LOOP(i, serviceCount)
  {
    OBFUSCATED_IF(serviceHistory[i].id == id)
    {
      // Update in database first
      OBFUSCATED_IF(!db_update_service(id, newType, newProvider, newCost))
      {
        SECURE_LOG_ERROR("Failed to update service in database.\n");
        OBFUSCATED_FUNCTION_EXIT();
        return SERVICE_DB_ERROR;
      }

      // Update in memory
      strncpy(serviceHistory[i].type, newType, sizeof(serviceHistory[i].type) - 1);
      serviceHistory[i].type[sizeof(serviceHistory[i].type) - 1] = '\0';

      strncpy(serviceHistory[i].provider, newProvider, sizeof(serviceHistory[i].provider) - 1);
      serviceHistory[i].provider[sizeof(serviceHistory[i].provider) - 1] = '\0';

      serviceHistory[i].cost = newCost;

      SECURE_LOG("Service %d updated: type='%s', cost=%.2f\n", id, newType, newCost);
      OBFUSCATED_FUNCTION_EXIT();
      return SERVICE_SUCCESS;
    }
    FAKE_BRANCH(break);
  }

  OBFUSCATED_FUNCTION_EXIT();
  return SERVICE_NOT_FOUND;
}

/**
 * @brief Edits a service entry by ID.
 *
 * Security: RASP check, obfuscated search and update
 */
void edit_service_entry()
{
  OBFUSCATED_FUNCTION_ENTRY();

  // RASP: Verify code integrity before editing
  OBFUSCATED_IF(rasp_is_active())
  {
    RaspStatus integrity = rasp_verify_code_integrity();
    OBFUSCATED_IF(integrity != RASP_STATUS_OK)
    {
      SECURE_LOG_ERROR("Code integrity check failed during service edit\n");
      rasp_respond_to_tamper(RASP_THREAT_MEDIUM);
    }
  }

  int id;
  printf("Enter the ID of the service to edit: ");
  scanf("%d", &id);

  DUMMY_OPERATION(id);

  OBFUSCATED_LOOP(i, serviceCount)
  {
    OBFUSCATED_IF(serviceHistory[i].id == id)
    {
      char type[20], provider[20];
      double cost;
      printf("Enter new service type: ");
      scanf("%s", type);
      printf("Enter new service provider: ");
      scanf("%s", provider);
      printf("Enter new service cost: ");
      scanf("%lf", &cost);

      // Update in database
      OBFUSCATED_IF(!db_update_service(id, type, provider, cost))
      {
        SECURE_LOG_ERROR("Failed to update service in database.\n");
        printf("Failed to update service in database.\n");
        OBFUSCATED_FUNCTION_EXIT();
        return;
      }

      // Also update in memory using obfuscated memcpy
      obfuscated_memcpy(serviceHistory[i].type, type, strlen(type) + 1);
      obfuscated_memcpy(serviceHistory[i].provider, provider, strlen(provider) + 1);
      serviceHistory[i].cost = cost;
      SECURE_LOG("Service %d updated: type='%s', cost=%.2f\n", id, type, cost);
      printf("Service entry updated successfully.\n");
      OBFUSCATED_FUNCTION_EXIT();
      return;
    }
    FAKE_BRANCH(break);
  }

  printf("Service entry not found.\n");
  OBFUSCATED_FUNCTION_EXIT();
}

/**
 * @brief Internal testable delete service function.
 *
 * @param id Service ID to delete
 * @return SERVICE_SUCCESS on success, SERVICE_NOT_FOUND if ID not found,
 *         SERVICE_DB_ERROR on database failure
 */
int delete_service_by_id(int id)
{
  OBFUSCATED_FUNCTION_ENTRY();

  // RASP: Check for debugger before deletion
  OBFUSCATED_IF(rasp_is_active())
  {
    OBFUSCATED_IF(rasp_detect_debugger())
    {
      SECURE_LOG_ERROR("Debugger detected during service delete\n");
      rasp_respond_to_tamper(RASP_THREAT_MEDIUM);
    }
  }

  FAKE_COMPUTATION(id);

  // First check if ID exists in memory
  int found = 0;
  int foundIndex = -1;
  OBFUSCATED_LOOP(i, serviceCount)
  {
    OBFUSCATED_IF(serviceHistory[i].id == id)
    {
      found = 1;
      foundIndex = i;
      break;
    }
    FAKE_BRANCH(continue);
  }

  OBFUSCATED_IF(!found)
  {
    // Not found in memory
    SECURE_LOG("Service %d not found.\n", id);
    OBFUSCATED_FUNCTION_EXIT();
    return SERVICE_NOT_FOUND;
  }

  // Delete from database
  OBFUSCATED_IF(!db_delete_service(id))
  {
    SECURE_LOG("Database error deleting service %d.\n", id);
    OBFUSCATED_FUNCTION_EXIT();
    return SERVICE_DB_ERROR;
  }

  // Delete from memory - shift all elements after found index
  for (int j = foundIndex; j < serviceCount - 1; j++)
  {
    serviceHistory[j] = serviceHistory[j + 1];
  }

  serviceCount--;

  // Securely clear the last element
  secure_memzero(&serviceHistory[serviceCount], sizeof(ServiceEntry));

  SECURE_LOG("Service %d deleted successfully.\n", id);
  OBFUSCATED_FUNCTION_EXIT();
  return SERVICE_SUCCESS;
}

/**
 * @brief Deletes a service entry by ID.
 *
 * Security: RASP check, secure memory clearing
 */
void delete_service_entry()
{
  OBFUSCATED_FUNCTION_ENTRY();

  // RASP: Check for debugger before deletion
  OBFUSCATED_IF(rasp_is_active())
  {
    OBFUSCATED_IF(rasp_detect_debugger())
    {
      SECURE_LOG_ERROR("Debugger detected during service delete\n");
      rasp_respond_to_tamper(RASP_THREAT_MEDIUM);
    }
  }

  int id;
  printf("Enter the ID of the service to delete: ");
  scanf("%d", &id);

  FAKE_COMPUTATION(id);

  // Delete from database
  OBFUSCATED_IF(!db_delete_service(id))
  {
    SECURE_LOG("Service %d not found or failed to delete.\n", id);
    printf("Service entry not found or failed to delete.\n");
    OBFUSCATED_FUNCTION_EXIT();
    return;
  }

  // Also delete from memory
  OBFUSCATED_LOOP(i, serviceCount)
  {
    OBFUSCATED_IF(serviceHistory[i].id == id)
    {
      // Shift all elements after this one to the left
      for (int j = i; j < serviceCount - 1; j++)
      {
        serviceHistory[j] = serviceHistory[j + 1];
      }

      serviceCount--;

      // Securely clear the last element
      secure_memzero(&serviceHistory[serviceCount], sizeof(ServiceEntry));

      SECURE_LOG("Service %d deleted successfully.\n", id);
      printf("Service entry deleted successfully.\n");
      OBFUSCATED_FUNCTION_EXIT();
      return;
    }
    FAKE_BRANCH(break);
  }

  OBFUSCATED_FUNCTION_EXIT();
}

/**
 * @brief Displays the entire service history.
 *
 * Security: Obfuscated loop for data display
 */
void view_service_history()
{
  OBFUSCATED_FUNCTION_ENTRY();

  OBFUSCATED_IF(serviceCount == 0)
  {
    printf("No service history available.\n");
    OBFUSCATED_FUNCTION_EXIT();
    return;
  }

  printf("\n--- Service History ---\n");

  OBFUSCATED_LOOP(i, serviceCount)
  {
    printf("ID: %d, Date: %s, Type: %s, Provider: %s, Cost: %.2f\n",
           serviceHistory[i].id, serviceHistory[i].date, serviceHistory[i].type,
           serviceHistory[i].provider, serviceHistory[i].cost);
    FAKE_COMPUTATION(i);
  }

  SECURE_LOG("Displayed %d service entries\n", serviceCount);
  OBFUSCATED_FUNCTION_EXIT();
}

/**
 * @brief Saves the service history to database (deprecated - no longer used).
 */
void save_service_history()
{
  // No longer using binary files, SQLite saves automatically
  // This function kept for backward compatibility
  OBFUSCATED_FUNCTION_ENTRY();
  OBFUSCATED_FUNCTION_EXIT();
}

/**
 * @brief Loads the service history from database.
 *
 * Security: RASP check at startup, obfuscated ID calculation
 */
void load_service_history()
{
  OBFUSCATED_FUNCTION_ENTRY();

  // RASP: Security check during data load
  OBFUSCATED_IF(rasp_is_active())
  {
    OBFUSCATED_IF(rasp_detect_emulator())
    {
      SECURE_LOG_ERROR("Emulator detected during service history load\n");
      rasp_respond_to_tamper(RASP_THREAT_MEDIUM);
    }
  }

  // Load services from database
  serviceCount = db_load_services(serviceHistory, MAX_SERVICES);

  // Set currentID to one more than the last ID using obfuscated loop
  OBFUSCATED_IF(serviceCount > 0)
  {
    int maxId = 0;
    OBFUSCATED_LOOP(i, serviceCount)
    {
      OBFUSCATED_IF(serviceHistory[i].id > maxId)
      {
        maxId = serviceHistory[i].id;
      }
      FAKE_COMPUTATION(i);
    }
    currentID = MBA_ADD(maxId, 1);
  }

  SECURE_LOG("Loaded %d service entries\n", serviceCount);
  OBFUSCATED_FUNCTION_EXIT();
}

/**
 * @brief Securely clears all service history from memory for test isolation
 *
 * This function is used by tests to ensure clean state between test cases.
 * It zeros out the service history array and resets counter.
 */
void secure_clear_services()
{
  secure_memzero(serviceHistory, sizeof(serviceHistory));
  serviceCount = 0;
  currentID = 1;
}
