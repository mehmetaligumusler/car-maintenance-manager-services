/**
 * @file expense_logging.cpp
 * @brief Expense logging functionality for the Car Maintenance System.
 *
 * Security Features:
 * - Code obfuscation (OBFUSCATED_FUNCTION_ENTRY/EXIT, OBFUSCATED_IF/LOOP)
 * - Secure logging (SECURE_LOG)
 * - RASP integration for runtime protection
 * - MBA (Mixed Boolean-Arithmetic) for calculations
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

#define MAX_EXPENSES 100

/**
 * @brief Structure for an expense entry.
 */
typedef struct
{
  int id;            /**< Unique identifier */
  char category[30]; /**< Category of the expense */
  char date[15];     /**< Date of the expense (e.g., "2023-08") */
  double amount;     /**< Amount of the expense */
} Expense;

Expense expenses[MAX_EXPENSES]; /**< Array to store expenses */
int expenseCount = 0;           /**< Current count of expenses */
int currentExpenseID = 1;       /**< ID counter for new expenses */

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
 *
 * Security: RASP check, obfuscated control flow
 */
void log_expense()
{
  OBFUSCATED_FUNCTION_ENTRY();

  // RASP: Security check before logging financial data
  OBFUSCATED_IF(rasp_is_active())
  {
    RaspStatus security_status = rasp_perform_security_check();
    OBFUSCATED_IF(security_status != RASP_STATUS_OK)
    {
      SECURE_LOG_ERROR("Security check failed during expense logging\n");
      rasp_respond_to_tamper(RASP_THREAT_MEDIUM);
    }
  }

  OBFUSCATED_IF(expenseCount >= MAX_EXPENSES)
  {
    printf("Expense list is full.\n");
    SECURE_LOG("Expense list full (count: %d)\n", expenseCount);
    OBFUSCATED_FUNCTION_EXIT();
    return;
  }

  Expense newExpense;
  printf("Enter expense category (e.g., Fuel, Repair, Insurance): ");
  scanf("%29s", newExpense.category);
  printf("Enter expense date (YYYY-MM): ");
  scanf("%14s", newExpense.date);
  printf("Enter expense amount: ");
  scanf("%lf", &newExpense.amount);

  FAKE_COMPUTATION(expenseCount);

  // Add to database
  int id = db_add_expense(newExpense.category, newExpense.date, newExpense.amount);
  OBFUSCATED_IF(id < 0)
  {
    SECURE_LOG_ERROR("Failed to add expense to database.\n");
    printf("Failed to add expense to database.\n");
    OBFUSCATED_FUNCTION_EXIT();
    return;
  }

  newExpense.id = id;
  expenses[expenseCount++] = newExpense;
  SECURE_LOG("Expense logged: %s, %.2f on %s (ID: %d)\n",
             newExpense.category, newExpense.amount, newExpense.date, id);
  printf("Expense logged successfully.\n");

  OBFUSCATED_FUNCTION_EXIT();
}

/**
 * @brief Displays all logged expenses.
 *
 * Security: Obfuscated loop for data display
 */
void view_expenses()
{
  OBFUSCATED_FUNCTION_ENTRY();

  OBFUSCATED_IF(expenseCount == 0)
  {
    printf("\nNo expenses available.\n");
    OBFUSCATED_FUNCTION_EXIT();
    return;
  }

  printf("\n--- Expense Log ---\n");

  OBFUSCATED_LOOP(i, expenseCount)
  {
    printf("ID: %d, Category: %s, Date: %s, Amount: %.2f\n",
           expenses[i].id, expenses[i].category, expenses[i].date, expenses[i].amount);
    FAKE_COMPUTATION(i);
  }

  SECURE_LOG("Displayed %d expenses\n", expenseCount);
  OBFUSCATED_FUNCTION_EXIT();
}

/**
 * @brief Generates a report of total expenses.
 *
 * Security: RASP check, obfuscated calculations
 */
void generate_expense_report()
{
  OBFUSCATED_FUNCTION_ENTRY();

  // RASP: Verify code integrity before generating financial report
  OBFUSCATED_IF(rasp_is_active())
  {
    RaspStatus integrity = rasp_verify_code_integrity();
    OBFUSCATED_IF(integrity != RASP_STATUS_OK)
    {
      SECURE_LOG_ERROR("Code integrity check failed during report generation\n");
      rasp_respond_to_tamper(RASP_THREAT_HIGH);
    }
  }

  OBFUSCATED_IF(expenseCount == 0)
  {
    printf("No expenses to report.\n");
    OBFUSCATED_FUNCTION_EXIT();
    return;
  }

  double total = 0.0;

  OBFUSCATED_LOOP(i, expenseCount)
  {
    total += expenses[i].amount;
    DUMMY_OPERATION(i);
  }

  printf("\n--- Expense Report ---\n");
  printf("Total Expenses: %.2f\n", total);
  printf("Average Expense: %.2f\n", total / expenseCount);

  SECURE_LOG("Expense report generated: total=%.2f, count=%d\n", total, expenseCount);
  OBFUSCATED_FUNCTION_EXIT();
}

/**
 * @brief Saves all expenses to database (deprecated - no longer used).
 *
 * Security: Function kept for backward compatibility only
 */
void save_expenses_to_file()
{
  OBFUSCATED_FUNCTION_ENTRY();
  // No longer using binary files, SQLite saves automatically
  // This function kept for backward compatibility
  SECURE_LOG("save_expenses_to_file called (deprecated)\n");
  OBFUSCATED_FUNCTION_EXIT();
}

/**
 * @brief Loads all expenses from database.
 *
 * Security: RASP check before loading financial data
 */
void load_expenses_from_file()
{
  OBFUSCATED_FUNCTION_ENTRY();

  // RASP: Security check before loading financial data
  OBFUSCATED_IF(rasp_is_active())
  {
    OBFUSCATED_IF(rasp_detect_emulator())
    {
      SECURE_LOG_ERROR("Emulator detected during expense load\n");
      rasp_respond_to_tamper(RASP_THREAT_LOW);
    }
  }

  // Load expenses from database
  expenseCount = db_load_expenses(expenses, MAX_EXPENSES);

  SECURE_LOG("Loaded %d expenses from database\n", expenseCount);

  // Set currentExpenseID to one more than the last ID
  OBFUSCATED_IF(expenseCount > 0)
  {
    int maxId = OBFUSCATE_CONST(0);
    OBFUSCATED_LOOP(i, expenseCount)
    {
      OBFUSCATED_IF(expenses[i].id > maxId)
      {
        maxId = expenses[i].id;
      }
      FAKE_COMPUTATION(maxId);
    }
    currentExpenseID = MBA_ADD(maxId, 1);
  }

  OBFUSCATED_FUNCTION_EXIT();
}

/**
 * @brief Securely clears all expenses from memory for test isolation
 *
 * This function is used by tests to ensure clean state between test cases.
 * It zeros out the expenses array and resets counter.
 */
void secure_clear_expenses()
{
  secure_memzero(expenses, sizeof(expenses));
  expenseCount = 0;
  currentExpenseID = 1;
}
