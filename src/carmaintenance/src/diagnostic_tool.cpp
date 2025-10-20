/**
 * @file diagnostic_tool.cpp
 * @brief Diagnostic tool implementation for car maintenance system.
 *
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "carmaintenance.h"

// Global file path variable
static const char *FILE_PATH = "diagnostic_tool.bin";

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
 * @brief Initialize data by loading from the file when the program starts.
 */
void initialize_data() {
  load_diagnostic_data();
}

/**
 * @brief Adds a diagnostic component for the car.
 */
void add_diagnostic_for_the_car() {
  diagnostic newdiagnostic;
  printf("Enter diagnostic ID: ");
  scanf("%d", &newdiagnostic.id);
  printf("Enter diagnostic Name (e.g., 'engine', 'tire'): ");
  scanf("%s", newdiagnostic.name);
  printf("Enter Engine Performance Rating: ");
  scanf("%d", &newdiagnostic.enginePerformance);
  newdiagnostic.errorCount = 0; // No error log initially
  char addError;

  do {
    if (newdiagnostic.errorCount >= 10) {
      printf("Error log is full for this diagnostic.\n");
      break;
    }

    printf("Enter error code for the diagnostic: ");
    scanf("%s", newdiagnostic.errorLog[newdiagnostic.errorCount++]);
    printf("Do you want to add another error? (y/n): ");
    getchar(); // Discard newline character
    scanf("%c", &addError);
  } while (addError == 'y');

  diagnostics[diagnosticCount++] = newdiagnostic;
  printf("Diagnostic added successfully.\n");
  save_diagnostic_data(); // Save to file
}

/**
 * @brief Searches for a specific error code pattern in all components using the KMP algorithm.
 */
void scan_performance_to_car() {
  char pattern[50];
  printf("Enter error code pattern to search: ");
  scanf("%s", pattern);
  int totalFound = 0; // Total matches found across all components

  for (int i = 0; i < diagnosticCount; i++) {
    int count = 0; // Match count for this component

    for (int j = 0; j < diagnostics[i].errorCount; j++) {
      if (KMP_search(diagnostics[i].errorLog[j], pattern)) {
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
 * @brief Displays all errors using Depth-First Search (DFS) method.
 */
void show_error_the_car() {
  load_diagnostic_data(); // Load data from file for up-to-date information
  printf("Showing all errors using DFS:\n");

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
  for (int i = 0; i < diagnosticCount; i++) {
    diagnostics[i].errorCount = 0; // Reset error count
  }

  printf("All logs cleared.\n");
  save_diagnostic_data(); // Save to file
}

/**
 * @brief Saves the diagnostic data to a binary file.
 */
void save_diagnostic_data() {
  FILE *file = fopen(FILE_PATH, "wb");

  if (file == NULL) {
    perror("Error opening file");
    return;
  }

  fwrite(&diagnosticCount, sizeof(int), 1, file);
  fwrite(diagnostics, sizeof(diagnostic), diagnosticCount, file);
  fclose(file);
  printf("Data saved to file.\n");
}

/**
 * @brief Loads the diagnostic data from a binary file.
 */
void load_diagnostic_data() {
  FILE *file = fopen(FILE_PATH, "rb");

  if (file == NULL) {
    perror("Error opening file");
    return;
  }

  fread(&diagnosticCount, sizeof(int), 1, file);
  fread(diagnostics, sizeof(diagnostic), diagnosticCount, file);
  fclose(file);
}

/**
 * @brief KMP algorithm for searching a pattern within text.
 * @param text The text to search within.
 * @param pattern The pattern to search for.
 * @return 1 if the pattern is found, otherwise 0.
 */
int KMP_search(const char *text, const char *pattern) {
  int n = strlen(text);
  int m = strlen(pattern);
  int *lps = (int *)malloc(m * sizeof(int));
  int j = 0; // Index for pattern
  computeLPSArray(pattern, m, lps);
  int i = 0; // Index for text

  while (i < n) {
    if (pattern[j] == text[i]) {
      j++;
      i++;
    }

    if (j == m) {
      free(lps);
      return 1; // Pattern found
    } else if (i < n && pattern[j] != text[i]) {
      if (j != 0)
        j = lps[j - 1];
      else
        i++;
    }
  }

  free(lps);
  return 0; // Pattern not found
}

/**
 * @brief Generates the Longest Prefix Suffix (LPS) array for the KMP algorithm.
 * @param pattern The pattern to preprocess.
 * @param m Length of the pattern.
 * @param lps Array to store LPS values.
 */
void computeLPSArray(const char *pattern, int m, int *lps) {
  int length = 0;
  int i = 1;
  lps[0] = 0;

  while (i < m) {
    if (pattern[i] == pattern[length]) {
      length++;
      lps[i] = length;
      i++;
    } else {
      if (length != 0) {
        length = lps[length - 1];
      } else {
        lps[i] = 0;
        i++;
      }
    }
  }
}
