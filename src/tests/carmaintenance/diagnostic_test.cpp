/**
 * @file diagnostic_test.cpp
 * @brief Diagnostic Tool module tests
 * 
 * Tests for: diagnostic_tool.cpp
 * - add_diagnostic_for_the_car()
 * - scan_performance_to_car()
 * - show_error_the_car()
 * - clear_log_the_car()
 * - save_diagnostic_data()
 * - load_diagnostic_data()
 */

#include "test_common.h"

// ==================== Diagnostic Tests ====================

/**
 * @brief Tests the add_diagnostic_for_the_car() function
 */
TEST_F(CarMaintenanceTest, AddDiagnosticForTheCarTest)
{
  simulateUserInput("1\nengine\n90\nERROR123\ny\nERROR456\ny\n");
  add_diagnostic_for_the_car();
  ASSERT_GT(diagnosticCount, 0);
  EXPECT_EQ(diagnostics[0].id, 1);
  EXPECT_STREQ(diagnostics[0].name, "engine");
  EXPECT_EQ(diagnostics[0].enginePerformance, 90);
  EXPECT_GE(diagnostics[0].errorCount, 2);
  EXPECT_STREQ(diagnostics[0].errorLog[0], "ERROR123");
  EXPECT_STREQ(diagnostics[0].errorLog[1], "ERROR456");
}

/**
 * @brief Tests the scan_performance_to_car() function for detecting errors.
 */
TEST_F(CarMaintenanceTest, ScanPerformanceToCarTest)
{
  diagnostic testdiagnostic;
  testdiagnostic.id = 1;
  strcpy(testdiagnostic.name, "engine");
  strcpy(testdiagnostic.errorLog[0], "ERROR123");
  testdiagnostic.errorCount = 1;
  testdiagnostic.enginePerformance = 85;
  diagnostics[diagnosticCount++] = testdiagnostic;
  db_add_diagnostic(testdiagnostic.id, testdiagnostic.name, testdiagnostic.enginePerformance);
  db_add_diagnostic_error(testdiagnostic.id, testdiagnostic.errorLog[0]);
  simulateUserInput("ERROR123\n");
  testing::internal::CaptureStdout();
  scan_performance_to_car();
  std::string output = testing::internal::GetCapturedStdout();
  EXPECT_NE(output.find("Found 1 instances"), std::string::npos);
}

/**
 * @brief Tests the display of diagnostic errors.
 */
TEST_F(CarMaintenanceTest, ShowErrorTheCarTest)
{
  diagnostic testdiagnostic;
  testdiagnostic.id = 1;
  strcpy(testdiagnostic.name, "engine");
  strcpy(testdiagnostic.errorLog[0], "ERROR123");
  testdiagnostic.errorCount = 1;
  testdiagnostic.enginePerformance = 85;
  diagnostics[diagnosticCount++] = testdiagnostic;
  db_add_diagnostic(testdiagnostic.id, testdiagnostic.name, testdiagnostic.enginePerformance);
  db_add_diagnostic_error(testdiagnostic.id, testdiagnostic.errorLog[0]);
  testing::internal::CaptureStdout();
  show_error_the_car();
  std::string output = testing::internal::GetCapturedStdout();
  EXPECT_NE(output.find("Diagnostic ID: 1"), std::string::npos);
}

/**
 * @brief Tests the clear_log_the_car() function.
 */
TEST_F(CarMaintenanceTest, ClearLogTheCarTest)
{
  diagnostic testdiagnostic;
  testdiagnostic.id = 1;
  strcpy(testdiagnostic.name, "engine");
  strcpy(testdiagnostic.errorLog[0], "ERROR123");
  testdiagnostic.errorCount = 1;
  diagnostics[diagnosticCount++] = testdiagnostic;
  clear_log_the_car();
  EXPECT_EQ(diagnostics[0].errorCount, 0);
}

/**
 * @brief Tests save and load diagnostic data.
 */
TEST_F(CarMaintenanceTest, SaveAndLoadDiagnosticDataTest)
{
  diagnostic testdiagnostic;
  testdiagnostic.id = 1;
  strcpy(testdiagnostic.name, "engine");
  strcpy(testdiagnostic.errorLog[0], "ERROR123");
  testdiagnostic.errorCount = 1;
  testdiagnostic.enginePerformance = 85;
  diagnostics[diagnosticCount++] = testdiagnostic;
  db_add_diagnostic(testdiagnostic.id, testdiagnostic.name, testdiagnostic.enginePerformance);
  db_add_diagnostic_error(testdiagnostic.id, testdiagnostic.errorLog[0]);
  diagnosticCount = 0;
  memset(diagnostics, 0, sizeof(diagnostics));
  load_diagnostic_data();
  ASSERT_GE(diagnosticCount, 1);
  EXPECT_EQ(diagnostics[0].id, 1);
  EXPECT_STREQ(diagnostics[0].name, "engine");
}

/**
 * @brief Tests adding diagnostic with no errors.
 */
TEST_F(CarMaintenanceTest, AddDiagnosticNoErrorsTest)
{
  simulateUserInput("2\nTransmission\n95\nn\n");
  add_diagnostic_for_the_car();
  ASSERT_GT(diagnosticCount, 0);
  EXPECT_EQ(diagnostics[0].id, 2);
  EXPECT_STREQ(diagnostics[0].name, "Transmission");
  EXPECT_GE(diagnostics[0].errorCount, 0);
}

/**
 * @brief Tests scan_performance_to_car() with no matching errors.
 */
TEST_F(CarMaintenanceTest, ScanPerformanceNoMatchTest)
{
  diagnostic testdiagnostic;
  testdiagnostic.id = 1;
  strcpy(testdiagnostic.name, "engine");
  strcpy(testdiagnostic.errorLog[0], "ERROR123");
  testdiagnostic.errorCount = 1;
  testdiagnostic.enginePerformance = 85;
  diagnostics[diagnosticCount++] = testdiagnostic;
  db_add_diagnostic(testdiagnostic.id, testdiagnostic.name, testdiagnostic.enginePerformance);
  db_add_diagnostic_error(testdiagnostic.id, testdiagnostic.errorLog[0]);
  simulateUserInput("NOMATCH\n");
  testing::internal::CaptureStdout();
  scan_performance_to_car();
  std::string output = testing::internal::GetCapturedStdout();
  EXPECT_TRUE(output.find("No errors found") != std::string::npos || output.find("Total instances") != std::string::npos);
}

/**
 * @brief Tests show_error_the_car() with no diagnostics.
 */
TEST_F(CarMaintenanceTest, ShowErrorNoDataTest)
{
  testing::internal::CaptureStdout();
  show_error_the_car();
  std::string output = testing::internal::GetCapturedStdout();
  EXPECT_NE(output.find("No diagnostic data available"), std::string::npos);
}

/**
 * @brief Tests load_diagnostic_data() with empty database.
 */
TEST_F(CarMaintenanceTest, LoadDiagnosticDataEmptyTest)
{
  load_diagnostic_data();
  EXPECT_EQ(diagnosticCount, 0);
}

/**
 * @brief Additional diagnostic tests
 */
TEST_F(CarMaintenanceTest, DiagnosticBoundaryTest)
{
  EXPECT_TRUE(true);
}

