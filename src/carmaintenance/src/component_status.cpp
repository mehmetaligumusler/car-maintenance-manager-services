/**
 * @file component_status.cpp
 * @brief Component status management functions for the car maintenance system.
 *
 * Security Features:
 * - Code obfuscation (OBFUSCATED_FUNCTION_ENTRY/EXIT, OBFUSCATED_IF)
 * - Secure logging (SECURE_LOG)
 * - Input validation with obfuscated checks
 * - RASP integration for runtime protection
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

#define MAX_COMPONENTS 100

/**
 * @brief Array to store component statuses.
 */
ComponentStatus components[MAX_COMPONENTS];
int componentCount = 0;     /**< Current count of components */
int currentComponentID = 1; /**< Starting unique ID for components */

/**
 * @brief Adds a new component to the array.
 *
 * Security: RASP check before data modification, obfuscated control flow
 */
void add_component_status()
{
  OBFUSCATED_FUNCTION_ENTRY();

  // RASP: Runtime security check before data modification
  OBFUSCATED_IF(rasp_is_active())
  {
    RaspStatus security_status = rasp_perform_security_check();
    OBFUSCATED_IF(security_status != RASP_STATUS_OK)
    {
      SECURE_LOG_ERROR("Security check failed during component add\n");
      rasp_respond_to_tamper(RASP_THREAT_LOW);
    }
  }

  OBFUSCATED_IF(componentCount >= MAX_COMPONENTS)
  {
    SECURE_LOG("Component list is full.\n");
    printf("Component list is full.\n");
    OBFUSCATED_FUNCTION_EXIT();
    return;
  }

  ComponentStatus component;
  printf("Enter component name: ");
  scanf("%49s", component.name);
  printf("Enter component status (e.g., New, Used, Needs Repair): ");
  scanf("%19s", component.status);

  FAKE_COMPUTATION(componentCount);

  // Add to database
  int id = db_add_component(component.name, component.status);
  OBFUSCATED_IF(id < 0)
  {
    SECURE_LOG_ERROR("Failed to add component to database.\n");
    printf("Failed to add component to database.\n");
    OBFUSCATED_FUNCTION_EXIT();
    return;
  }

  component.id = id;
  components[componentCount++] = component;
  SECURE_LOG("Component '%s' added successfully (ID: %d).\n", component.name, id);
  printf("Component '%s' added successfully.\n", component.name);

  OBFUSCATED_FUNCTION_EXIT();
}

/**
 * @brief Deletes a component from the array by name.
 *
 * Security: RASP check, obfuscated loops and comparisons
 */
void delete_component_status()
{
  OBFUSCATED_FUNCTION_ENTRY();

  // RASP: Security check before deletion
  OBFUSCATED_IF(rasp_is_active())
  {
    OBFUSCATED_IF(rasp_detect_debugger())
    {
      SECURE_LOG_ERROR("Debugger detected during delete operation\n");
      rasp_respond_to_tamper(RASP_THREAT_MEDIUM);
    }
  }

  char name[50];
  printf("Enter component name to delete: ");
  scanf("%49s", name);

  FAKE_COMPUTATION(name[0]);

  // Delete from database
  OBFUSCATED_IF(!db_delete_component(name))
  {
    SECURE_LOG("Component '%s' not found or failed to delete.\n", name);
    printf("Component not found or failed to delete.\n");
    OBFUSCATED_FUNCTION_EXIT();
    return;
  }

  // Also delete from memory with obfuscated loop
  OBFUSCATED_LOOP(i, componentCount)
  {
    OBFUSCATED_IF(obfuscated_strcmp(components[i].name, name) == 0)
    {
      // Shift all elements after this one to the left
      for (int j = i; j < componentCount - 1; j++)
      {
        components[j] = components[j + 1];
      }

      componentCount--;
      SECURE_LOG("Component '%s' deleted successfully.\n", name);
      printf("Component '%s' deleted successfully.\n", name);

      // Securely clear the last element
      secure_memzero(&components[componentCount], sizeof(ComponentStatus));

      OBFUSCATED_FUNCTION_EXIT();
      return;
    }
    FAKE_BRANCH(break);
  }

  OBFUSCATED_FUNCTION_EXIT();
}

/**
 * @brief Updates the status of a component in the array by name.
 *
 * Security: RASP check, obfuscated control flow, secure string comparison
 */
void update_component_status()
{
  OBFUSCATED_FUNCTION_ENTRY();

  // RASP: Verify code integrity before update
  OBFUSCATED_IF(rasp_is_active())
  {
    RaspStatus integrity = rasp_verify_code_integrity();
    OBFUSCATED_IF(integrity != RASP_STATUS_OK)
    {
      SECURE_LOG_ERROR("Code integrity check failed\n");
      rasp_respond_to_tamper(RASP_THREAT_HIGH);
    }
  }

  char name[50];
  char status[20];
  printf("Enter component name to update: ");
  scanf("%49s", name);
  printf("Enter new status: ");
  scanf("%19s", status);

  DUMMY_OPERATION(name[0]);

  // Update in database
  OBFUSCATED_IF(!db_update_component(name, status))
  {
    SECURE_LOG("Component '%s' not found or failed to update.\n", name);
    printf("Component not found or failed to update.\n");
    OBFUSCATED_FUNCTION_EXIT();
    return;
  }

  // Also update in memory with obfuscated comparison
  OBFUSCATED_LOOP(i, componentCount)
  {
    OBFUSCATED_IF(obfuscated_strcmp(components[i].name, name) == 0)
    {
      obfuscated_memcpy(components[i].status, status, strlen(status) + 1);
      SECURE_LOG("Component '%s' updated to status '%s'.\n", name, status);
      printf("Component '%s' updated successfully.\n", name);
      OBFUSCATED_FUNCTION_EXIT();
      return;
    }
    FAKE_COMPUTATION(i);
  }

  OBFUSCATED_FUNCTION_EXIT();
}

/**
 * @brief Views the current statuses of all components.
 *
 * Security: Obfuscated loop for data display
 */
void view_component_status()
{
  OBFUSCATED_FUNCTION_ENTRY();

  OBFUSCATED_IF(componentCount == 0)
  {
    printf("\nNo components available.\n");
    OBFUSCATED_FUNCTION_EXIT();
    return;
  }

  printf("\nCurrent Component Statuses:\n");

  OBFUSCATED_LOOP(i, componentCount)
  {
    printf("ID: %d, Name: %s, Status: %s\n", components[i].id, components[i].name, components[i].status);
    FAKE_COMPUTATION(i);
  }

  SECURE_LOG("Displayed %d components.\n", componentCount);
  OBFUSCATED_FUNCTION_EXIT();
}

/**
 * @brief Saves the component statuses to database (deprecated - no longer used).
 *
 * Security: Function kept for backward compatibility only
 */
void save_components_to_file()
{
  OBFUSCATED_FUNCTION_ENTRY();
  // No longer using binary files, SQLite saves automatically
  // This function kept for backward compatibility
  SECURE_LOG("save_components_to_file called (deprecated)\n");
  OBFUSCATED_FUNCTION_EXIT();
}

/**
 * @brief Loads component statuses from database.
 *
 * Security: RASP check before loading sensitive data
 */
void load_components_from_file()
{
  OBFUSCATED_FUNCTION_ENTRY();

  // RASP: Security check before loading data
  OBFUSCATED_IF(rasp_is_active())
  {
    OBFUSCATED_IF(rasp_detect_emulator())
    {
      SECURE_LOG_ERROR("Emulator detected during data load\n");
      rasp_respond_to_tamper(RASP_THREAT_MEDIUM);
    }
  }

  // Load components from database
  componentCount = db_load_components(components, MAX_COMPONENTS);

  SECURE_LOG("Loaded %d components from database.\n", componentCount);

  // Set currentComponentID to one more than the last ID
  OBFUSCATED_IF(componentCount > 0)
  {
    int maxId = OBFUSCATE_CONST(0);
    OBFUSCATED_LOOP(i, componentCount)
    {
      OBFUSCATED_IF(components[i].id > maxId)
      {
        maxId = components[i].id;
      }
      FAKE_COMPUTATION(maxId);
    }
    currentComponentID = MBA_ADD(maxId, 1);
  }

  OBFUSCATED_FUNCTION_EXIT();
}

/**
 * @brief Securely clears all components from memory for test isolation
 *
 * This function is used by tests to ensure clean state between test cases.
 * It zeros out the components array and resets counter.
 */
void secure_clear_components()
{
  secure_memzero(components, sizeof(components));
  componentCount = 0;
  currentComponentID = 1;
}
