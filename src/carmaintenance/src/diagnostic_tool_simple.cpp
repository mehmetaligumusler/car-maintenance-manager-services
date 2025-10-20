/**
 * @file diagnostic_tool_simple.cpp
 * @brief Simplified diagnostic tools with SQLite
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "carmaintenance_simple.h"

/**
 * @brief Add a diagnostic entry
 */
void add_diagnostic_for_the_car() {
    if (currentUserID == -1) {
        printf("\nPlease login first.\n");
        return;
    }
    
    char date[20];
    char diagnostic_type[50];
    char error_code[20];
    char description[256];
    
    printf("\n=== Add Diagnostic Entry ===\n");
    printf("Date (YYYY-MM-DD): ");
    scanf("%19s", date);
    
    printf("Diagnostic Type (e.g., Engine, Transmission): ");
    getchar(); // Clear buffer
    fgets(diagnostic_type, sizeof(diagnostic_type), stdin);
    diagnostic_type[strcspn(diagnostic_type, "\n")] = 0;
    
    printf("Error Code (e.g., P0420, C1234): ");
    fgets(error_code, sizeof(error_code), stdin);
    error_code[strcspn(error_code, "\n")] = 0;
    
    printf("Description: ");
    fgets(description, sizeof(description), stdin);
    description[strcspn(description, "\n")] = 0;
    
    const char *sql = "INSERT INTO diagnostics (user_id, date, diagnostic_type, error_code, description) "
                      "VALUES (?, ?, ?, ?, ?);";
    sqlite3_stmt *stmt;
    
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) == SQLITE_OK) {
        sqlite3_bind_int(stmt, 1, currentUserID);
        sqlite3_bind_text(stmt, 2, date, -1, SQLITE_STATIC);
        sqlite3_bind_text(stmt, 3, diagnostic_type, -1, SQLITE_STATIC);
        sqlite3_bind_text(stmt, 4, error_code, -1, SQLITE_STATIC);
        sqlite3_bind_text(stmt, 5, description, -1, SQLITE_STATIC);
        
        if (sqlite3_step(stmt) == SQLITE_DONE) {
            printf("\nDiagnostic entry added successfully!\n");
        } else {
            printf("\nFailed to add diagnostic entry.\n");
        }
        sqlite3_finalize(stmt);
    }
}

/**
 * @brief Scan car performance (simulated)
 */
void scan_performance_to_car() {
    if (currentUserID == -1) {
        printf("\nPlease login first.\n");
        return;
    }
    
    printf("\n=== Performance Scan ===\n");
    printf("Scanning vehicle systems...\n");
    printf("Engine: OK\n");
    printf("Transmission: OK\n");
    printf("Brakes: OK\n");
    printf("Electrical System: OK\n");
    printf("\nPerformance scan completed. No critical issues detected.\n");
}

/**
 * @brief Show error codes
 */
void show_error_the_car() {
    if (currentUserID == -1) {
        printf("\nPlease login first.\n");
        return;
    }
    
    const char *sql = "SELECT id, date, diagnostic_type, error_code, description, is_resolved "
                      "FROM diagnostics WHERE user_id = ? AND is_resolved = 0 ORDER BY date DESC;";
    sqlite3_stmt *stmt;
    
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) {
        printf("\nFailed to retrieve error codes.\n");
        return;
    }
    
    sqlite3_bind_int(stmt, 1, currentUserID);
    
    printf("\n=== Active Error Codes ===\n");
    printf("%-5s %-12s %-20s %-15s %-30s\n", 
           "ID", "Date", "Type", "Error Code", "Description");
    printf("--------------------------------------------------------------------------------\n");
    
    int count = 0;
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        int id = sqlite3_column_int(stmt, 0);
        const char *date = (const char *)sqlite3_column_text(stmt, 1);
        const char *type = (const char *)sqlite3_column_text(stmt, 2);
        const char *code = (const char *)sqlite3_column_text(stmt, 3);
        const char *desc = (const char *)sqlite3_column_text(stmt, 4);
        
        printf("%-5d %-12s %-20s %-15s %-30s\n", id, date, type, code, desc);
        count++;
    }
    
    if (count == 0) {
        printf("No active error codes found. Vehicle is in good condition!\n");
    }
    
    sqlite3_finalize(stmt);
}

/**
 * @brief Clear diagnostic logs
 */
void clear_log_the_car() {
    if (currentUserID == -1) {
        printf("\nPlease login first.\n");
        return;
    }
    
    int diagnostic_id;
    printf("\nEnter Diagnostic ID to mark as resolved (0 to clear all): ");
    scanf("%d", &diagnostic_id);
    
    const char *sql;
    sqlite3_stmt *stmt;
    
    if (diagnostic_id == 0) {
        sql = "UPDATE diagnostics SET is_resolved = 1 WHERE user_id = ?;";
        if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) == SQLITE_OK) {
            sqlite3_bind_int(stmt, 1, currentUserID);
            
            if (sqlite3_step(stmt) == SQLITE_DONE) {
                printf("\nAll diagnostic logs cleared!\n");
            } else {
                printf("\nFailed to clear logs.\n");
            }
            sqlite3_finalize(stmt);
        }
    } else {
        sql = "UPDATE diagnostics SET is_resolved = 1 WHERE id = ? AND user_id = ?;";
        if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) == SQLITE_OK) {
            sqlite3_bind_int(stmt, 1, diagnostic_id);
            sqlite3_bind_int(stmt, 2, currentUserID);
            
            if (sqlite3_step(stmt) == SQLITE_DONE) {
                printf("\nDiagnostic entry marked as resolved!\n");
            } else {
                printf("\nFailed to update diagnostic entry.\n");
            }
            sqlite3_finalize(stmt);
        }
    }
}
