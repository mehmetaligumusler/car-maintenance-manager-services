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
 * Wrapper function that delegates to log_service_from_input().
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
  ServiceInput input;
  input.date = date;
  input.type = type;
  input.provider = provider;
  input.cost = cost;
  ServiceResult result = log_service_from_input(&input);
  return result.status;
}

// LCOV_EXCL_START
/**
 * @brief Logs a new service entry.
 *
 * Security: RASP check, obfuscated control flow, secure memory
 * Note: Interactive stdin function, tested via log_service_with_data()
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

  size_t date_len = strlen(buffer);
  if (date_len >= sizeof(newEntry.date))
  {
    date_len = sizeof(newEntry.date) - 1;
  }
  obfuscated_memcpy(newEntry.date, buffer, date_len);
  newEntry.date[date_len] = '\0';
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

  size_t type_len = strlen(buffer);
  if (type_len >= sizeof(newEntry.type))
  {
    type_len = sizeof(newEntry.type) - 1;
  }
  obfuscated_memcpy(newEntry.type, buffer, type_len);
  newEntry.type[type_len] = '\0';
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

  size_t provider_len = strlen(buffer);
  if (provider_len >= sizeof(newEntry.provider))
  {
    provider_len = sizeof(newEntry.provider) - 1;
  }
  obfuscated_memcpy(newEntry.provider, buffer, provider_len);
  newEntry.provider[provider_len] = '\0';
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

// LCOV_EXCL_STOP

/**
 * @brief Internal testable edit service function with provided data.
 *
 * Wrapper function that delegates to edit_service_from_input().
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
  ServiceEditInput input;
  input.id = id;
  input.new_type = newType;
  input.new_provider = newProvider;
  input.new_cost = newCost;
  ServiceResult result = edit_service_from_input(&input);
  return result.status;
}

// LCOV_EXCL_START
/**
 * @brief Edits a service entry by ID.
 *
 * Security: RASP check, obfuscated search and update
 * Note: Interactive stdin function, tested via edit_service_with_data()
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
      memset(type, 0, sizeof(type));
      memset(provider, 0, sizeof(provider));
      double cost;
      printf("Enter new service type: ");
      scanf("%19s", type);
      printf("Enter new service provider: ");
      scanf("%19s", provider);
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

// LCOV_EXCL_STOP

/**
 * @brief Internal testable delete service function.
 *
 * Wrapper function that delegates to delete_service_from_input().
 *
 * @param id Service ID to delete
 * @return SERVICE_SUCCESS on success, SERVICE_NOT_FOUND if ID not found,
 *         SERVICE_DB_ERROR on database failure
 */
int delete_service_by_id(int id)
{
  ServiceDeleteInput input;
  input.id = id;
  ServiceResult result = delete_service_from_input(&input);
  return result.status;
}

// LCOV_EXCL_START
/**
 * @brief Deletes a service entry by ID.
 *
 * Security: RASP check, secure memory clearing
 * Note: Interactive stdin function, tested via delete_service_by_id()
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

// LCOV_EXCL_STOP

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

// ============================================================================
// INPUT/OUTPUT STRUCT PATTERN FUNCTIONS (Fully Testable)
// ============================================================================

/**
 * @brief Logs a new service entry using input struct
 *
 * This function provides a fully testable interface for logging services.
 * Returns detailed result with status code, service ID, and error message.
 *
 * @param input Pointer to ServiceInput structure containing service data
 * @return ServiceResult with status code, service_id, and error message
 */
ServiceResult log_service_from_input(const ServiceInput *input)
{
  ServiceResult result;
  result.service_id = -1;
  result.status = SERVICE_SUCCESS;
  secure_memzero(result.error_msg, sizeof(result.error_msg));
  OBFUSCATED_FUNCTION_ENTRY();

  // Validate input pointer
  if (input == NULL)
  {
    result.status = SERVICE_INVALID_INPUT;
    strncpy(result.error_msg, "Input structure is NULL", sizeof(result.error_msg) - 1);
    OBFUSCATED_FUNCTION_EXIT();
    return result;
  }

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
    result.status = SERVICE_FULL;
    strncpy(result.error_msg, "Service history is full", sizeof(result.error_msg) - 1);
    SECURE_LOG("Service history full (count: %d)\n", serviceCount);
    OBFUSCATED_FUNCTION_EXIT();
    return result;
  }

  // Validate date
  OBFUSCATED_IF(input->date == NULL || input->date[0] == '\0')
  {
    result.status = SERVICE_INVALID_INPUT;
    strncpy(result.error_msg, "Date is NULL or empty", sizeof(result.error_msg) - 1);
    OBFUSCATED_FUNCTION_EXIT();
    return result;
  }

  // Validate type
  OBFUSCATED_IF(input->type == NULL || input->type[0] == '\0')
  {
    result.status = SERVICE_INVALID_INPUT;
    strncpy(result.error_msg, "Type is NULL or empty", sizeof(result.error_msg) - 1);
    OBFUSCATED_FUNCTION_EXIT();
    return result;
  }

  // Validate provider
  OBFUSCATED_IF(input->provider == NULL || input->provider[0] == '\0')
  {
    result.status = SERVICE_INVALID_INPUT;
    strncpy(result.error_msg, "Provider is NULL or empty", sizeof(result.error_msg) - 1);
    OBFUSCATED_FUNCTION_EXIT();
    return result;
  }

  // Create service entry
  ServiceEntry newEntry;
  secure_memzero(&newEntry, sizeof(newEntry));
  // Copy data safely with truncation
  strncpy(newEntry.date, input->date, sizeof(newEntry.date) - 1);
  newEntry.date[sizeof(newEntry.date) - 1] = '\0';
  strncpy(newEntry.type, input->type, sizeof(newEntry.type) - 1);
  newEntry.type[sizeof(newEntry.type) - 1] = '\0';
  strncpy(newEntry.provider, input->provider, sizeof(newEntry.provider) - 1);
  newEntry.provider[sizeof(newEntry.provider) - 1] = '\0';
  newEntry.cost = input->cost;
  FAKE_COMPUTATION(serviceCount);
  // Add to database
  int id = db_add_service(newEntry.date, newEntry.type, newEntry.provider, newEntry.cost);
  OBFUSCATED_IF(id < 0)
  {
    result.status = SERVICE_DB_ERROR;
    strncpy(result.error_msg, "Failed to add service to database", sizeof(result.error_msg) - 1);
    SECURE_LOG_ERROR("Failed to add service to database.\n");
    OBFUSCATED_FUNCTION_EXIT();
    return result;
  }

  // Add to memory
  newEntry.id = id;
  serviceHistory[serviceCount++] = newEntry;
  result.status = SERVICE_SUCCESS;
  result.service_id = id;
  SECURE_LOG("Service logged: '%s', cost %.2f (ID: %d)\n", newEntry.type, newEntry.cost, id);
  OBFUSCATED_FUNCTION_EXIT();
  return result;
}

/**
 * @brief Edits an existing service entry using input struct
 *
 * @param input Pointer to ServiceEditInput structure
 * @return ServiceResult with status code and error message
 */
ServiceResult edit_service_from_input(const ServiceEditInput *input)
{
  ServiceResult result;
  result.service_id = -1;
  result.status = SERVICE_SUCCESS;
  secure_memzero(result.error_msg, sizeof(result.error_msg));
  OBFUSCATED_FUNCTION_ENTRY();

  // Validate input pointer
  if (input == NULL)
  {
    result.status = SERVICE_INVALID_INPUT;
    strncpy(result.error_msg, "Input structure is NULL", sizeof(result.error_msg) - 1);
    OBFUSCATED_FUNCTION_EXIT();
    return result;
  }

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

  // Validate input fields
  OBFUSCATED_IF(input->new_type == NULL)
  {
    result.status = SERVICE_INVALID_INPUT;
    strncpy(result.error_msg, "New type is NULL", sizeof(result.error_msg) - 1);
    OBFUSCATED_FUNCTION_EXIT();
    return result;
  }

  OBFUSCATED_IF(input->new_provider == NULL)
  {
    result.status = SERVICE_INVALID_INPUT;
    strncpy(result.error_msg, "New provider is NULL", sizeof(result.error_msg) - 1);
    OBFUSCATED_FUNCTION_EXIT();
    return result;
  }

  DUMMY_OPERATION(input->id);
  // Find service in memory
  int found = 0;
  OBFUSCATED_LOOP(i, serviceCount)
  {
    OBFUSCATED_IF(serviceHistory[i].id == input->id)
    {
      found = 1;
      // Update in database first
      OBFUSCATED_IF(!db_update_service(input->id, input->new_type, input->new_provider, input->new_cost))
      {
        result.status = SERVICE_DB_ERROR;
        strncpy(result.error_msg, "Failed to update service in database", sizeof(result.error_msg) - 1);
        SECURE_LOG_ERROR("Failed to update service in database.\n");
        OBFUSCATED_FUNCTION_EXIT();
        return result;
      }

      // Update in memory
      strncpy(serviceHistory[i].type, input->new_type, sizeof(serviceHistory[i].type) - 1);
      serviceHistory[i].type[sizeof(serviceHistory[i].type) - 1] = '\0';
      strncpy(serviceHistory[i].provider, input->new_provider, sizeof(serviceHistory[i].provider) - 1);
      serviceHistory[i].provider[sizeof(serviceHistory[i].provider) - 1] = '\0';
      serviceHistory[i].cost = input->new_cost;
      result.status = SERVICE_SUCCESS;
      result.service_id = input->id;
      SECURE_LOG("Service %d updated: type='%s', cost=%.2f\n", input->id, input->new_type, input->new_cost);
      OBFUSCATED_FUNCTION_EXIT();
      return result;
    }

    FAKE_BRANCH(break);
  }

  OBFUSCATED_IF(!found)
  {
    result.status = SERVICE_NOT_FOUND;
    snprintf(result.error_msg, sizeof(result.error_msg) - 1, "Service with ID %d not found", input->id);
  }

  OBFUSCATED_FUNCTION_EXIT();
  return result;
}

/**
 * @brief Deletes a service entry using input struct
 *
 * @param input Pointer to ServiceDeleteInput structure
 * @return ServiceResult with status code and error message
 */
ServiceResult delete_service_from_input(const ServiceDeleteInput *input)
{
  ServiceResult result;
  result.service_id = -1;
  result.status = SERVICE_SUCCESS;
  secure_memzero(result.error_msg, sizeof(result.error_msg));
  OBFUSCATED_FUNCTION_ENTRY();

  // Validate input pointer
  if (input == NULL)
  {
    result.status = SERVICE_INVALID_INPUT;
    strncpy(result.error_msg, "Input structure is NULL", sizeof(result.error_msg) - 1);
    OBFUSCATED_FUNCTION_EXIT();
    return result;
  }

  // RASP: Check for debugger before deletion
  OBFUSCATED_IF(rasp_is_active())
  {
    OBFUSCATED_IF(rasp_detect_debugger())
    {
      SECURE_LOG_ERROR("Debugger detected during service delete\n");
      rasp_respond_to_tamper(RASP_THREAT_MEDIUM);
    }
  }

  FAKE_COMPUTATION(input->id);
  // First check if ID exists in memory
  int found = 0;
  int foundIndex = -1;
  OBFUSCATED_LOOP(i, serviceCount)
  {
    OBFUSCATED_IF(serviceHistory[i].id == input->id)
    {
      found = 1;
      foundIndex = i;
      break;
    }

    FAKE_BRANCH(continue);
  }

  OBFUSCATED_IF(!found)
  {
    result.status = SERVICE_NOT_FOUND;
    snprintf(result.error_msg, sizeof(result.error_msg) - 1, "Service with ID %d not found", input->id);
    SECURE_LOG("Service %d not found.\n", input->id);
    OBFUSCATED_FUNCTION_EXIT();
    return result;
  }

  // Delete from database
  OBFUSCATED_IF(!db_delete_service(input->id))
  {
    result.status = SERVICE_DB_ERROR;
    strncpy(result.error_msg, "Failed to delete service from database", sizeof(result.error_msg) - 1);
    SECURE_LOG("Database error deleting service %d.\n", input->id);
    OBFUSCATED_FUNCTION_EXIT();
    return result;
  }

  // Delete from memory - shift all elements after found index
  for (int j = foundIndex; j < serviceCount - 1; j++)
  {
    serviceHistory[j] = serviceHistory[j + 1];
  }

  serviceCount--;
  // Securely clear the last element
  secure_memzero(&serviceHistory[serviceCount], sizeof(ServiceEntry));
  result.status = SERVICE_SUCCESS;
  result.service_id = input->id;
  SECURE_LOG("Service %d deleted successfully.\n", input->id);
  OBFUSCATED_FUNCTION_EXIT();
  return result;
}
