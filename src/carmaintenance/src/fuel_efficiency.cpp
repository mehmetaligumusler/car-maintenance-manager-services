/**
 * @file fuel_efficiency.cpp
 * @brief Fuel efficiency tracking functionality.
 *
 */

#include <stdio.h>
#include <stdlib.h>
#include "carmaintenance.h"

#define MAX_RECORDS 100  /**< Maximum length of the queue */
#define FUEL_EFFICIENCY_FILENAME "fuel_efficiency.bin"

/**
 * @brief Structure for a fuel efficiency record.
 */
typedef struct {
  int id;                /**< Unique identifier */
  double distance;       /**< Distance covered (in km) */
  double fuel;           /**< Fuel consumed (in liters) */
} FuelRecord;

/** Queue structure for storing fuel efficiency records */
FuelRecord fuelQueue[MAX_RECORDS];
int front = 0;      /**< Front of the queue */
int rear = -1;      /**< Rear of the queue */
int fuelRecordCount = 0;   /**< Current length of the queue */
int currentFuelID = 1;     /**< Starting unique identifier */

/**
 * @brief Adds a record to the queue.
 * @param record The fuel record to add.
 */
void enqueue(FuelRecord record);

/**
 * @brief Removes a record from the queue.
 * @return The removed fuel record.
 */
FuelRecord dequeue();

/**
 * @brief Saves all fuel records to a binary file.
 */
void save_fuel_records_to_file();

/**
 * @brief Loads all fuel records from a binary file.
 */
void load_fuel_records_from_file();

/**
 * @brief Adds a new fuel efficiency record.
 */
void add_fuel_record() {
  if (fuelRecordCount >= MAX_RECORDS) {
    printf("Fuel record list is full. Removing the oldest record...\n");
    dequeue();  // Remove the oldest record if the queue is full
  }

  FuelRecord newRecord;
  newRecord.id = currentFuelID++;
  printf("Enter distance covered (in km): ");
  scanf("%lf", &newRecord.distance);
  printf("Enter fuel consumed (in liters): ");
  scanf("%lf", &newRecord.fuel);
  enqueue(newRecord);  // Add the new record to the queue
  printf("Fuel record added successfully.\n");
  save_fuel_records_to_file();  // Save to file
}

/**
 * @brief Adds a fuel record to the queue.
 * @param record The fuel record to add.
 */
void enqueue(FuelRecord record) {
  rear = (rear + 1) % MAX_RECORDS;
  fuelQueue[rear] = record;
  fuelRecordCount++;
}

/**
 * @brief Removes a fuel record from the queue.
 * @return The removed fuel record.
 */
FuelRecord dequeue() {
  FuelRecord removedRecord = fuelQueue[front];
  front = (front + 1) % MAX_RECORDS;
  fuelRecordCount--;
  return removedRecord;
}

/**
 * @brief Generates a report of total and average fuel efficiency.
 */
void generate_fuel_efficiency_report() {
  if (fuelRecordCount == 0) {
    return;
  }

  double totalDistance = 0, totalFuel = 0;
  int index = front;

  for (int i = 0; i < fuelRecordCount; i++) {
    totalDistance += fuelQueue[index].distance;
    totalFuel += fuelQueue[index].fuel;
    index = (index + 1) % MAX_RECORDS;
  }

  printf("Total Distance: %.2f km\n", totalDistance);
  printf("Total Fuel Consumed: %.2f liters\n", totalFuel);

  if (totalFuel > 0) {
    printf("Average Fuel Efficiency: %.2f km per liter\n", totalDistance / totalFuel);
  }
}

/**
 * @brief Saves all fuel records to a binary file.
 */
void save_fuel_records_to_file() {
  FILE *file = fopen(FUEL_EFFICIENCY_FILENAME, "wb");

  if (!file) {
    perror("Error opening file for writing");
    return;
  }

  int index = front;

  for (int i = 0; i < fuelRecordCount; i++) {
    fwrite(&fuelQueue[index], sizeof(FuelRecord), 1, file);
    index = (index + 1) % MAX_RECORDS;
  }

  fclose(file);
}

/**
 * @brief Loads all fuel records from a binary file.
 */
void load_fuel_records_from_file() {
  FILE *file = fopen(FUEL_EFFICIENCY_FILENAME, "rb");

  if (!file) {
    perror("Error opening file for reading");
    return;
  }

  FuelRecord record;

  while (fread(&record, sizeof(FuelRecord), 1, file) == 1) {
    enqueue(record);  // Add each record from the file to the queue

    if (record.id >= currentFuelID) {
      currentFuelID = record.id + 1;  // Update the unique ID
    }
  }

  fclose(file);
}
