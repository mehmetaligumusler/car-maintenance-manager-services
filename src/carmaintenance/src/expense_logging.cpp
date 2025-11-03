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

#define MAX_EXPENSES 100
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

Expense expenses[MAX_EXPENSES];  /**< Array to store expenses */
int expenseCount = 0;            /**< Current count of expenses */
int currentExpenseID = 1;        /**< ID counter for new expenses */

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
  if (expenseCount >= MAX_EXPENSES) {
    printf("Expense list is full.\n");
    return;
  }

  Expense newExpense;
  newExpense.id = currentExpenseID++;
  printf("Enter expense category (e.g., Fuel, Repair, Insurance): ");
  scanf("%29s", newExpense.category);
  printf("Enter expense date (YYYY-MM): ");
  scanf("%14s", newExpense.date);
  printf("Enter expense amount: ");
  scanf("%lf", &newExpense.amount);
  expenses[expenseCount++] = newExpense;
  printf("Expense logged successfully.\n");
  save_expenses_to_file();
}

/**
 * @brief Displays all logged expenses.
 */
void view_expenses() {
  if (expenseCount == 0) {
    printf("\nNo expenses available.\n");
    return;
  }

  printf("\n--- Expense Log ---\n");

  for (int i = 0; i < expenseCount; i++) {
    printf("ID: %d, Category: %s, Date: %s, Amount: %.2f\n",
           expenses[i].id, expenses[i].category, expenses[i].date, expenses[i].amount);
  }
}

/**
 * @brief Generates a report of total expenses.
 */
void generate_expense_report() {
  if (expenseCount == 0) {
    printf("No expenses to report.\n");
    return;
  }

  double total = 0;

  for (int i = 0; i < expenseCount; i++) {
    total += expenses[i].amount;
  }

  printf("\n--- Expense Report ---\n");
  printf("Total Expenses: %.2f\n", total);
  printf("Average Expense: %.2f\n", total / expenseCount);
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

  fwrite(&expenseCount, sizeof(int), 1, file);
  fwrite(&currentExpenseID, sizeof(int), 1, file);
  fwrite(expenses, sizeof(Expense), expenseCount, file);
  fclose(file);
}

/**
 * @brief Loads all expenses from a binary file.
 */
void load_expenses_from_file() {
  FILE *file = fopen(EXPENSES_FILENAME, "rb");

  if (!file) {
    // File doesn't exist yet, that's okay
    return;
  }

  fread(&expenseCount, sizeof(int), 1, file);
  fread(&currentExpenseID, sizeof(int), 1, file);
  fread(expenses, sizeof(Expense), expenseCount, file);
  fclose(file);
}
