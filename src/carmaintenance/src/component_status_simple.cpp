/**
 * @file component_status_simple.cpp
 * @brief Simplified component status tracking with SQLite
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "carmaintenance_simple.h"

/**
 * @brief Add a component status
 */
void add_component_status() {
    if (currentUserID == -1) {
        printf("\nPlease login first.\n");
        return;
    }
    
    char component_name[100];
    char status[50];
    char last_checked[20];
    
    printf("\n=== Add Component Status ===\n");
    printf("Component Name (e.g., Battery, Brake Pads): ");
    getchar(); // Clear buffer
    fgets(component_name, sizeof(component_name), stdin);
    component_name[strcspn(component_name, "\n")] = 0;
    
    printf("Status (e.g., Good, Fair, Poor, Needs Replacement): ");
    fgets(status, sizeof(status), stdin);
    status[strcspn(status, "\n")] = 0;
    
    printf("Last Checked Date (YYYY-MM-DD): ");
    scanf("%19s", last_checked);
    
    const char *sql = "INSERT INTO components (user_id, component_name, status, last_checked) "
                      "VALUES (?, ?, ?, ?);";
    sqlite3_stmt *stmt;
    
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) == SQLITE_OK) {
        sqlite3_bind_int(stmt, 1, currentUserID);
        sqlite3_bind_text(stmt, 2, component_name, -1, SQLITE_STATIC);
        sqlite3_bind_text(stmt, 3, status, -1, SQLITE_STATIC);
        sqlite3_bind_text(stmt, 4, last_checked, -1, SQLITE_STATIC);
        
        if (sqlite3_step(stmt) == SQLITE_DONE) {
            printf("\nComponent status added successfully!\n");
        } else {
            printf("\nFailed to add component status.\n");
        }
        sqlite3_finalize(stmt);
    }
}

/**
 * @brief View all component statuses
 */
void view_component_status() {
    if (currentUserID == -1) {
        printf("\nPlease login first.\n");
        return;
    }
    
    const char *sql = "SELECT id, component_name, status, last_checked "
                      "FROM components WHERE user_id = ? ORDER BY last_checked DESC;";
    sqlite3_stmt *stmt;
    
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) {
        printf("\nFailed to retrieve component statuses.\n");
        return;
    }
    
    sqlite3_bind_int(stmt, 1, currentUserID);
    
    printf("\n=== Component Status ===\n");
    printf("%-5s %-25s %-20s %-15s\n", 
           "ID", "Component", "Status", "Last Checked");
    printf("-------------------------------------------------------------------\n");
    
    int count = 0;
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        int id = sqlite3_column_int(stmt, 0);
        const char *name = (const char *)sqlite3_column_text(stmt, 1);
        const char *status = (const char *)sqlite3_column_text(stmt, 2);
        const char *checked = (const char *)sqlite3_column_text(stmt, 3);
        
        printf("%-5d %-25s %-20s %-15s\n", id, name, status, checked);
        count++;
    }
    
    if (count == 0) {
        printf("No component status records found.\n");
    }
    
    sqlite3_finalize(stmt);
}

/**
 * @brief Update a component status
 */
void update_component_status() {
    if (currentUserID == -1) {
        printf("\nPlease login first.\n");
        return;
    }
    
    int component_id;
    printf("\nEnter Component ID to update: ");
    scanf("%d", &component_id);
    
    char new_status[50];
    char new_date[20];
    
    printf("New Status: ");
    getchar(); // Clear buffer
    fgets(new_status, sizeof(new_status), stdin);
    new_status[strcspn(new_status, "\n")] = 0;
    
    printf("Last Checked Date (YYYY-MM-DD): ");
    scanf("%19s", new_date);
    
    const char *sql = "UPDATE components SET status = ?, last_checked = ? "
                      "WHERE id = ? AND user_id = ?;";
    sqlite3_stmt *stmt;
    
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) == SQLITE_OK) {
        sqlite3_bind_text(stmt, 1, new_status, -1, SQLITE_STATIC);
        sqlite3_bind_text(stmt, 2, new_date, -1, SQLITE_STATIC);
        sqlite3_bind_int(stmt, 3, component_id);
        sqlite3_bind_int(stmt, 4, currentUserID);
        
        if (sqlite3_step(stmt) == SQLITE_DONE) {
            printf("\nComponent status updated successfully!\n");
        } else {
            printf("\nFailed to update component status.\n");
        }
        sqlite3_finalize(stmt);
    }
}

/**
 * @brief Delete a component status
 */
void delete_component_status() {
    if (currentUserID == -1) {
        printf("\nPlease login first.\n");
        return;
    }
    
    int component_id;
    printf("\nEnter Component ID to delete: ");
    scanf("%d", &component_id);
    
    const char *sql = "DELETE FROM components WHERE id = ? AND user_id = ?;";
    sqlite3_stmt *stmt;
    
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) == SQLITE_OK) {
        sqlite3_bind_int(stmt, 1, component_id);
        sqlite3_bind_int(stmt, 2, currentUserID);
        
        if (sqlite3_step(stmt) == SQLITE_DONE) {
            printf("\nComponent status deleted successfully!\n");
        } else {
            printf("\nFailed to delete component status.\n");
        }
        sqlite3_finalize(stmt);
    }
}
