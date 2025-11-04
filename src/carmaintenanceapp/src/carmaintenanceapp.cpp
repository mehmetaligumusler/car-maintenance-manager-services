/**
 * @file carmaintenanceapp.cpp
 * @brief Car Maintenance Application main file
 *
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "carmaintenance.h"
#include "rasp.h"
#include "codeObfuscation.h"


/**
 * @brief Main function that initializes the application and displays the main menu.
 * @return Returns 0 upon successful execution.
 */
int main() {
  // Initialize RASP (Runtime Application Self-Protection) first
  RaspStatus rasp_status = rasp_initialize();
  if (rasp_status != RASP_STATUS_OK) {
    printf("SECURITY CRITICAL: RASP initialization failed! Status: %s\n", 
           rasp_status_to_string(rasp_status));
    printf("Application terminated for security reasons.\n");
    return 1;
  }
  
  // Perform comprehensive security check
  rasp_status = rasp_perform_security_check();
  if (rasp_status != RASP_STATUS_OK) {
    printf("SECURITY CRITICAL: Security threats detected! Status: %s\n",
           rasp_status_to_string(rasp_status));
    printf("Threat Level: %d\n", rasp_get_threat_level());
    rasp_shutdown();
    return 1;
  }
  
  // Initialize device security first
  printf("=== Car Maintenance Application - Secure Version %d.%d.%d ===\n", 
         APP_VERSION_MAJOR, APP_VERSION_MINOR, APP_VERSION_PATCH);
  
  if (!init_device_security()) {
    printf("SECURITY ERROR: Device security validation failed! Application terminated.\n");
    rasp_shutdown();
    return 1;
  }
  
  // Veritabanını başlat
  if (!init_database()) {
    printf("HATA: Veritabanı başlatılamadı! Program sonlandırılıyor.\n");
    cleanup_device_security();
    return 1;
  }
  
  // Tüm verileri veritabanından yükle
  load_users_from_file();
  load_components_from_file();
  load_service_history();
  load_reminders_from_file();
  load_fuel_records_from_file();
  load_expenses_from_file();
  load_diagnostic_data();
  
  // Ana menüyü göster
  main_menu();
  
  // Perform final security check before exit
  rasp_status = rasp_perform_security_check();
  if (rasp_status != RASP_STATUS_OK) {
    printf("\nSECURITY WARNING: Security threats detected during execution!\n");
    printf("Status: %s, Threat Level: %d\n", 
           rasp_status_to_string(rasp_status), rasp_get_threat_level());
  }
  
  // Veritabanını kapat
  close_database();
  
  // Cleanup device security
  cleanup_device_security();
  
  // Shutdown RASP
  rasp_shutdown();
  
  return 0;
}
