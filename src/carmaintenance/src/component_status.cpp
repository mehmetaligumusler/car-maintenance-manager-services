/**
 * @file component_status.cpp
 * @brief Component status management functions for the car maintenance system.
 *
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "carmaintenance.h"
#include "database.h"

#define MAX_COMPONENTS 100

/**
 * @brief Array to store component statuses.
 */
ComponentStatus components[MAX_COMPONENTS];
int componentCount = 0;  /**< Current count of components */
int currentComponentID = 1; /**< Starting unique ID for components */

/**
 * @brief Adds a new component to the array.
 */
void add_component_status() {
  if (componentCount >= MAX_COMPONENTS) {
    printf("Component list is full.\n");
    return;
  }

  ComponentStatus component;
  printf("Enter component name: ");
  scanf("%49s", component.name);
  printf("Enter component status (e.g., New, Used, Needs Repair): ");
  scanf("%19s", component.status);
  
  // Add to database
  int id = db_add_component(component.name, component.status);
  if (id < 0) {
    printf("Failed to add component to database.\n");
    return;
  }
  
  component.id = id;
  components[componentCount++] = component;
  printf("Component '%s' added successfully.\n", component.name);
}

/**
 * @brief Deletes a component from the array by name.
 */
void delete_component_status() {
  char name[50];
  printf("Enter component name to delete: ");
  scanf("%49s", name);

  // Delete from database
  if (!db_delete_component(name)) {
    printf("Component not found or failed to delete.\n");
    return;
  }

  // Also delete from memory
  for (int i = 0; i < componentCount; i++) {
    if (strcmp(components[i].name, name) == 0) {
      // Shift all elements after this one to the left
      for (int j = i; j < componentCount - 1; j++) {
        components[j] = components[j + 1];
      }

      componentCount--;
      printf("Component '%s' deleted successfully.\n", name);
      return;
    }
  }
}

/**
 * @brief Updates the status of a component in the array by name.
 */
void update_component_status() {
  char name[50];
  char status[20];
  printf("Enter component name to update: ");
  scanf("%49s", name);
  printf("Enter new status: ");
  scanf("%19s", status);

  // Update in database
  if (!db_update_component(name, status)) {
    printf("Component not found or failed to update.\n");
    return;
  }

  // Also update in memory
  for (int i = 0; i < componentCount; i++) {
    if (strcmp(components[i].name, name) == 0) {
      strcpy(components[i].status, status);
      printf("Component '%s' updated successfully.\n", name);
      return;
    }
  }
}

/**
 * @brief Views the current statuses of all components.
 */
void view_component_status() {
  if (componentCount == 0) {
    printf("\nNo components available.\n");
    return;
  }

  printf("\nCurrent Component Statuses:\n");

  for (int i = 0; i < componentCount; i++) {
    printf("ID: %d, Name: %s, Status: %s\n", components[i].id, components[i].name, components[i].status);
  }
}

/**
 * @brief Saves the component statuses to database (deprecated - no longer used).
 */
void save_components_to_file() {
  // No longer using binary files, SQLite saves automatically
  // This function kept for backward compatibility
}

/**
 * @brief Loads component statuses from database.
 */
void load_components_from_file() {
  // Load components from database
  componentCount = db_load_components(components, MAX_COMPONENTS);
  
  // Set currentComponentID to one more than the last ID
  if (componentCount > 0) {
    int maxId = 0;
    for (int i = 0; i < componentCount; i++) {
      if (components[i].id > maxId) {
        maxId = components[i].id;
      }
    }
    currentComponentID = maxId + 1;
  }
}
