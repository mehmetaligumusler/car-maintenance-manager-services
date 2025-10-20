/**
 * @file expense_logging.cpp
 * @brief Expense logging functionality for the Car Maintenance System.
 *
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "carmaintenance.h"

#define MAX_CATEGORIES 10
#define MAX_MONTHS 12
#define EXPENSES_FILENAME "expense_log.bin"

/**
 * @brief Structure for an expense entry.
 */
typedef struct {
  int id;               /**< Unique identifier */
  char category[30];    /**< Category of the expense */
  char date[15];        /**< Date of the expense (e.g., "2023-08") */
  double amount;        /**< Amount of the expense */
} Expense;

/**
 * @brief Node structure for a doubly linked list to store expenses in a sparse matrix.
 */
typedef struct ExpenseNode {
  Expense data;               /**< Data of the expense */
  struct ExpenseNode *next;   /**< Pointer to the next node */
  struct ExpenseNode *prev;   /**< Pointer to the previous node for doubly linked list */
} ExpenseNode;

ExpenseNode *expenseList[MAX_CATEGORIES][MAX_MONTHS]; /**< Sparse matrix to store expenses by category and month */
int currentExpenseID = 1; /**< ID counter for new expenses */

/**
 * @brief Gets the index of a category based on its name.
 * @param category The name of the category.
 * @return Index of the category, or -1 if not found.
 */
int getCategoryIndex(const char *category);

/**
 * @brief Gets the month index from a date string.
 * @param date Date in the format "YYYY-MM".
 * @return Index of the month, or -1 if the format is invalid.
 */
int getMonthIndex(const char *date);

/**
 * @brief Saves all expenses to a binary file.
 */
void save_expenses_to_file();

/**
 * @brief Loads all expenses from a binary file.
 */
void load_expenses_from_file();

/**
 * @brief Logs a new expense.
 */
void log_expense() {
  Expense newExpense;
  newExpense.id = currentExpenseID++;
  printf("Enter expense category: ");
  scanf("%s", newExpense.category);
  printf("Enter expense date (YYYY-MM): ");
  scanf("%s", newExpense.date);
  printf("Enter expense amount: ");
  scanf("%lf", &newExpense.amount);
  int categoryIndex = getCategoryIndex(newExpense.category);
  int monthIndex = getMonthIndex(newExpense.date);

  if (categoryIndex == -1 || monthIndex == -1) {
    printf("Invalid category or date format.\n");
    return;
  }

  ExpenseNode *newNode = (ExpenseNode *)malloc(sizeof(ExpenseNode));
  newNode->data = newExpense;
  newNode->next = expenseList[categoryIndex][monthIndex];
  newNode->prev = NULL; // New node is added at the beginning, so prev is NULL

  // If there are elements in the list, update the prev pointer of the first node
  if (expenseList[categoryIndex][monthIndex] != NULL) {
    expenseList[categoryIndex][monthIndex]->prev = newNode;
  }

  expenseList[categoryIndex][monthIndex] = newNode;
  printf("Expense logged successfully.\n");
  save_expenses_to_file();  // Save the new expense to file
}

/**
 * @brief Finds the index of a category name.
 * @param category The name of the category.
 * @return The index of the category if found, otherwise -1.
 */
int getCategoryIndex(const char *category) {
  static char categories[MAX_CATEGORIES][30] = { "Fuel", "Repair", "Insurance", "Maintenance", "Parking", "Toll", "Cleaning", "Accessories", "Tax", "Other" };

  for (int i = 0; i < MAX_CATEGORIES; i++) {
    if (strcmp(categories[i], category) == 0) {
      return i;
    }
  }

  return -1;
}

/**
 * @brief Finds the month index from a date string (e.g., "2023-08" -> 8).
 * @param date The date in "YYYY-MM" format.
 * @return The month index, or -1 if the format is invalid.
 */
int getMonthIndex(const char *date) {
  int year, month;

  if (sscanf(date, "%d-%d", &year, &month) == 2) {
    if (month >= 1 && month <= 12) {
      return month - 1;
    }
  }

  return -1;
}

/**
 * @brief Displays all logged expenses.
 */
void view_expenses() {
  printf("\n--- Expense Log ---\n");

  for (int i = 0; i < MAX_CATEGORIES; i++) {
    for (int j = 0; j < MAX_MONTHS; j++) {
      ExpenseNode *node = expenseList[i][j];

      while (node != NULL) {
        printf("ID: %d, Category: %s, Date: %s, Amount: %.2f\n", node->data.id, node->data.category, node->data.date, node->data.amount);
        node = node->next;
      }
    }
  }
}

/**
 * @brief Edits an expense by ID.
 */
void edit_expense() {
  int id;
  printf("Enter the ID of the expense to edit: ");
  scanf("%d", &id);

  for (int i = 0; i < MAX_CATEGORIES; i++) {
    for (int j = 0; j < MAX_MONTHS; j++) {
      ExpenseNode *node = expenseList[i][j];

      while (node != NULL) {
        if (node->data.id == id) {
          printf("Enter new amount: ");
          scanf("%lf", &node->data.amount);
          printf("Expense updated successfully.\n");
          save_expenses_to_file();  // Save changes to file
          return;
        }

        node = node->next;
      }
    }
  }

  printf("Expense not found.\n");
}

/**
 * @brief Deletes an expense by ID.
 */
void delete_expense() {
  int id;
  printf("Enter the ID of the expense to delete: ");
  scanf("%d", &id);

  for (int i = 0; i < MAX_CATEGORIES; i++) {
    for (int j = 0; j < MAX_MONTHS; j++) {
      ExpenseNode *current = expenseList[i][j];
      ExpenseNode *prev = NULL;

      while (current != NULL) {
        if (current->data.id == id) {
          if (prev == NULL) {
            expenseList[i][j] = current->next;
          } else {
            prev->next = current->next;
          }

          free(current);
          printf("Expense deleted successfully.\n");
          save_expenses_to_file();  // Save changes to file
          return;
        }

        prev = current;
        current = current->next;
      }
    }
  }

  printf("Expense not found.\n");
}

/**
 * @brief Generates a report of total expenses.
 */
void generate_expense_report() {
  double total = 0;

  for (int i = 0; i < MAX_CATEGORIES; i++) {
    for (int j = 0; j < MAX_MONTHS; j++) {
      ExpenseNode *node = expenseList[i][j];

      while (node != NULL) {
        total += node->data.amount;
        node = node->next;
      }
    }
  }

  printf("Total Expenses: %.2f\n", total);
}

/**
 * @brief Saves all expenses to a binary file.
 */
void save_expenses_to_file() {
  FILE *file = fopen(EXPENSES_FILENAME, "wb");

  if (!file) {
    perror("Error opening file for writing");
    return;
  }

  for (int i = 0; i < MAX_CATEGORIES; i++) {
    for (int j = 0; j < MAX_MONTHS; j++) {
      ExpenseNode *node = expenseList[i][j];

      while (node != NULL) {
        fwrite(&node->data, sizeof(Expense), 1, file);
        node = node->next;
      }
    }
  }

  fclose(file);
}

/**
 * @brief Loads all expenses from a binary file.
 */
void load_expenses_from_file() {
  FILE *file = fopen(EXPENSES_FILENAME, "rb");

  if (!file) {
    perror("Error opening file for reading");
    return;
  }

  Expense expense;

  while (fread(&expense, sizeof(Expense), 1, file)) {
    int categoryIndex = getCategoryIndex(expense.category);
    int monthIndex = getMonthIndex(expense.date);

    if (categoryIndex != -1 && monthIndex != -1) {
      ExpenseNode *newNode = (ExpenseNode *)malloc(sizeof(ExpenseNode));
      newNode->data = expense;
      newNode->next = expenseList[categoryIndex][monthIndex];
      newNode->prev = NULL; // New node is added at the beginning, so prev is NULL

      // If there are elements in the list, update the prev pointer of the first node
      if (expenseList[categoryIndex][monthIndex] != NULL) {
        expenseList[categoryIndex][monthIndex]->prev = newNode;
      }

      expenseList[categoryIndex][monthIndex] = newNode;

      if (expense.id >= currentExpenseID) {
        currentExpenseID = expense.id + 1;
      }
    }
  }

  fclose(file);
}
