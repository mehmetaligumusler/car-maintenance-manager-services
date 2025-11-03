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

#define MAX_SERVICES 100  /**< Maximum number of service entries */
#define FILENAME "service_history.bin"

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
  newEntry.id = currentID++;
  printf("Enter service date: ");
  scanf("%s", newEntry.date);
  printf("Enter service type: ");
  scanf("%s", newEntry.type);
  printf("Enter service provider: ");
  scanf("%s", newEntry.provider);
  printf("Enter service cost: ");
  scanf("%lf", &newEntry.cost);
  serviceHistory[serviceCount++] = newEntry;
  printf("Service logged successfully.\n");
  save_service_history();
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
      printf("Enter new service type: ");
      scanf("%s", serviceHistory[i].type);
      printf("Enter new service provider: ");
      scanf("%s", serviceHistory[i].provider);
      printf("Enter new service cost: ");
      scanf("%lf", &serviceHistory[i].cost);
      printf("Service entry updated successfully.\n");
      save_service_history();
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

  for (int i = 0; i < serviceCount; i++) {
    if (serviceHistory[i].id == id) {
      // Shift all elements after this one to the left
      for (int j = i; j < serviceCount - 1; j++) {
        serviceHistory[j] = serviceHistory[j + 1];
      }

      serviceCount--;
      printf("Service entry deleted successfully.\n");
      save_service_history();
      return;
    }
  }

  printf("Service entry not found.\n");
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
 * @brief Saves the service history to a binary file.
 */
void save_service_history() {
  FILE *file = fopen(FILENAME, "wb");

  if (!file) {
    perror("Error opening file for writing");
    return;
  }

  fwrite(&serviceCount, sizeof(int), 1, file);
  fwrite(&currentID, sizeof(int), 1, file);
  fwrite(serviceHistory, sizeof(ServiceEntry), serviceCount, file);
  fclose(file);
}

/**
 * @brief Loads the service history from a binary file.
 */
void load_service_history() {
  FILE *file = fopen(FILENAME, "rb");

  if (!file) {
    // File doesn't exist yet, that's okay
    return;
  }

  fread(&serviceCount, sizeof(int), 1, file);
  fread(&currentID, sizeof(int), 1, file);
  fread(serviceHistory, sizeof(ServiceEntry), serviceCount, file);
  fclose(file);
}
