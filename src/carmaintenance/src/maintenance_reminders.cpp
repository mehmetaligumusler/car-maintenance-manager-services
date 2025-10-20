/**
 * @file maintenance_reminders.cpp
 * @brief Maintenance reminder functions for the Car Maintenance System.
 *
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "carmaintenance.h"

#define MAX_REMINDERS 100  /**< Maximum number of reminders */
#define REMINDERS_FILENAME "maintenance_reminders.bin"

/**
 * @brief Structure for a maintenance reminder.
 */
typedef struct {
  int id;                /**< Unique identifier */
  char description[50];  /**< Description of the reminder */
  int priority;          /**< Priority level (e.g., based on mileage or date) */
} Reminder;

/** Array for reminders organized in a Min Heap structure and a counter */
Reminder reminderHeap[MAX_REMINDERS];
int reminderCount = 0;        /**< Current count of reminders */
int currentReminderID = 1;    /**< Starting unique identifier for reminders */

/**
 * @brief Adjusts the heap upwards to maintain Min Heap properties.
 * @param index Index of the element to heapify up.
 */
void heapifyUp(int index);

/**
 * @brief Adjusts the heap downwards to maintain Min Heap properties.
 * @param index Index of the element to heapify down.
 */
void heapifyDown(int index);

/**
 * @brief Saves all reminders to a binary file.
 */
void save_reminders_to_file();

/**
 * @brief Loads all reminders from a binary file.
 */
void load_reminders_from_file();

/**
 * @brief Adds a new reminder to the Min Heap.
 */
void add_reminder() {
  if (reminderCount >= MAX_REMINDERS) {
    printf("Reminder list is full.\n");
    return;
  }

  Reminder newReminder;
  newReminder.id = currentReminderID++;
  printf("Enter reminder description: ");
  scanf(" %[^\n]s", newReminder.description);
  printf("Enter reminder priority (e.g., mileage or date): ");
  scanf("%d", &newReminder.priority);
  reminderHeap[reminderCount] = newReminder;
  heapifyUp(reminderCount);
  reminderCount++;
  printf("Reminder added successfully.\n");
  save_reminders_to_file();  // Save new reminder to file
}

/**
 * @brief Moves a reminder upwards in the Min Heap to maintain heap order.
 * @param index The index of the element to move up.
 */
void heapifyUp(int index) {
  while (index > 0) {
    int parentIndex = (index - 1) / 2;

    if (reminderHeap[index].priority >= reminderHeap[parentIndex].priority) {
      break;
    }

    Reminder temp = reminderHeap[index];
    reminderHeap[index] = reminderHeap[parentIndex];
    reminderHeap[parentIndex] = temp;
    index = parentIndex;
  }
}

/**
 * @brief Moves a reminder downwards in the Min Heap to maintain heap order.
 * @param index The index of the element to move down.
 */
void heapifyDown(int index) {
  while (2 * index + 1 < reminderCount) {
    int leftChild = 2 * index + 1;
    int rightChild = 2 * index + 2;
    int minIndex = leftChild;

    if (rightChild < reminderCount && reminderHeap[rightChild].priority < reminderHeap[leftChild].priority) {
      minIndex = rightChild;
    }

    if (reminderHeap[index].priority <= reminderHeap[minIndex].priority) {
      break;
    }

    Reminder temp = reminderHeap[index];
    reminderHeap[index] = reminderHeap[minIndex];
    reminderHeap[minIndex] = temp;
    index = minIndex;
  }
}

/**
 * @brief Displays all reminders in the Min Heap.
 */
void view_reminders() {
  if (reminderCount == 0) {
    printf("No reminders available.\n");
    return;
  }

  printf("\n--- Maintenance Reminders ---\n");

  for (int i = 0; i < reminderCount; i++) {
    printf("ID: %d, Description: %s, Priority: %d\n", reminderHeap[i].id, reminderHeap[i].description, reminderHeap[i].priority);
  }
}

/**
 * @brief Edits a reminder based on its ID.
 */
void edit_reminder() {
  int id;
  printf("Enter the ID of the reminder to edit: ");
  scanf("%d", &id);

  for (int i = 0; i < reminderCount; i++) {
    if (reminderHeap[i].id == id) {
      printf("Enter new description: ");
      scanf(" %[^\n]s", reminderHeap[i].description);
      printf("Enter new priority: ");
      scanf("%d", &reminderHeap[i].priority);
      heapifyUp(i);
      heapifyDown(i);
      printf("Reminder updated successfully.\n");
      save_reminders_to_file();  // Save changes to file
      return;
    }
  }

  printf("Reminder not found.\n");
}

/**
 * @brief Deletes a reminder based on its ID.
 */
void delete_reminder() {
  int id;
  printf("Enter the ID of the reminder to delete: ");
  scanf("%d", &id);
  int index = -1;

  for (int i = 0; i < reminderCount; i++) {
    if (reminderHeap[i].id == id) {
      index = i;
      break;
    }
  }

  if (index == -1) {
    printf("Reminder not found.\n");
    return;
  }

  reminderHeap[index] = reminderHeap[--reminderCount];
  heapifyUp(index);
  heapifyDown(index);
  printf("Reminder deleted successfully.\n");
  save_reminders_to_file();  // Save changes to file
}

/**
 * @brief Saves all reminders to a binary file.
 */
void save_reminders_to_file() {
  FILE *file = fopen(REMINDERS_FILENAME, "wb");

  if (!file) {
    perror("Error opening file for writing");
    return;
  }

  fwrite(reminderHeap, sizeof(Reminder), reminderCount, file);
  fclose(file);
}

/**
 * @brief Loads all reminders from a binary file.
 */
void load_reminders_from_file() {
  FILE *file = fopen(REMINDERS_FILENAME, "rb");

  if (!file) {
    perror("Error opening file for reading");
    return;
  }

  reminderCount = fread(reminderHeap, sizeof(Reminder), MAX_REMINDERS, file);
  fclose(file);

  // Update unique ID
  for (int i = 0; i < reminderCount; i++) {
    if (reminderHeap[i].id >= currentReminderID) {
      currentReminderID = reminderHeap[i].id + 1;
    }
  }
}
