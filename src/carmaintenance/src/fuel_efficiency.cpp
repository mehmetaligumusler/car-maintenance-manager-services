/**
 * @file fuel_efficiency.cpp
 * @brief Fuel efficiency tracking functionality.
 *
 * Security Features:
 * - Code obfuscation (OBFUSCATED_FUNCTION_ENTRY/EXIT, OBFUSCATED_IF/LOOP)
 * - Secure logging (SECURE_LOG)
 * - RASP integration for runtime protection
 * - MBA (Mixed Boolean-Arithmetic) for calculations
 */

#include <stdio.h>
#include <stdlib.h>
#include "carmaintenance.h"
#include "database.h"
#include "codeObfuscation.h"
#include "rasp.h"
#include "secureMemory.h"

#define MAX_RECORDS 100 /**< Maximum number of fuel records */

/**
 * @brief Structure for a fuel efficiency record.
 */
typedef struct
{
  int id;          /**< Unique identifier */
  double distance; /**< Distance covered (in km) */
  double fuel;     /**< Fuel consumed (in liters) */
} FuelRecord;

/** Array for storing fuel efficiency records */
FuelRecord fuelRecords[MAX_RECORDS];
int fuelRecordCount = 0; /**< Current count of fuel records */
int currentFuelID = 1;   /**< Starting unique identifier */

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
 *
 * Security: RASP check, obfuscated control flow
 */
void add_fuel_record()
{
  OBFUSCATED_FUNCTION_ENTRY();

  // RASP: Security check before adding fuel data
  OBFUSCATED_IF(rasp_is_active())
  {
    RaspStatus security_status = rasp_perform_security_check();
    OBFUSCATED_IF(security_status != RASP_STATUS_OK)
    {
      SECURE_LOG_ERROR("Security check failed during fuel record add\n");
      rasp_respond_to_tamper(RASP_THREAT_LOW);
    }
  }

  OBFUSCATED_IF(fuelRecordCount >= MAX_RECORDS)
  {
    printf("Fuel record list is full.\n");
    SECURE_LOG("Fuel record list full (count: %d)\n", fuelRecordCount);
    OBFUSCATED_FUNCTION_EXIT();
    return;
  }

  FuelRecord newRecord;
  printf("Enter distance covered (in km): ");
  scanf("%lf", &newRecord.distance);
  printf("Enter fuel consumed (in liters): ");
  scanf("%lf", &newRecord.fuel);

  FAKE_COMPUTATION(fuelRecordCount);

  // Add to database
  int id = db_add_fuel_record(newRecord.distance, newRecord.fuel);
  OBFUSCATED_IF(id < 0)
  {
    SECURE_LOG_ERROR("Failed to add fuel record to database.\n");
    printf("Failed to add fuel record to database.\n");
    OBFUSCATED_FUNCTION_EXIT();
    return;
  }

  newRecord.id = id;
  fuelRecords[fuelRecordCount++] = newRecord;
  SECURE_LOG("Fuel record added: %.2f km, %.2f L (ID: %d)\n",
             newRecord.distance, newRecord.fuel, id);
  printf("Fuel record added successfully.\n");

  OBFUSCATED_FUNCTION_EXIT();
}

/**
 * @brief Generates a report of total and average fuel efficiency.
 *
 * Security: RASP check, obfuscated calculations
 */
void generate_fuel_efficiency_report()
{
  OBFUSCATED_FUNCTION_ENTRY();

  // RASP: Verify code integrity before generating report
  OBFUSCATED_IF(rasp_is_active())
  {
    RaspStatus integrity = rasp_verify_code_integrity();
    OBFUSCATED_IF(integrity != RASP_STATUS_OK)
    {
      SECURE_LOG_ERROR("Code integrity check failed during fuel report\n");
      rasp_respond_to_tamper(RASP_THREAT_MEDIUM);
    }
  }

  OBFUSCATED_IF(fuelRecordCount == 0)
  {
    printf("No fuel records available.\n");
    OBFUSCATED_FUNCTION_EXIT();
    return;
  }

  double totalDistance = 0.0, totalFuel = 0.0;

  OBFUSCATED_LOOP(i, fuelRecordCount)
  {
    totalDistance += fuelRecords[i].distance;
    totalFuel += fuelRecords[i].fuel;
    DUMMY_OPERATION(i);
  }

  printf("\n--- Fuel Efficiency Report ---\n");
  printf("Total Distance: %.2f km\n", totalDistance);
  printf("Total Fuel Consumed: %.2f liters\n", totalFuel);

  OBFUSCATED_IF(totalFuel > 0)
  {
    printf("Average Fuel Efficiency: %.2f km per liter\n", totalDistance / totalFuel);
  }

  SECURE_LOG("Fuel report: %.2f km, %.2f L, %d records\n",
             totalDistance, totalFuel, fuelRecordCount);
  OBFUSCATED_FUNCTION_EXIT();
}

/**
 * @brief Saves all fuel records to database (deprecated - no longer used).
 *
 * Security: Function kept for backward compatibility only
 */
void save_fuel_records_to_file()
{
  OBFUSCATED_FUNCTION_ENTRY();
  // No longer using binary files, SQLite saves automatically
  // This function kept for backward compatibility
  SECURE_LOG("save_fuel_records_to_file called (deprecated)\n");
  OBFUSCATED_FUNCTION_EXIT();
}

/**
 * @brief Loads all fuel records from database.
 *
 * Security: RASP check before loading data
 */
void load_fuel_records_from_file()
{
  OBFUSCATED_FUNCTION_ENTRY();

  // RASP: Security check before loading fuel data
  OBFUSCATED_IF(rasp_is_active())
  {
    OBFUSCATED_IF(rasp_detect_emulator())
    {
      SECURE_LOG_ERROR("Emulator detected during fuel data load\n");
      rasp_respond_to_tamper(RASP_THREAT_LOW);
    }
  }

  // Load fuel records from database
  fuelRecordCount = db_load_fuel_records(fuelRecords, MAX_RECORDS);

  SECURE_LOG("Loaded %d fuel records from database\n", fuelRecordCount);

  // Set currentFuelID to one more than the last ID
  OBFUSCATED_IF(fuelRecordCount > 0)
  {
    int maxId = OBFUSCATE_CONST(0);
    OBFUSCATED_LOOP(i, fuelRecordCount)
    {
      OBFUSCATED_IF(fuelRecords[i].id > maxId)
      {
        maxId = fuelRecords[i].id;
      }
      FAKE_COMPUTATION(maxId);
    }
    currentFuelID = MBA_ADD(maxId, 1);
  }

  OBFUSCATED_FUNCTION_EXIT();
}

/**
 * @brief Securely clears all fuel records from memory for test isolation
 *
 * This function is used by tests to ensure clean state between test cases.
 * It zeros out the fuel records array and resets counters.
 */
void secure_clear_fuel_records()
{
  secure_memzero(fuelRecords, sizeof(fuelRecords));
  fuelRecordCount = 0;
  currentFuelID = 1;
}
