/**
 * @file expense_logging_simple.cpp
 * @brief Simplified expense logging with SQLite
 * 
 * SECURITY: Added runtime data security for financial data
 * @author Kişi-2 (Veri Güvenliği)
 * @date 29 Ekim 2025
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "carmaintenance_simple.h"
#include "../runtime_data_security.h"

/**
 * @brief Log a new expense with secure data handling
 * 
 * @security Financial data (amounts, card info) protected with secure_wipe
 */
void log_expense() {
    if (currentUserID == -1) {
        printf("\nPlease login first.\n");
        return;
    }
    
    char category[50];
    double amount;
    char description[256];
    char date[20];
    
    // Initialize buffers securely
    secure_memset(category, 0, sizeof(category));
    secure_memset(description, 0, sizeof(description));
    secure_memset(date, 0, sizeof(date));
    
    printf("\n=== Log Expense ===\n");
    printf("Category (e.g., Fuel, Maintenance, Insurance): ");
    getchar(); // Clear buffer
    fgets(category, sizeof(category), stdin);
    category[strcspn(category, "\n")] = 0;
    
    printf("Amount: ");
    scanf("%lf", &amount);
    
    printf("Description: ");
    getchar(); // Clear buffer
    fgets(description, sizeof(description), stdin);
    description[strcspn(description, "\n")] = 0;
    
    printf("Date (YYYY-MM-DD): ");
    scanf("%19s", date);
    
    const char *sql = "INSERT INTO expenses (user_id, category, amount, description, date) "
                      "VALUES (?, ?, ?, ?, ?);";
    sqlite3_stmt *stmt;
    
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) == SQLITE_OK) {
        sqlite3_bind_int(stmt, 1, currentUserID);
        sqlite3_bind_text(stmt, 2, category, -1, SQLITE_STATIC);
        sqlite3_bind_double(stmt, 3, amount);
        sqlite3_bind_text(stmt, 4, description, -1, SQLITE_STATIC);
        sqlite3_bind_text(stmt, 5, date, -1, SQLITE_STATIC);
        
        if (sqlite3_step(stmt) == SQLITE_DONE) {
            printf("\nExpense logged successfully!\n");
            // Masked logging for security
            printf("[LOG] Expense added: %s - $%.2f\n", 
                   mask_sensitive_data(category, 2).c_str(), amount);
        } else {
            printf("\nFailed to log expense.\n");
        }
        sqlite3_finalize(stmt);
    }
    
    // SECURITY: Wipe sensitive financial data from memory
    secure_wipe(category, sizeof(category));
    secure_wipe(description, sizeof(description));
    secure_wipe(&amount, sizeof(amount));
    secure_wipe(date, sizeof(date));
}

/**
 * @brief View all expenses
 */
void view_expenses() {
    if (currentUserID == -1) {
        printf("\nPlease login first.\n");
        return;
    }
    
    const char *sql = "SELECT id, category, amount, description, date "
                      "FROM expenses WHERE user_id = ? ORDER BY date DESC;";
    sqlite3_stmt *stmt;
    
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) {
        printf("\nFailed to retrieve expenses.\n");
        return;
    }
    
    sqlite3_bind_int(stmt, 1, currentUserID);
    
    printf("\n=== Expense Log ===\n");
    printf("%-5s %-15s %-10s %-30s %-12s\n", 
           "ID", "Category", "Amount", "Description", "Date");
    printf("--------------------------------------------------------------------------------\n");
    
    int count = 0;
    double total = 0.0;
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        int id = sqlite3_column_int(stmt, 0);
        const char *category = (const char *)sqlite3_column_text(stmt, 1);
        double amount = sqlite3_column_double(stmt, 2);
        const char *desc = (const char *)sqlite3_column_text(stmt, 3);
        const char *date = (const char *)sqlite3_column_text(stmt, 4);
        
        printf("%-5d %-15s $%-9.2f %-30s %-12s\n", 
               id, category, amount, desc, date);
        total += amount;
        count++;
    }
    
    if (count == 0) {
        printf("No expenses found.\n");
    } else {
        printf("--------------------------------------------------------------------------------\n");
        printf("Total Expenses: $%.2f\n", total);
    }
    
    sqlite3_finalize(stmt);
}

/**
 * @brief Generate expense report by category
 */
void generate_expense_report() {
    if (currentUserID == -1) {
        printf("\nPlease login first.\n");
        return;
    }
    
    const char *sql = "SELECT category, SUM(amount) as total, COUNT(*) as count "
                      "FROM expenses WHERE user_id = ? GROUP BY category;";
    sqlite3_stmt *stmt;
    
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) {
        printf("\nFailed to generate report.\n");
        return;
    }
    
    sqlite3_bind_int(stmt, 1, currentUserID);
    
    printf("\n=== Expense Report by Category ===\n");
    printf("%-20s %-15s %-10s\n", "Category", "Total Amount", "Count");
    printf("------------------------------------------------\n");
    
    double grand_total = 0.0;
    int total_count = 0;
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        const char *category = (const char *)sqlite3_column_text(stmt, 0);
        double total = sqlite3_column_double(stmt, 1);
        int count = sqlite3_column_int(stmt, 2);
        
        printf("%-20s $%-14.2f %-10d\n", category, total, count);
        grand_total += total;
        total_count += count;
    }
    
    printf("------------------------------------------------\n");
    printf("%-20s $%-14.2f %-10d\n", "TOTAL", grand_total, total_count);
    
    sqlite3_finalize(stmt);
}
