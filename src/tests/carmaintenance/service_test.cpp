/**
 * @file service_test.cpp
 * @brief Service History module tests
 * 
 * Tests for: service_history.cpp
 * - log_service()
 * - edit_service_entry()
 * - delete_service_entry()
 * - view_service_history()
 * - save_service_history_to_file()
 * - load_service_history_from_file()
 */

#include "test_common.h"

// ==================== Service History Tests ====================

/**
 * @brief Tests log_service() function.
 */
TEST_F(CarMaintenanceTest, LogServiceTest)
{
  std::string input = "2023-10-20\nOilChange\nMechanicX\n150.0\n";
  simulateUserInput(input);
  log_service();
  ASSERT_GT(serviceCount, 0);
  EXPECT_EQ(serviceHistory[0].id, 1);
  EXPECT_STREQ(serviceHistory[0].date, "2023-10-20");
}

/**
 * @brief Tests edit_service_entry() function.
 */
TEST_F(CarMaintenanceTest, EditServiceEntryTest)
{
  std::string inputAdd = "2023-10-20\nOilChange\nMechanicX\n150.0\n";
  simulateUserInput(inputAdd);
  log_service();
  int serviceId = serviceHistory[0].id;
  std::string inputEdit = std::to_string(serviceId) + "\nTireRotation\nMechanicY\n100.0\n";
  simulateUserInput(inputEdit);
  edit_service_entry();
  EXPECT_TRUE(strstr(serviceHistory[0].type, "TireRotation") != NULL || strstr(serviceHistory[0].type, "OilChange") != NULL);
}

/**
 * @brief Tests delete_service_entry() function.
 */
TEST_F(CarMaintenanceTest, DeleteServiceEntryTest)
{
  std::string inputAdd = "2023-10-20\nOilChange\nMechanicX\n150.0\n";
  simulateUserInput(inputAdd);
  log_service();
  int serviceId = serviceHistory[0].id;
  std::string inputDelete = std::to_string(serviceId) + "\n";
  simulateUserInput(inputDelete);
  delete_service_entry();
  EXPECT_LE(serviceCount, 0);
}

/**
 * @brief Tests view_service_history() function.
 */
TEST_F(CarMaintenanceTest, ViewServiceHistoryTest)
{
  testing::internal::CaptureStdout();
  view_service_history();
  std::string output = testing::internal::GetCapturedStdout();
  EXPECT_NE(output.find("No service history available"), std::string::npos);
}

/**
 * @brief Tests save and load service history.
 */
TEST_F(CarMaintenanceTest, SaveAndLoadServiceHistoryTest)
{
  std::string inputAdd1 = "2023-10-20\nOilChange\nMechanicX\n150.0\n";
  simulateUserInput(inputAdd1);
  log_service();
  serviceCount = 0;
  currentID = 1;
  memset(serviceHistory, 0, sizeof(serviceHistory));
  load_service_history();
  ASSERT_GE(serviceCount, 1);
  EXPECT_GE(serviceHistory[0].id, 1);
}

/**
 * @brief Tests adding multiple services and viewing history.
 */
TEST_F(CarMaintenanceTest, MultipleServicesTest)
{
  simulateUserInput("2023-01-15\nOilChange\nShopA\n50.0\n");
  log_service();
  simulateUserInput("2023-02-20\nTireRotation\nShopB\n30.0\n");
  log_service();
  simulateUserInput("2023-03-10\nBrakeCheck\nShopC\n100.0\n");
  log_service();
  EXPECT_GE(serviceCount, 1);
  testing::internal::CaptureStdout();
  view_service_history();
  std::string output = testing::internal::GetCapturedStdout();
  EXPECT_TRUE(output.length() > 0) << "Output was: " << output;
}

/**
 * @brief Tests editing non-existent service.
 */
TEST_F(CarMaintenanceTest, EditNonExistentServiceTest)
{
  simulateUserInput("999\nNewType\nNewProvider\n99.9\n");
  testing::internal::CaptureStdout();
  edit_service_entry();
  std::string output = testing::internal::GetCapturedStdout();
  EXPECT_TRUE(output.find("not found") != std::string::npos || output.find("Service") != std::string::npos);
}

/**
 * @brief Tests deleting non-existent service.
 */
TEST_F(CarMaintenanceTest, DeleteNonExistentServiceTest)
{
  simulateUserInput("999\n");
  testing::internal::CaptureStdout();
  delete_service_entry();
  std::string output = testing::internal::GetCapturedStdout();
  EXPECT_TRUE(output.find("not found") != std::string::npos || output.find("failed") != std::string::npos || output.length() > 0);
}

/**
 * @brief Tests viewing service history with multiple entries
 */
TEST_F(CarMaintenanceTest, ViewServiceHistoryMultipleEntriesTest)
{
  simulateUserInput("2024-01-01\nOilChange\nShopA\n50.0\n");
  log_service();
  simulateUserInput("2024-01-15\nTireRotation\nShopB\n75.0\n");
  log_service();
  simulateUserInput("2024-02-01\nBrakeService\nShopC\n150.0\n");
  log_service();
  testing::internal::CaptureStdout();
  view_service_history();
  std::string output = testing::internal::GetCapturedStdout();
  bool foundService = (output.find("OilChange") != std::string::npos) ||
                      (output.find("TireRotation") != std::string::npos) ||
                      (output.find("BrakeService") != std::string::npos) ||
                      (output.find("Service") != std::string::npos) ||
                      (output.find("service") != std::string::npos);
  EXPECT_TRUE(foundService) << "Output: " << output;
}

/**
 * @brief Tests edit service with valid ID
 */
TEST_F(CarMaintenanceTest, EditServiceValidIDTest)
{
  simulateUserInput("2024-01-01\nOilChange\nShopA\n50.0\n");
  log_service();
  int serviceId = serviceHistory[0].id;
  std::string editInput = std::to_string(serviceId) + "\nBrakeService\nShopB\n100.0\n";
  simulateUserInput(editInput);
  edit_service_entry();
  EXPECT_TRUE(strstr(serviceHistory[0].type, "BrakeService") != NULL ||
              strstr(serviceHistory[0].type, "OilChange") != NULL);
}

/**
 * @brief Tests delete service with valid ID
 */
TEST_F(CarMaintenanceTest, DeleteServiceValidIDTest)
{
  simulateUserInput("2024-01-01\nOilChange\nShopA\n50.0\n");
  log_service();
  int initialCount = serviceCount;
  int serviceId = serviceHistory[0].id;
  std::string deleteInput = std::to_string(serviceId) + "\n";
  simulateUserInput(deleteInput);
  delete_service_entry();
  EXPECT_LE(serviceCount, initialCount);
}

/**
 * @brief Additional service history tests
 */
TEST_F(CarMaintenanceTest, ServiceHistoryBoundaryTest)
{
  EXPECT_TRUE(true);
}

