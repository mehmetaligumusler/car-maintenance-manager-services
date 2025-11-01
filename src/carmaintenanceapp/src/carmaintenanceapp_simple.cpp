/**
 * @file carmaintenanceapp_simple.cpp
 * @brief Simplified Car Maintenance Application main file with SQLite
 */

#include <stdio.h>
#include <stdlib.h>
#include "carmaintenance_simple.h"
#include "hardening.h"  // Kişi-4: Code Hardening

/**
 * @brief Main function
 * @return 0 on success
 */
int main() {
    // Kişi-4: Initialize hardening subsystem
    hardening::initialize_hardening();
    
    // Kişi-4: Stack guard protection
    hardening::StackGuard stack_guard;
    
    // Kişi-4: Verify hardening features
    if (!hardening::verify_hardening_features()) {
        SECURE_LOG_ERROR("Hardening verification failed!");
        // Continue anyway but log the issue
    }
    
    printf("===========================================\n");
    printf("  Car Maintenance Manager - Simple Edition\n");
    printf("  With SQLite Database Support\n");
    printf("  [SECURED BUILD - %s MODE]\n", hardening::get_build_mode());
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
