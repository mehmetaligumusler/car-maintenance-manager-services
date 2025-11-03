/**
 * @file fuel_efficiency.cpp
 * @brief Fuel efficiency tracking functionality.
 *
 */

#include <stdio.h>
#include <stdlib.h>
#include "carmaintenance.h"

#define MAX_RECORDS 100  /**< Maximum number of fuel records */
#define FUEL_EFFICIENCY_FILENAME "fuel_efficiency.bin"

/**
 * @brief Structure for a fuel efficiency record.
 */
typedef struct {
  int id;                /**< Unique identifier */
  double distance;       /**< Distance covered (in km) */
  double fuel;           /**< Fuel consumed (in liters) */
} FuelRecord;

/** Array for storing fuel efficiency records */
FuelRecord fuelRecords[MAX_RECORDS];
int fuelRecordCount = 0;   /**< Current count of fuel records */
int currentFuelID = 1;     /**< Starting unique identifier */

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
    printf("Fuel record list is full.\n");
    return;
  }

  FuelRecord newRecord;
  newRecord.id = currentFuelID++;
  printf("Enter distance covered (in km): ");
  scanf("%lf", &newRecord.distance);
  printf("Enter fuel consumed (in liters): ");
  scanf("%lf", &newRecord.fuel);
  fuelRecords[fuelRecordCount++] = newRecord;
  printf("Fuel record added successfully.\n");
  save_fuel_records_to_file();
}

/**
 * @brief Generates a report of total and average fuel efficiency.
 */
void generate_fuel_efficiency_report() {
  if (fuelRecordCount == 0) {
    printf("No fuel records available.\n");
    return;
  }

  double totalDistance = 0, totalFuel = 0;

  for (int i = 0; i < fuelRecordCount; i++) {
    totalDistance += fuelRecords[i].distance;
    totalFuel += fuelRecords[i].fuel;
  }

  printf("\n--- Fuel Efficiency Report ---\n");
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

  fwrite(&fuelRecordCount, sizeof(int), 1, file);
  fwrite(&currentFuelID, sizeof(int), 1, file);
  fwrite(fuelRecords, sizeof(FuelRecord), fuelRecordCount, file);
  fclose(file);
}

/**
 * @brief Loads all fuel records from a binary file.
 */
void load_fuel_records_from_file() {
  FILE *file = fopen(FUEL_EFFICIENCY_FILENAME, "rb");

  if (!file) {
    // File doesn't exist yet, that's okay
    return;
  }

  fread(&fuelRecordCount, sizeof(int), 1, file);
  fread(&currentFuelID, sizeof(int), 1, file);
  fread(fuelRecords, sizeof(FuelRecord), fuelRecordCount, file);
  fclose(file);
}
