/**
 * @file carmaintenanceapp_simple.cpp
 * @brief Simplified Car Maintenance Application main file with SQLite
 */

#include <stdio.h>
#include <stdlib.h>
#include "carmaintenance_simple.h"
#include "hardening.h"  // Kişi-4: Code Hardening
#include "rasp.h"       // Kişi-5: RASP

/**
 * @brief Main function
 * @return 0 on success
 */
int main() {
    // Kişi-4: Initialize hardening subsystem
    hardening::initialize_hardening();
    
    // Kişi-4: Stack guard protection
    hardening::StackGuard stack_guard;
    
    // Kişi-5: Initialize RASP protections
    if (!rasp::rasp_initialize_global()) {
        fprintf(stderr, "Failed to initialize RASP protections!\n");
        return 1;
    }
    
    rasp::RASPManager& rasp_mgr = rasp::get_global_rasp_manager();
    
    // Kişi-5: Run initial security check
    printf("\n=== Running Security Check ===\n");
    if (!rasp_mgr.run_security_check()) {
        fprintf(stderr, "\nWARNING: Security violations detected!\n");
        fprintf(stderr, "Application may be compromised.\n");
        
        #ifdef NDEBUG  // Release mode
            fprintf(stderr, "Terminating for security reasons...\n");
            return 1;
        #else
            fprintf(stderr, "Debug mode: Continuing despite violations...\n");
        #endif
    }
    
    uint32_t security_score = rasp_mgr.get_security_score();
    printf("\nSecurity Score: %u/100\n", security_score);
    
    // Kişi-4: Verify hardening features
    if (!hardening::verify_hardening_features()) {
        SECURE_LOG_ERROR("Hardening verification failed!");
    }
    
    printf("\n===========================================\n");
    printf("  Car Maintenance Manager - Simple Edition\n");
    printf("  With SQLite Database Support\n");
    printf("  [SECURED BUILD - %s MODE]\n", hardening::get_build_mode());
    printf("  Security Score: %u/100\n", security_score);
    printf("===========================================\n\n");
    
    // Initialize database
    if (!init_database()) {
        fprintf(stderr, "Failed to initialize database. Exiting...\n");
        rasp::rasp_shutdown_global();
        return 1;
    }
    
    // Kişi-5: Periodic security check (every menu iteration)
    // In production, this would run in a background thread
    
    // Display main menu
    main_menu();
    
    // Close database before exiting
    close_database();
    
    // Kişi-5: Final security check
    printf("\n=== Final Security Check ===\n");
    rasp_mgr.run_security_check();
    
    // Kişi-5: Shutdown RASP
    rasp::rasp_shutdown_global();
    
    printf("\nThank you for using Car Maintenance Manager!\n");
    
    return 0;
}
