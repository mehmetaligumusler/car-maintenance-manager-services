/**
 * @file diagnostic_tool.cpp
 * @brief Diagnostic tool implementation for car maintenance system.
 *
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "carmaintenance.h"
#include "database.h"

/**
 * @brief Diagnostic data structure.
 */
typedef struct {
  int id; /**< Diagnostic ID */
  char name[50]; /**< Diagnostic name */
  char errorLog[10][50]; /**< Array to store up to 10 error logs, each max 50 characters */
  int errorCount; /**< Count of errors */
  int enginePerformance; /**< Engine performance rating */
} diagnostic;

diagnostic diagnostics[100]; /**< Array to store up to 100 diagnostics */
int diagnosticCount = 0; /**< Current count of diagnostics */

/**
 * @brief Adds a diagnostic component for the car.
 */
void add_diagnostic_for_the_car() {
  if (diagnosticCount >= 100) {
    printf("Diagnostic list is full.\n");
    return;
  }

  diagnostic newdiagnostic;
  printf("Enter diagnostic ID: ");
  scanf("%d", &newdiagnostic.id);
  printf("Enter diagnostic Name (e.g., 'engine', 'tire'): ");
  scanf("%49s", newdiagnostic.name);
  printf("Enter Engine Performance Rating: ");
  scanf("%d", &newdiagnostic.enginePerformance);
  newdiagnostic.errorCount = 0;
  char addError;

  do {
    if (newdiagnostic.errorCount >= 10) {
      printf("Error log is full for this diagnostic.\n");
      break;
    }

    printf("Enter error code for the diagnostic: ");
    scanf("%49s", newdiagnostic.errorLog[newdiagnostic.errorCount++]);
    printf("Do you want to add another error? (y/n): ");
    getchar(); // Discard newline character
    scanf("%c", &addError);
  } while (addError == 'y');

  // Add to database
  if (!db_add_diagnostic(newdiagnostic.id, newdiagnostic.name, newdiagnostic.enginePerformance)) {
    printf("Failed to add diagnostic to database.\n");
    return;
  }
  
  // Add error logs
  for (int i = 0; i < newdiagnostic.errorCount; i++) {
    db_add_diagnostic_error(newdiagnostic.id, newdiagnostic.errorLog[i]);
  }
  
  diagnostics[diagnosticCount++] = newdiagnostic;
  printf("Diagnostic added successfully.\n");
}

/**
 * @brief Searches for a specific error code pattern in all components using simple string search.
 */
void scan_performance_to_car() {
  char pattern[50];
  printf("Enter error code pattern to search: ");
  scanf("%49s", pattern);
  int totalFound = 0;

  for (int i = 0; i < diagnosticCount; i++) {
    int count = 0;

    for (int j = 0; j < diagnostics[i].errorCount; j++) {
      // Use simple strstr() instead of KMP
      if (strstr(diagnostics[i].errorLog[j], pattern) != NULL) {
        count++;
      }
    }

    if (count > 0) {
      printf("Diagnostic: %s | Found %d instances of '%s' error code.\n", diagnostics[i].name, count, pattern);
      totalFound += count;
    }
  }

  if (totalFound == 0) {
    printf("No errors found matching the pattern '%s'.\n", pattern);
  } else {
    printf("Total instances of '%s' error code across all diagnostics: %d\n", pattern, totalFound);
  }
}

/**
 * @brief Displays all errors.
 */
void show_error_the_car() {
  load_diagnostic_data();

  if (diagnosticCount == 0) {
    printf("No diagnostic data available.\n");
    return;
  }

  printf("\n--- Showing all errors ---\n");

  for (int i = 0; i < diagnosticCount; i++) {
    printf("Diagnostic ID: %d, Name: %s\n", diagnostics[i].id, diagnostics[i].name);

    for (int j = 0; j < diagnostics[i].errorCount; j++) {
      printf("  Error: %s\n", diagnostics[i].errorLog[j]);
    }

    printf("Engine Performance: %d\n", diagnostics[i].enginePerformance);
  }
}

/**
 * @brief Clears all logs from each diagnostic.
 */
void clear_log_the_car() {
  // Clear all error logs from database
  db_clear_all_diagnostic_logs();
  
  // Also clear from memory
  for (int i = 0; i < diagnosticCount; i++) {
    diagnostics[i].errorCount = 0;
  }

  printf("All logs cleared.\n");
}

/**
 * @brief Saves the diagnostic data to database (deprecated - no longer used).
 */
void save_diagnostic_data() {
  // No longer using binary files, SQLite saves automatically
  // This function kept for backward compatibility
}

/**
 * @brief Loads the diagnostic data from database.
 */
void load_diagnostic_data() {
  // Load diagnostics from database
  diagnosticCount = db_load_diagnostics(diagnostics, 100);
}
