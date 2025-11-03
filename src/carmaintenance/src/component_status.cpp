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

#define MAX_COMPONENTS 100
#define COMPONENT_DATA_FILENAME "component_data.bin"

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
  component.id = currentComponentID++;
  printf("Enter component name: ");
  scanf("%49s", component.name);
  printf("Enter component status (e.g., New, Used, Needs Repair): ");
  scanf("%19s", component.status);
  components[componentCount++] = component;
  printf("Component '%s' added successfully.\n", component.name);
  save_components_to_file();
}

/**
 * @brief Deletes a component from the array by name.
 */
void delete_component_status() {
  char name[50];
  printf("Enter component name to delete: ");
  scanf("%49s", name);

  for (int i = 0; i < componentCount; i++) {
    if (strcmp(components[i].name, name) == 0) {
      // Shift all elements after this one to the left
      for (int j = i; j < componentCount - 1; j++) {
        components[j] = components[j + 1];
      }

      componentCount--;
      printf("Component '%s' deleted successfully.\n", name);
      save_components_to_file();
      return;
    }
  }

  printf("Component not found.\n");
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

  for (int i = 0; i < componentCount; i++) {
    if (strcmp(components[i].name, name) == 0) {
      strcpy(components[i].status, status);
      printf("Component '%s' updated successfully.\n", name);
      save_components_to_file();
      return;
    }
  }

  printf("Component not found.\n");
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
 * @brief Saves the component statuses to a binary file.
 */
void save_components_to_file() {
  FILE *file = fopen(COMPONENT_DATA_FILENAME, "wb");

  if (!file) {
    perror("Error opening file");
    return;
  }

  fwrite(&componentCount, sizeof(int), 1, file);
  fwrite(&currentComponentID, sizeof(int), 1, file);
  fwrite(components, sizeof(ComponentStatus), componentCount, file);
  fclose(file);
}

/**
 * @brief Loads component statuses from a binary file.
 */
void load_components_from_file() {
  FILE *file = fopen(COMPONENT_DATA_FILENAME, "rb");

  if (!file) {
    // File doesn't exist yet, that's okay
    return;
  }

  fread(&componentCount, sizeof(int), 1, file);
  fread(&currentComponentID, sizeof(int), 1, file);
  fread(components, sizeof(ComponentStatus), componentCount, file);
  fclose(file);
}
