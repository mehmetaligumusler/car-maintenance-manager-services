/**
 * @file carmaintenanceapp.cpp
 * @brief Car Maintenance Application main file
 *
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "carmaintenance.h"


/**
 * @brief Main function that initializes the application and displays the main menu.
 * @return Returns 0 upon successful execution.
 */
int main() {
  // Initialize device security first
  printf("=== Car Maintenance Application - Secure Version %d.%d.%d ===\n", 
         APP_VERSION_MAJOR, APP_VERSION_MINOR, APP_VERSION_PATCH);
  
  if (!init_device_security()) {
    printf("SECURITY ERROR: Device security validation failed! Application terminated.\n");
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
  
  // Veritabanını kapat
  close_database();
  
  // Cleanup device security
  cleanup_device_security();
  
  return 0;
}
