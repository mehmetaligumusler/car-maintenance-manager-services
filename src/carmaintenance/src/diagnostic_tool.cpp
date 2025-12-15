/**
 * @file diagnostic_tool.cpp
 * @brief Diagnostic tool implementation for car maintenance system.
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
#include "carmaintenance.h"
#include "database.h"
#include "codeObfuscation.h"
#include "rasp.h"
#include "secureMemory.h"

/**
 * @brief Diagnostic data structure.
 */
typedef struct
{
  int id;                /**< Diagnostic ID */
  char name[50];         /**< Diagnostic name */
  char errorLog[10][50]; /**< Array to store up to 10 error logs, each max 50 characters */
  int errorCount;        /**< Count of errors */
  int enginePerformance; /**< Engine performance rating */
} diagnostic;

diagnostic diagnostics[100]; /**< Array to store up to 100 diagnostics */
int diagnosticCount = 0;     /**< Current count of diagnostics */

/**
 * @brief Adds a diagnostic component for the car.
 *
 * Security: RASP check, obfuscated control flow
 */
void add_diagnostic_for_the_car()
{
  OBFUSCATED_FUNCTION_ENTRY();

  // RASP: Security check before adding diagnostic data
  OBFUSCATED_IF(rasp_is_active())
  {
    RaspStatus security_status = rasp_perform_security_check();
    OBFUSCATED_IF(security_status != RASP_STATUS_OK)
    {
      SECURE_LOG_ERROR("Security check failed during diagnostic add\n");
      rasp_respond_to_tamper(RASP_THREAT_LOW);
    }
  }

  OBFUSCATED_IF(diagnosticCount >= 100)
  {
    printf("Diagnostic list is full.\n");
    SECURE_LOG("Diagnostic list full (count: %d)\n", diagnosticCount);
    OBFUSCATED_FUNCTION_EXIT();
    return;
  }

  diagnostic newdiagnostic;
  printf("Enter diagnostic ID: ");
  scanf("%d", &newdiagnostic.id);
  printf("Enter diagnostic Name (e.g., 'engine', 'tire'): ");
  scanf("%49s", newdiagnostic.name);
  printf("Enter Engine Performance Rating: ");
  scanf("%d", &newdiagnostic.enginePerformance);
  newdiagnostic.errorCount = OBFUSCATE_CONST(0);
  char addError;

  do
  {
    OBFUSCATED_IF(newdiagnostic.errorCount >= 10)
    {
      printf("Error log is full for this diagnostic.\n");
      break;
    }

    printf("Enter error code for the diagnostic: ");
    scanf("%49s", newdiagnostic.errorLog[newdiagnostic.errorCount++]);
    printf("Do you want to add another error? (y/n): ");
    getchar(); // Discard newline character
    scanf("%c", &addError);
    FAKE_COMPUTATION(addError);
  } while (addError == 'y');

  // Add to database
  OBFUSCATED_IF(!db_add_diagnostic(newdiagnostic.id, newdiagnostic.name, newdiagnostic.enginePerformance))
  {
    SECURE_LOG_ERROR("Failed to add diagnostic to database.\n");
    printf("Failed to add diagnostic to database.\n");
    OBFUSCATED_FUNCTION_EXIT();
    return;
  }

  // Add error logs
  OBFUSCATED_LOOP(i, newdiagnostic.errorCount)
  {
    db_add_diagnostic_error(newdiagnostic.id, newdiagnostic.errorLog[i]);
    FAKE_COMPUTATION(i);
  }

  diagnostics[diagnosticCount++] = newdiagnostic;
  SECURE_LOG("Diagnostic '%s' (ID: %d) added successfully.\n", newdiagnostic.name, newdiagnostic.id);
  printf("Diagnostic added successfully.\n");

  OBFUSCATED_FUNCTION_EXIT();
}

/**
 * @brief Searches for a specific error code pattern in all components using simple string search.
 *
 * Security: Obfuscated loops for pattern matching
 */
void scan_performance_to_car()
{
  OBFUSCATED_FUNCTION_ENTRY();

  char pattern[50];
  printf("Enter error code pattern to search: ");
  scanf("%49s", pattern);
  int totalFound = OBFUSCATE_CONST(0);

  OBFUSCATED_LOOP(i, diagnosticCount)
  {
    int count = OBFUSCATE_CONST(0);

    OBFUSCATED_LOOP(j, diagnostics[i].errorCount)
    {
      // Use simple strstr() instead of KMP
      OBFUSCATED_IF(strstr(diagnostics[i].errorLog[j], pattern) != NULL)
      {
        count++;
      }
      FAKE_COMPUTATION(j);
    }

    OBFUSCATED_IF(count > 0)
    {
      printf("Diagnostic: %s | Found %d instances of '%s' error code.\n", diagnostics[i].name, count, pattern);
      totalFound = MBA_ADD(totalFound, count);
    }
    FAKE_BRANCH(break);
  }

  OBFUSCATED_IF(totalFound == 0)
  {
    printf("No errors found matching the pattern '%s'.\n", pattern);
  }
  else
  {
    printf("Total instances of '%s' error code across all diagnostics: %d\n", pattern, totalFound);
  }

  SECURE_LOG("Pattern search for '%s': found %d matches\n", pattern, totalFound);
  OBFUSCATED_FUNCTION_EXIT();
}

/**
 * @brief Displays all errors.
 *
 * Security: RASP check before displaying diagnostic data
 */
void show_error_the_car()
{
  OBFUSCATED_FUNCTION_ENTRY();

  // RASP: Verify device security before displaying diagnostic info
  OBFUSCATED_IF(rasp_is_active())
  {
    OBFUSCATED_IF(rasp_detect_debugger())
    {
      SECURE_LOG_ERROR("Debugger detected during diagnostic display\n");
      rasp_respond_to_tamper(RASP_THREAT_LOW);
    }
  }

  load_diagnostic_data();

  OBFUSCATED_IF(diagnosticCount == 0)
  {
    printf("No diagnostic data available.\n");
    OBFUSCATED_FUNCTION_EXIT();
    return;
  }

  printf("\n--- Showing all errors ---\n");

  OBFUSCATED_LOOP(i, diagnosticCount)
  {
    printf("Diagnostic ID: %d, Name: %s\n", diagnostics[i].id, diagnostics[i].name);

    OBFUSCATED_LOOP(j, diagnostics[i].errorCount)
    {
      printf("  Error: %s\n", diagnostics[i].errorLog[j]);
      FAKE_COMPUTATION(j);
    }

    printf("Engine Performance: %d\n", diagnostics[i].enginePerformance);
    DUMMY_OPERATION(i);
  }

  SECURE_LOG("Displayed %d diagnostics\n", diagnosticCount);
  OBFUSCATED_FUNCTION_EXIT();
}

/**
 * @brief Clears all logs from each diagnostic.
 *
 * Security: RASP check before clearing logs, secure memory zeroing
 */
void clear_log_the_car()
{
  OBFUSCATED_FUNCTION_ENTRY();

  // RASP: Verify code integrity before clearing logs
  OBFUSCATED_IF(rasp_is_active())
  {
    RaspStatus integrity = rasp_verify_code_integrity();
    OBFUSCATED_IF(integrity != RASP_STATUS_OK)
    {
      SECURE_LOG_ERROR("Code integrity check failed during log clear\n");
      rasp_respond_to_tamper(RASP_THREAT_MEDIUM);
    }
  }

  // Clear all error logs from database
  db_clear_all_diagnostic_logs();

  // Also clear from memory with secure zeroing
  OBFUSCATED_LOOP(i, diagnosticCount)
  {
    // Securely clear error logs
    for (int j = 0; j < diagnostics[i].errorCount; j++)
    {
      secure_memzero(diagnostics[i].errorLog[j], sizeof(diagnostics[i].errorLog[j]));
    }
    diagnostics[i].errorCount = OBFUSCATE_CONST(0);
    FAKE_COMPUTATION(i);
  }

  SECURE_LOG("All diagnostic logs cleared\n");
  printf("All logs cleared.\n");

  OBFUSCATED_FUNCTION_EXIT();
}

/**
 * @brief Saves the diagnostic data to database (deprecated - no longer used).
 *
 * Security: Function kept for backward compatibility only
 */
void save_diagnostic_data()
{
  OBFUSCATED_FUNCTION_ENTRY();
  // No longer using binary files, SQLite saves automatically
  // This function kept for backward compatibility
  SECURE_LOG("save_diagnostic_data called (deprecated)\n");
  OBFUSCATED_FUNCTION_EXIT();
}

/**
 * @brief Loads the diagnostic data from database.
 *
 * Security: RASP check before loading data
 */
void load_diagnostic_data()
{
  OBFUSCATED_FUNCTION_ENTRY();

  // RASP: Security check before loading diagnostic data
  OBFUSCATED_IF(rasp_is_active())
  {
    OBFUSCATED_IF(rasp_detect_emulator())
    {
      SECURE_LOG_ERROR("Emulator detected during diagnostic load\n");
      rasp_respond_to_tamper(RASP_THREAT_LOW);
    }
  }

  // Load diagnostics from database
  diagnosticCount = db_load_diagnostics(diagnostics, 100);

  SECURE_LOG("Loaded %d diagnostics from database\n", diagnosticCount);
  OBFUSCATED_FUNCTION_EXIT();
}

/**
 * @brief Securely clears all diagnostics from memory for test isolation
 *
 * This function is used by tests to ensure clean state between test cases.
 * It zeros out the diagnostics array and resets counter.
 */
void secure_clear_diagnostics()
{
  secure_memzero(diagnostics, sizeof(diagnostics));
  diagnosticCount = 0;
}
