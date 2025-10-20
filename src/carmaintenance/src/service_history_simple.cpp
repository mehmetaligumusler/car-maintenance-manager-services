/**
 * @file service_history_simple.cpp
 * @brief Simplified service history tracking with SQLite
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "carmaintenance_simple.h"

/**
 * @brief Log a new service entry
 */
void log_service() {
    if (currentUserID == -1) {
        printf("\nPlease login first.\n");
        return;
    }
    
    char service_type[100];
    char description[256];
    double cost;
    char date[20];
    int mileage;
    
    printf("\n=== Log Service ===\n");
    printf("Service Type (e.g., Oil Change, Tire Rotation): ");
    getchar(); // Clear buffer
    fgets(service_type, sizeof(service_type), stdin);
    service_type[strcspn(service_type, "\n")] = 0; // Remove newline
    
    printf("Description: ");
    fgets(description, sizeof(description), stdin);
    description[strcspn(description, "\n")] = 0;
    
    printf("Cost: ");
    scanf("%lf", &cost);
    
    printf("Date (YYYY-MM-DD): ");
    scanf("%19s", date);
    
    printf("Mileage: ");
    scanf("%d", &mileage);
    
    const char *sql = "INSERT INTO services (user_id, service_type, description, cost, date, mileage) "
                      "VALUES (?, ?, ?, ?, ?, ?);";
    sqlite3_stmt *stmt;
    
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) == SQLITE_OK) {
        sqlite3_bind_int(stmt, 1, currentUserID);
        sqlite3_bind_text(stmt, 2, service_type, -1, SQLITE_STATIC);
        sqlite3_bind_text(stmt, 3, description, -1, SQLITE_STATIC);
        sqlite3_bind_double(stmt, 4, cost);
        sqlite3_bind_text(stmt, 5, date, -1, SQLITE_STATIC);
        sqlite3_bind_int(stmt, 6, mileage);
        
        if (sqlite3_step(stmt) == SQLITE_DONE) {
            printf("\nService logged successfully!\n");
        } else {
            printf("\nFailed to log service.\n");
        }
        sqlite3_finalize(stmt);
    }
}

/**
 * @brief View service history
 */
void view_service_history() {
    if (currentUserID == -1) {
        printf("\nPlease login first.\n");
        return;
    }
    
    const char *sql = "SELECT id, service_type, description, cost, date, mileage "
                      "FROM services WHERE user_id = ? ORDER BY date DESC;";
    sqlite3_stmt *stmt;
    
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) {
        printf("\nFailed to retrieve service history.\n");
        return;
    }
    
    sqlite3_bind_int(stmt, 1, currentUserID);
    
    printf("\n=== Service History ===\n");
    printf("%-5s %-20s %-30s %-10s %-12s %-10s\n", 
           "ID", "Type", "Description", "Cost", "Date", "Mileage");
    printf("--------------------------------------------------------------------------------\n");
    
    int count = 0;
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        int id = sqlite3_column_int(stmt, 0);
        const char *type = (const char *)sqlite3_column_text(stmt, 1);
        const char *desc = (const char *)sqlite3_column_text(stmt, 2);
        double cost = sqlite3_column_double(stmt, 3);
        const char *date = (const char *)sqlite3_column_text(stmt, 4);
        int mileage = sqlite3_column_int(stmt, 5);
        
        printf("%-5d %-20s %-30s $%-9.2f %-12s %-10d\n", 
               id, type, desc, cost, date, mileage);
        count++;
    }
    
    if (count == 0) {
        printf("No service records found.\n");
    }
    
    sqlite3_finalize(stmt);
}

/**
 * @brief Edit a service entry
 */
void edit_service_entry() {
    if (currentUserID == -1) {
        printf("\nPlease login first.\n");
        return;
    }
    
    int service_id;
    printf("\nEnter Service ID to edit: ");
    scanf("%d", &service_id);
    
    char new_description[256];
    double new_cost;
    
    printf("New Description: ");
    getchar(); // Clear buffer
    fgets(new_description, sizeof(new_description), stdin);
    new_description[strcspn(new_description, "\n")] = 0;
    
    printf("New Cost: ");
    scanf("%lf", &new_cost);
    
    const char *sql = "UPDATE services SET description = ?, cost = ? "
                      "WHERE id = ? AND user_id = ?;";
    sqlite3_stmt *stmt;
    
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) == SQLITE_OK) {
        sqlite3_bind_text(stmt, 1, new_description, -1, SQLITE_STATIC);
        sqlite3_bind_double(stmt, 2, new_cost);
        sqlite3_bind_int(stmt, 3, service_id);
        sqlite3_bind_int(stmt, 4, currentUserID);
        
        if (sqlite3_step(stmt) == SQLITE_DONE) {
            printf("\nService entry updated successfully!\n");
        } else {
            printf("\nFailed to update service entry.\n");
        }
        sqlite3_finalize(stmt);
    }
}

/**
 * @brief Delete a service entry
 */
void delete_service_entry() {
    if (currentUserID == -1) {
        printf("\nPlease login first.\n");
        return;
    }
    
    int service_id;
    printf("\nEnter Service ID to delete: ");
    scanf("%d", &service_id);
    
    const char *sql = "DELETE FROM services WHERE id = ? AND user_id = ?;";
    sqlite3_stmt *stmt;
    
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) == SQLITE_OK) {
        sqlite3_bind_int(stmt, 1, service_id);
        sqlite3_bind_int(stmt, 2, currentUserID);
        
        if (sqlite3_step(stmt) == SQLITE_DONE) {
            printf("\nService entry deleted successfully!\n");
        } else {
            printf("\nFailed to delete service entry.\n");
        }
        sqlite3_finalize(stmt);
    }
}
