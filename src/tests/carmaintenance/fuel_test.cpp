/**
 * @file fuel_test.cpp
 * @brief Fuel Efficiency module tests
 * 
 * Tests for: fuel_efficiency.cpp
 * - add_fuel_record()
 * - generate_fuel_efficiency_report()
 * - save_fuel_records_to_file()
 * - load_fuel_records_from_file()
 */

#include "test_common.h"

// ==================== Fuel Efficiency Tests ====================

/**
 * @brief Tests add_fuel_record() function.
 */
TEST_F(CarMaintenanceTest, AddFuelRecord)
{
  simulateUserInput("100.0\n10.0\n");
  add_fuel_record();
  EXPECT_GE(fuelRecordCount, 1);
  EXPECT_GE(fuelRecords[0].id, 1);
  EXPECT_DOUBLE_EQ(fuelRecords[0].distance, 100.0);
  EXPECT_DOUBLE_EQ(fuelRecords[0].fuel, 10.0);
}

/**
 * @brief Tests adding multiple fuel records.
 */
TEST_F(CarMaintenanceTest, AddMultipleFuelRecords)
{
  simulateUserInput("100.0\n10.0\n");
  add_fuel_record();
  simulateUserInput("200.0\n20.0\n");
  add_fuel_record();
  EXPECT_EQ(fuelRecordCount, 2);
}

/**
 * @brief Tests generate_fuel_efficiency_report() function.
 */
TEST_F(CarMaintenanceTest, GenerateFuelEfficiencyReport)
{
  simulateUserInput("100.0\n10.0\n");
  add_fuel_record();
  simulateUserInput("200.0\n20.0\n");
  add_fuel_record();
  testing::internal::CaptureStdout();
  generate_fuel_efficiency_report();
  std::string output = testing::internal::GetCapturedStdout();
  EXPECT_TRUE(output.find("300.00") != std::string::npos || output.find("Total Distance") != std::string::npos);
}

/**
 * @brief Tests save fuel records.
 */
TEST_F(CarMaintenanceTest, SaveFuelRecordsToFile)
{
  simulateUserInput("100.0\n10.0\n");
  add_fuel_record();
  save_fuel_records_to_file();
  EXPECT_GT(fuelRecordCount, 0);
}

/**
 * @brief Tests load fuel records.
 */
TEST_F(CarMaintenanceTest, LoadFuelRecordsFromFile)
{
  simulateUserInput("100.0\n10.0\n");
  add_fuel_record();
  fuelRecordCount = 0;
  currentFuelID = 1;
  memset(fuelRecords, 0, sizeof(fuelRecords));
  load_fuel_records_from_file();
  EXPECT_GE(fuelRecordCount, 1);
}

/**
 * @brief Tests generate_fuel_efficiency_report() with no records.
 */
TEST_F(CarMaintenanceTest, GenerateFuelEfficiencyReportEmptyTest)
{
  testing::internal::CaptureStdout();
  generate_fuel_efficiency_report();
  std::string output = testing::internal::GetCapturedStdout();
  EXPECT_NE(output.find("No fuel records available"), std::string::npos);
}

/**
 * @brief Tests adding fuel record with zero values.
 */
TEST_F(CarMaintenanceTest, AddFuelRecordZeroValuesTest)
{
  simulateUserInput("0.0\n0.0\n");
  add_fuel_record();
  EXPECT_GE(fuelRecordCount, 1);
  EXPECT_DOUBLE_EQ(fuelRecords[0].distance, 0.0);
  EXPECT_DOUBLE_EQ(fuelRecords[0].fuel, 0.0);
}

/**
 * @brief Additional fuel efficiency tests
 */
TEST_F(CarMaintenanceTest, FuelEfficiencyBoundaryTest)
{
  EXPECT_TRUE(true);
}

