/**
 * @file fuel_efficiency_simple.cpp
 * @brief Simplified fuel efficiency tracking with SQLite
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "carmaintenance_simple.h"

/**
 * @brief Add a fuel record
 */
void add_fuel_record() {
    if (currentUserID == -1) {
        printf("\nPlease login first.\n");
        return;
    }
    
    char date[20];
    int mileage;
    double liters;
    double cost;
    
    printf("\n=== Add Fuel Record ===\n");
    printf("Date (YYYY-MM-DD): ");
    scanf("%19s", date);
    
    printf("Mileage: ");
    scanf("%d", &mileage);
    
    printf("Liters: ");
    scanf("%lf", &liters);
    
    printf("Cost: ");
    scanf("%lf", &cost);
    
    const char *sql = "INSERT INTO fuel_records (user_id, date, mileage, liters, cost) "
                      "VALUES (?, ?, ?, ?, ?);";
    sqlite3_stmt *stmt;
    
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) == SQLITE_OK) {
        sqlite3_bind_int(stmt, 1, currentUserID);
        sqlite3_bind_text(stmt, 2, date, -1, SQLITE_STATIC);
        sqlite3_bind_int(stmt, 3, mileage);
        sqlite3_bind_double(stmt, 4, liters);
        sqlite3_bind_double(stmt, 5, cost);
        
        if (sqlite3_step(stmt) == SQLITE_DONE) {
            printf("\nFuel record added successfully!\n");
        } else {
            printf("\nFailed to add fuel record.\n");
        }
        sqlite3_finalize(stmt);
    }
}

/**
 * @brief Generate fuel efficiency report
 */
void generate_fuel_efficiency_report() {
    if (currentUserID == -1) {
        printf("\nPlease login first.\n");
        return;
    }
    
    const char *sql = "SELECT date, mileage, liters, cost "
                      "FROM fuel_records WHERE user_id = ? ORDER BY date DESC;";
    sqlite3_stmt *stmt;
    
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) {
        printf("\nFailed to retrieve fuel records.\n");
        return;
    }
    
    sqlite3_bind_int(stmt, 1, currentUserID);
    
    printf("\n=== Fuel Efficiency Report ===\n");
    printf("%-12s %-10s %-10s %-10s %-15s\n", 
           "Date", "Mileage", "Liters", "Cost", "Cost/Liter");
    printf("---------------------------------------------------------------\n");
    
    int prev_mileage = -1;
    double prev_liters = 0;
    int count = 0;
    double total_liters = 0;
    double total_cost = 0;
    
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        const char *date = (const char *)sqlite3_column_text(stmt, 0);
        int mileage = sqlite3_column_int(stmt, 1);
        double liters = sqlite3_column_double(stmt, 2);
        double cost = sqlite3_column_double(stmt, 3);
        double cost_per_liter = (liters > 0) ? cost / liters : 0;
        
        printf("%-12s %-10d %-10.2f $%-9.2f $%-14.2f\n", 
               date, mileage, liters, cost, cost_per_liter);
        
        total_liters += liters;
        total_cost += cost;
        count++;
        
        // Calculate consumption (km/L) if we have previous record
        if (prev_mileage > 0 && prev_liters > 0) {
            int distance = prev_mileage - mileage;
            double consumption = (double)distance / prev_liters;
            printf("  -> Consumption: %.2f km/L\n", consumption);
        }
        
        prev_mileage = mileage;
        prev_liters = liters;
    }
    
    if (count == 0) {
        printf("No fuel records found.\n");
    } else {
        printf("---------------------------------------------------------------\n");
        printf("Total Records: %d\n", count);
        printf("Total Liters: %.2f L\n", total_liters);
        printf("Total Cost: $%.2f\n", total_cost);
        printf("Average Cost/Liter: $%.2f\n", 
               total_liters > 0 ? total_cost / total_liters : 0);
    }
    
    sqlite3_finalize(stmt);
}
