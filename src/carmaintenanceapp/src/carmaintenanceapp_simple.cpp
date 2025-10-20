/**
 * @file carmaintenanceapp_simple.cpp
 * @brief Simplified Car Maintenance Application main file with SQLite
 */

#include <stdio.h>
#include <stdlib.h>
#include "carmaintenance_simple.h"

/**
 * @brief Main function
 * @return 0 on success
 */
int main() {
    printf("===========================================\n");
    printf("  Car Maintenance Manager - Simple Edition\n");
    printf("  With SQLite Database Support\n");
    printf("===========================================\n\n");
    
    // Initialize database
    if (!init_database()) {
        fprintf(stderr, "Failed to initialize database. Exiting...\n");
        return 1;
    }
    
    // Display main menu
    main_menu();
    
    // Close database before exiting
    close_database();
    
    printf("\nThank you for using Car Maintenance Manager!\n");
    
    return 0;
}
