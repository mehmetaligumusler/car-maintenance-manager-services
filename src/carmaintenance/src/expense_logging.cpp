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
#include "database.h"

#define MAX_EXPENSES 100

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
  printf("Enter expense category (e.g., Fuel, Repair, Insurance): ");
  scanf("%29s", newExpense.category);
  printf("Enter expense date (YYYY-MM): ");
  scanf("%14s", newExpense.date);
  printf("Enter expense amount: ");
  scanf("%lf", &newExpense.amount);
  
  // Add to database
  int id = db_add_expense(newExpense.category, newExpense.date, newExpense.amount);
  if (id < 0) {
    printf("Failed to add expense to database.\n");
    return;
  }
  
  newExpense.id = id;
  expenses[expenseCount++] = newExpense;
  printf("Expense logged successfully.\n");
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
 * @brief Saves all expenses to database (deprecated - no longer used).
 */
void save_expenses_to_file() {
  // No longer using binary files, SQLite saves automatically
  // This function kept for backward compatibility
}

/**
 * @brief Loads all expenses from database.
 */
void load_expenses_from_file() {
  // Load expenses from database
  expenseCount = db_load_expenses(expenses, MAX_EXPENSES);
  
  // Set currentExpenseID to one more than the last ID
  if (expenseCount > 0) {
    int maxId = 0;
    for (int i = 0; i < expenseCount; i++) {
      if (expenses[i].id > maxId) {
        maxId = expenses[i].id;
      }
    }
    currentExpenseID = maxId + 1;
  }
}
