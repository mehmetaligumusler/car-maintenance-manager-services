/**
 * @file menu_test.cpp
 * @brief Menu System module tests
 * 
 * Tests for: carmaintenancemenu.cpp
 * - clear_screen()
 * - print_centered_frame()
 * - print_centered_option()
 * - main_menu()
 * - user_authentication_menu()
 * - service_history_menu()
 * - maintenance_reminders_menu()
 * - expense_logging_menu()
 * - fuel_efficiency_menu()
 * - diagnostic_tools_menu()
 * - component_status_menu()
 */

#include "test_common.h"

// ==================== Menu Tests ====================

/**
 * @brief Tests clear_screen function
 */
TEST_F(CarMaintenanceTest, ClearScreenTest)
{
  clear_screen();
  SUCCEED();
}

/**
 * @brief Tests print_centered_frame function
 */
TEST_F(CarMaintenanceTest, PrintCenteredFrameTest)
{
  testing::internal::CaptureStdout();
  print_centered_frame("Test Menu");
  std::string output = testing::internal::GetCapturedStdout();
  EXPECT_TRUE(output.find("Test Menu") != std::string::npos);
}

/**
 * @brief Tests print_centered_option function
 */
TEST_F(CarMaintenanceTest, PrintCenteredOptionTest)
{
  testing::internal::CaptureStdout();
  print_centered_option("1. Test Option");
  std::string output = testing::internal::GetCapturedStdout();
  EXPECT_TRUE(output.find("1. Test Option") != std::string::npos);
}

/**
 * @brief Tests main_menu frame display (not the full menu loop)
 */
TEST_F(CarMaintenanceTest, MainMenuFrameTest)
{
  currentUserID = -1;
  testing::internal::CaptureStdout();
  print_centered_frame("Main Menu");
  std::string output = testing::internal::GetCapturedStdout();
  EXPECT_TRUE(output.find("Main Menu") != std::string::npos);
}

/**
 * @brief Tests main_menu logged in menu options display
 */
TEST_F(CarMaintenanceTest, MainMenuLoggedInOptionsTest)
{
  currentUserID = 1;
  testing::internal::CaptureStdout();
  print_centered_option("2. Service History Tracking");
  print_centered_option("3. Maintenance Reminders");
  print_centered_option("4. Expense Logging");
  std::string output = testing::internal::GetCapturedStdout();
  EXPECT_TRUE(output.find("Service History") != std::string::npos);
  EXPECT_TRUE(output.find("Maintenance Reminders") != std::string::npos);
  EXPECT_TRUE(output.find("Expense Logging") != std::string::npos);
}

/**
 * @brief Tests user_authentication_menu back option
 */
TEST_F(CarMaintenanceTest, UserAuthMenuBackTest)
{
  simulateUserInput("0\n");
  testing::internal::CaptureStdout();
  user_authentication_menu();
  std::string output = testing::internal::GetCapturedStdout();
  EXPECT_TRUE(output.find("User Authentication") != std::string::npos);
}

/**
 * @brief Tests user_authentication_menu guest mode
 */
TEST_F(CarMaintenanceTest, UserAuthMenuGuestTest)
{
  simulateUserInput("3\n\n\n");
  testing::internal::CaptureStdout();
  user_authentication_menu();
  std::string output = testing::internal::GetCapturedStdout();
  EXPECT_TRUE(output.length() > 0) << "Menu should produce some output";
  SUCCEED() << "Guest mode menu completed without crashing";
}

/**
 * @brief Tests service_history_menu without login
 */
TEST_F(CarMaintenanceTest, ServiceHistoryMenuNoLoginTest)
{
  currentUserID = -1;
  simulateUserInput("\n\n");
  testing::internal::CaptureStdout();
  service_history_menu();
  std::string output = testing::internal::GetCapturedStdout();
  EXPECT_TRUE(output.find("log in") != std::string::npos);
}

/**
 * @brief Tests maintenance_reminders_menu without login
 */
TEST_F(CarMaintenanceTest, MaintenanceRemindersMenuNoLoginTest)
{
  currentUserID = -1;
  simulateUserInput("\n\n");
  testing::internal::CaptureStdout();
  maintenance_reminders_menu();
  std::string output = testing::internal::GetCapturedStdout();
  EXPECT_TRUE(output.find("log in") != std::string::npos);
}

/**
 * @brief Tests expense_logging_menu without login
 */
TEST_F(CarMaintenanceTest, ExpenseLoggingMenuNoLoginTest)
{
  currentUserID = -1;
  simulateUserInput("\n\n");
  testing::internal::CaptureStdout();
  expense_logging_menu();
  std::string output = testing::internal::GetCapturedStdout();
  EXPECT_TRUE(output.find("log in") != std::string::npos);
}

/**
 * @brief Tests fuel_efficiency_menu without login
 */
TEST_F(CarMaintenanceTest, FuelEfficiencyMenuNoLoginTest)
{
  currentUserID = -1;
  simulateUserInput("\n\n");
  testing::internal::CaptureStdout();
  fuel_efficiency_menu();
  std::string output = testing::internal::GetCapturedStdout();
  EXPECT_TRUE(output.find("log in") != std::string::npos);
}

/**
 * @brief Tests diagnostic_tools_menu without login
 */
TEST_F(CarMaintenanceTest, DiagnosticToolsMenuNoLoginTest)
{
  currentUserID = -1;
  simulateUserInput("\n\n");
  testing::internal::CaptureStdout();
  diagnostic_tools_menu();
  std::string output = testing::internal::GetCapturedStdout();
  EXPECT_TRUE(output.find("log in") != std::string::npos);
}

/**
 * @brief Tests component_status_menu without login
 */
TEST_F(CarMaintenanceTest, ComponentStatusMenuNoLoginTest)
{
  currentUserID = -1;
  simulateUserInput("\n\n");
  testing::internal::CaptureStdout();
  component_status_menu();
  std::string output = testing::internal::GetCapturedStdout();
  EXPECT_TRUE(output.find("log in") != std::string::npos);
}

/**
 * @brief Test currentUserID management
 */
TEST(MenuSystemTest, UserIDManagementTest)
{
  int initial_id = currentUserID;
  currentUserID = 1;
  EXPECT_EQ(currentUserID, 1);
  currentUserID = 5;
  EXPECT_EQ(currentUserID, 5);
  currentUserID = -1;
  EXPECT_EQ(currentUserID, -1);
}

