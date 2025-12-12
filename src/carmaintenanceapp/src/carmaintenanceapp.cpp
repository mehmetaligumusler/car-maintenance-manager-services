/**
 * @file carmaintenanceapp.cpp
 * @brief Car Maintenance Application main file
 * 
 * Security Features:
 * - RASP (Runtime Application Self-Protection)
 * - Code Obfuscation
 * - Secure Logging
 * - Device Security Validation
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "carmaintenance.h"
#include "rasp.h"
#include "codeObfuscation.h"
#include "secureMemory.h"


/**
 * @brief Main function that initializes the application and displays the main menu.
 * @return Returns 0 upon successful execution.
 */
int main() {
  OBFUSCATED_FUNCTION_ENTRY();
  
  SECURE_LOG("Application starting - initializing security systems");
  
  // Initialize RASP (Runtime Application Self-Protection) first
  RaspStatus rasp_status = rasp_initialize();
  OBFUSCATED_IF(rasp_status != RASP_STATUS_OK) {
    SECURE_LOG_ERROR("RASP initialization failed! Status: %d", rasp_status);
    printf("SECURITY CRITICAL: RASP initialization failed! Status: %s\n", 
           rasp_status_to_string(rasp_status));
    printf("Application terminated for security reasons.\n");
    OBFUSCATED_FUNCTION_EXIT();
    return 1;
  }
  
  SECURE_LOG("RASP initialized successfully");
  
  // Perform comprehensive security check
  rasp_status = rasp_perform_security_check();
  OBFUSCATED_IF(rasp_status != RASP_STATUS_OK) {
    SECURE_LOG_ERROR("Security threats detected! Status: %d, Threat Level: %d",
                     rasp_status, rasp_get_threat_level());
    printf("SECURITY CRITICAL: Security threats detected! Status: %s\n",
           rasp_status_to_string(rasp_status));
    printf("Threat Level: %d\n", rasp_get_threat_level());
    rasp_shutdown();
    OBFUSCATED_FUNCTION_EXIT();
    return 1;
  }
  
  SECURE_LOG("Initial security check passed");
  
  // Initialize device security first
  printf("=== Car Maintenance Application - Secure Version %d.%d.%d ===\n", 
         APP_VERSION_MAJOR, APP_VERSION_MINOR, APP_VERSION_PATCH);
  
  OBFUSCATED_IF(!init_device_security()) {
    SECURE_LOG_ERROR("Device security validation failed");
    printf("SECURITY ERROR: Device security validation failed! Application terminated.\n");
    rasp_shutdown();
    OBFUSCATED_FUNCTION_EXIT();
    return 1;
  }
  
  SECURE_LOG("Device security validation passed");
  
  // Veritabanını başlat
  OBFUSCATED_IF(!init_database()) {
    SECURE_LOG_ERROR("Database initialization failed");
    printf("HATA: Veritabanı başlatılamadı! Program sonlandırılıyor.\n");
    cleanup_device_security();
    OBFUSCATED_FUNCTION_EXIT();
    return 1;
  }
  
  SECURE_LOG("Database initialized successfully");
  
  // Tüm verileri veritabanından yükle
  load_users_from_file();
  load_components_from_file();
  load_service_history();
  load_reminders_from_file();
  load_fuel_records_from_file();
  load_expenses_from_file();
  load_diagnostic_data();
  
  SECURE_LOG("All data loaded from database");
  
  // Ana menüyü göster
  main_menu();
  
  // Perform final security check before exit
  rasp_status = rasp_perform_security_check();
  OBFUSCATED_IF(rasp_status != RASP_STATUS_OK) {
    SECURE_LOG_ERROR("Security threats detected during execution! Status: %d", rasp_status);
    printf("\nSECURITY WARNING: Security threats detected during execution!\n");
    printf("Status: %s, Threat Level: %d\n", 
           rasp_status_to_string(rasp_status), rasp_get_threat_level());
  }
  
  SECURE_LOG("Shutting down application");
  
  // Veritabanını kapat
  close_database();
  
  // Cleanup device security
  cleanup_device_security();
  
  // Shutdown RASP
  rasp_shutdown();
  
  SECURE_LOG("Application shutdown complete");
  OBFUSCATED_FUNCTION_EXIT();
  
  return 0;
}
