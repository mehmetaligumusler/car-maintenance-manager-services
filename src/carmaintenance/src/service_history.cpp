/**
 * @file service_history.cpp
 * @brief Service history logging and management functions.
 *
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "carmaintenance.h"
#include "database.h"

#define MAX_SERVICES 100  /**< Maximum number of service entries */

/**
 * @brief Structure for a service entry.
 */
typedef struct {
  int id;           /**< Unique identifier */
  char date[15];    /**< Date of the service */
  char type[20];    /**< Type of service */
  char provider[20];/**< Service provider */
  double cost;      /**< Cost of the service */
} ServiceEntry;

ServiceEntry serviceHistory[MAX_SERVICES]; /**< Array to store service entries */
int serviceCount = 0;                      /**< Current count of service entries */
int currentID = 1;                         /**< Starting unique ID for service entries */

/**
 * @brief Logs a new service entry.
 */
void log_service() {
  if (serviceCount >= MAX_SERVICES) {
    printf("Service history is full.\n");
    return;
  }

  ServiceEntry newEntry;
  memset(&newEntry, 0, sizeof(newEntry));

  char buffer[64];

  printf("Enter service date: ");
  if (!fgets(buffer, sizeof(buffer), stdin)) {
    printf("Invalid service date.\n");
    return;
  }
  buffer[strcspn(buffer, "\r\n")] = '\0';
  if (buffer[0] == '\0') {
    printf("Invalid service date.\n");
    return;
  }
  strncpy(newEntry.date, buffer, sizeof(newEntry.date) - 1);
  newEntry.date[sizeof(newEntry.date) - 1] = '\0';

  printf("Enter service type: ");
  if (!fgets(buffer, sizeof(buffer), stdin)) {
    printf("Invalid service type.\n");
    return;
  }
  buffer[strcspn(buffer, "\r\n")] = '\0';
  if (buffer[0] == '\0') {
    printf("Invalid service type.\n");
    return;
  }
  strncpy(newEntry.type, buffer, sizeof(newEntry.type) - 1);
  newEntry.type[sizeof(newEntry.type) - 1] = '\0';

  printf("Enter service provider: ");
  if (!fgets(buffer, sizeof(buffer), stdin)) {
    printf("Invalid service provider.\n");
    return;
  }
  buffer[strcspn(buffer, "\r\n")] = '\0';
  if (buffer[0] == '\0') {
    printf("Invalid service provider.\n");
    return;
  }
  strncpy(newEntry.provider, buffer, sizeof(newEntry.provider) - 1);
  newEntry.provider[sizeof(newEntry.provider) - 1] = '\0';

  printf("Enter service cost: ");
  if (!fgets(buffer, sizeof(buffer), stdin)) {
    printf("Invalid service cost.\n");
    return;
  }
  buffer[strcspn(buffer, "\r\n")] = '\0';
  if (buffer[0] == '\0') {
    printf("Invalid service cost.\n");
    return;
  }

  char *endPtr = NULL;
  newEntry.cost = strtod(buffer, &endPtr);
  if (endPtr == buffer || *endPtr != '\0') {
    printf("Invalid service cost.\n");
    return;
  }
  
  // Add to database
  int id = db_add_service(newEntry.date, newEntry.type, newEntry.provider, newEntry.cost);
  if (id < 0) {
    printf("Failed to add service to database.\n");
    return;
  }
  
  newEntry.id = id;
  serviceHistory[serviceCount++] = newEntry;
  printf("Service logged successfully.\n");
}

/**
 * @brief Edits a service entry by ID.
 */
void edit_service_entry() {
  int id;
  printf("Enter the ID of the service to edit: ");
  scanf("%d", &id);

  for (int i = 0; i < serviceCount; i++) {
    if (serviceHistory[i].id == id) {
      char type[20], provider[20];
      double cost;
      printf("Enter new service type: ");
      scanf("%s", type);
      printf("Enter new service provider: ");
      scanf("%s", provider);
      printf("Enter new service cost: ");
      scanf("%lf", &cost);
      
      // Update in database
      if (!db_update_service(id, type, provider, cost)) {
        printf("Failed to update service in database.\n");
        return;
      }
      
      // Also update in memory
      strcpy(serviceHistory[i].type, type);
      strcpy(serviceHistory[i].provider, provider);
      serviceHistory[i].cost = cost;
      printf("Service entry updated successfully.\n");
      return;
    }
  }

  printf("Service entry not found.\n");
}

/**
 * @brief Deletes a service entry by ID.
 */
void delete_service_entry() {
  int id;
  printf("Enter the ID of the service to delete: ");
  scanf("%d", &id);

  // Delete from database
  if (!db_delete_service(id)) {
    printf("Service entry not found or failed to delete.\n");
    return;
  }

  // Also delete from memory
  for (int i = 0; i < serviceCount; i++) {
    if (serviceHistory[i].id == id) {
      // Shift all elements after this one to the left
      for (int j = i; j < serviceCount - 1; j++) {
        serviceHistory[j] = serviceHistory[j + 1];
      }

      serviceCount--;
      printf("Service entry deleted successfully.\n");
      return;
    }
  }
}

/**
 * @brief Displays the entire service history.
 */
void view_service_history() {
  if (serviceCount == 0) {
    printf("No service history available.\n");
    return;
  }

  printf("\n--- Service History ---\n");

  for (int i = 0; i < serviceCount; i++) {
    printf("ID: %d, Date: %s, Type: %s, Provider: %s, Cost: %.2f\n",
           serviceHistory[i].id, serviceHistory[i].date, serviceHistory[i].type,
           serviceHistory[i].provider, serviceHistory[i].cost);
  }
}

/**
 * @brief Saves the service history to database (deprecated - no longer used).
 */
void save_service_history() {
  // No longer using binary files, SQLite saves automatically
  // This function kept for backward compatibility
}

/**
 * @brief Loads the service history from database.
 */
void load_service_history() {
  // Load services from database
  serviceCount = db_load_services(serviceHistory, MAX_SERVICES);
  
  // Set currentID to one more than the last ID
  if (serviceCount > 0) {
    int maxId = 0;
    for (int i = 0; i < serviceCount; i++) {
      if (serviceHistory[i].id > maxId) {
        maxId = serviceHistory[i].id;
      }
    }
    currentID = maxId + 1;
  }
}
