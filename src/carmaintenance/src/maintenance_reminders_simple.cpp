/**
 * @file maintenance_reminders_simple.cpp
 * @brief Simplified maintenance reminders with SQLite
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "carmaintenance_simple.h"

/**
 * @brief Add a new reminder
 */
void add_reminder() {
    if (currentUserID == -1) {
        printf("\nPlease login first.\n");
        return;
    }
    
    char title[100];
    char description[256];
    char due_date[20];
    int due_mileage;
    
    printf("\n=== Add Maintenance Reminder ===\n");
    printf("Title: ");
    getchar(); // Clear buffer
    fgets(title, sizeof(title), stdin);
    title[strcspn(title, "\n")] = 0;
    
    printf("Description: ");
    fgets(description, sizeof(description), stdin);
    description[strcspn(description, "\n")] = 0;
    
    printf("Due Date (YYYY-MM-DD): ");
    scanf("%19s", due_date);
    
    printf("Due Mileage: ");
    scanf("%d", &due_mileage);
    
    const char *sql = "INSERT INTO reminders (user_id, title, description, due_date, due_mileage) "
                      "VALUES (?, ?, ?, ?, ?);";
    sqlite3_stmt *stmt;
    
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) == SQLITE_OK) {
        sqlite3_bind_int(stmt, 1, currentUserID);
        sqlite3_bind_text(stmt, 2, title, -1, SQLITE_STATIC);
        sqlite3_bind_text(stmt, 3, description, -1, SQLITE_STATIC);
        sqlite3_bind_text(stmt, 4, due_date, -1, SQLITE_STATIC);
        sqlite3_bind_int(stmt, 5, due_mileage);
        
        if (sqlite3_step(stmt) == SQLITE_DONE) {
            printf("\nReminder added successfully!\n");
        } else {
            printf("\nFailed to add reminder.\n");
        }
        sqlite3_finalize(stmt);
    }
}

/**
 * @brief View all reminders
 */
void view_reminders() {
    if (currentUserID == -1) {
        printf("\nPlease login first.\n");
        return;
    }
    
    const char *sql = "SELECT id, title, description, due_date, due_mileage, is_completed "
                      "FROM reminders WHERE user_id = ? ORDER BY due_date ASC;";
    sqlite3_stmt *stmt;
    
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) {
        printf("\nFailed to retrieve reminders.\n");
        return;
    }
    
    sqlite3_bind_int(stmt, 1, currentUserID);
    
    printf("\n=== Maintenance Reminders ===\n");
    printf("%-5s %-20s %-30s %-12s %-10s %-10s\n", 
           "ID", "Title", "Description", "Due Date", "Mileage", "Status");
    printf("--------------------------------------------------------------------------------\n");
    
    int count = 0;
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        int id = sqlite3_column_int(stmt, 0);
        const char *title = (const char *)sqlite3_column_text(stmt, 1);
        const char *desc = (const char *)sqlite3_column_text(stmt, 2);
        const char *due_date = (const char *)sqlite3_column_text(stmt, 3);
        int mileage = sqlite3_column_int(stmt, 4);
        int is_completed = sqlite3_column_int(stmt, 5);
        
        printf("%-5d %-20s %-30s %-12s %-10d %-10s\n", 
               id, title, desc, due_date, mileage, 
               is_completed ? "Done" : "Pending");
        count++;
    }
    
    if (count == 0) {
        printf("No reminders found.\n");
    }
    
    sqlite3_finalize(stmt);
}

/**
 * @brief Edit a reminder
 */
void edit_reminder() {
    if (currentUserID == -1) {
        printf("\nPlease login first.\n");
        return;
    }
    
    int reminder_id;
    printf("\nEnter Reminder ID to edit: ");
    scanf("%d", &reminder_id);
    
    char new_title[100];
    char new_date[20];
    
    printf("New Title: ");
    getchar(); // Clear buffer
    fgets(new_title, sizeof(new_title), stdin);
    new_title[strcspn(new_title, "\n")] = 0;
    
    printf("New Due Date (YYYY-MM-DD): ");
    scanf("%19s", new_date);
    
    const char *sql = "UPDATE reminders SET title = ?, due_date = ? "
                      "WHERE id = ? AND user_id = ?;";
    sqlite3_stmt *stmt;
    
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) == SQLITE_OK) {
        sqlite3_bind_text(stmt, 1, new_title, -1, SQLITE_STATIC);
        sqlite3_bind_text(stmt, 2, new_date, -1, SQLITE_STATIC);
        sqlite3_bind_int(stmt, 3, reminder_id);
        sqlite3_bind_int(stmt, 4, currentUserID);
        
        if (sqlite3_step(stmt) == SQLITE_DONE) {
            printf("\nReminder updated successfully!\n");
        } else {
            printf("\nFailed to update reminder.\n");
        }
        sqlite3_finalize(stmt);
    }
}

/**
 * @brief Delete a reminder
 */
void delete_reminder() {
    if (currentUserID == -1) {
        printf("\nPlease login first.\n");
        return;
    }
    
    int reminder_id;
    printf("\nEnter Reminder ID to delete: ");
    scanf("%d", &reminder_id);
    
    const char *sql = "DELETE FROM reminders WHERE id = ? AND user_id = ?;";
    sqlite3_stmt *stmt;
    
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) == SQLITE_OK) {
        sqlite3_bind_int(stmt, 1, reminder_id);
        sqlite3_bind_int(stmt, 2, currentUserID);
        
        if (sqlite3_step(stmt) == SQLITE_DONE) {
            printf("\nReminder deleted successfully!\n");
        } else {
            printf("\nFailed to delete reminder.\n");
        }
        sqlite3_finalize(stmt);
    }
}
