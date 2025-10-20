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
 * @brief XOR Linked List Node for storing component statuses.
 */
ComponentNode *head = NULL; /**< Head of the XOR linked list */

/**
 * @brief XORs two pointers to obtain the link for XOR Linked List.
 * @param prev Previous node.
 * @param next Next node.
 * @return The XORed result of the two pointers.
 */
ComponentNode *XOR(ComponentNode *prev, ComponentNode *next) {
  return (ComponentNode *)((uintptr_t)prev ^ (uintptr_t)next);
}

/**
 * @brief Adds a new component to the XOR linked list.
 */
void add_component_status() {
  ComponentStatus component;
  printf("Enter component name: ");
  scanf("%49s", component.name);
  printf("Enter component status (e.g., New, Used, Needs Repair): ");
  scanf("%49s", component.status);
  ComponentNode *newNode = (ComponentNode *)malloc(sizeof(ComponentNode));

  if (newNode == NULL) {
    printf("Failed to allocate memory for new component.\n");
    return;
  }

  // Directly copy values
  newNode->data.id = component.id;
  strcpy(newNode->data.name, component.name);
  strcpy(newNode->data.status, component.status);
  newNode->npx = XOR(NULL, head);

  if (head != NULL) {
    ComponentNode *headPrevNpx = XOR(NULL, head->npx);
    head->npx = XOR(newNode, headPrevNpx);
  }

  head = newNode;
  printf("Component '%s' added successfully.\n", component.name);
  save_components_to_file();
}

/**
 * @brief Deletes a component from the XOR linked list by name.
 */
void delete_component_status() {
  char name[50];
  printf("Enter component name to delete: ");
  scanf("%49s", name);
  ComponentNode *curr = head;
  ComponentNode *prev = NULL;
  ComponentNode *next = NULL;

  while (curr != NULL) {
    next = XOR(prev, curr->npx);

    if (strcmp(curr->data.name, name) == 0) {
      if (prev != NULL) {
        prev->npx = XOR(XOR(prev->npx, curr), next);
      }

      if (next != NULL) {
        next->npx = XOR(XOR(next->npx, curr), prev);
      }

      if (curr == head) {
        head = next;
      }

      free(curr);
      printf("Component '%s' deleted successfully.\n", name);
      save_components_to_file();
      return;
    }

    prev = curr;
    curr = next;
  }

  printf("Component not found.\n");
}

/**
 * @brief Updates the status of a component in the XOR linked list by name.
 */
void update_component_status() {
  char name[50];
  char status[50];
  printf("Enter component name to update: ");
  scanf("%49s", name);
  printf("Enter new status: ");
  scanf("%49s", status);
  ComponentNode *curr = head;
  ComponentNode *prev = NULL;
  ComponentNode *next = NULL;

  while (curr != NULL) {
    next = XOR(prev, curr->npx);

    if (strcmp(curr->data.name, name) == 0) {
      strcpy(curr->data.status, status);
      printf("Component '%s' updated successfully.\n", name);
      save_components_to_file();
      return;
    }

    prev = curr;
    curr = next;
  }

  printf("Component not found.\n");
}

/**
 * @brief Views the current statuses of all components in the XOR linked list.
 */
void view_component_status() {
  ComponentNode *curr = head;
  ComponentNode *prev = NULL;
  ComponentNode *next = NULL;
  printf("\nCurrent Component Statuses:\n");

  while (curr != NULL) {
    next = XOR(prev, curr->npx);
    printf("Name: %s, Status: %s\n", curr->data.name, curr->data.status);
    prev = curr;
    curr = next;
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

  ComponentNode *curr = head;
  ComponentNode *prev = NULL;
  ComponentNode *next = NULL;

  while (curr != NULL) {
    next = XOR(prev, curr->npx);
    fwrite(&curr->data, sizeof(ComponentStatus), 1, file);
    prev = curr;
    curr = next;
  }

  fclose(file);
  printf("Components saved to file.\n");
}

/**
 * @brief Loads component statuses from a binary file and populates the XOR linked list.
 */
void load_components_from_file() {
  FILE *file = fopen(COMPONENT_DATA_FILENAME, "rb");

  if (!file) {
    perror("Error opening file");
    return;
  }

  ComponentStatus data;

  while (fread(&data, sizeof(ComponentStatus), 1, file)) {
    ComponentNode *newNode = (ComponentNode *)malloc(sizeof(ComponentNode));

    if (!newNode) {
      printf("Failed to allocate memory for component.\n");
      continue;
    }

    newNode->data = data;
    newNode->npx = XOR(NULL, head);

    if (head != NULL) {
      head->npx = XOR(newNode, XOR(NULL, head->npx));
    }

    head = newNode;
  }

  fclose(file);
  printf("Components loaded from file.\n");
}
