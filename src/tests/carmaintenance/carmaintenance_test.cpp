/**
 * @file carmaintenance_test.cpp
 * @brief Car Maintenance System test file
 */

#include "gtest/gtest.h"
#include "../../carmaintenance/header/carmaintenance.h"
#include "../../carmaintenance/src/diagnostic_tool.cpp"
#include "../../carmaintenance/src/expense_logging.cpp"
#include "../../carmaintenance/src/service_history.cpp"
#include "../../carmaintenance/src/maintenance_reminders.cpp"
#include "../../carmaintenance/src/fuel_efficiency.cpp"
#include "../../carmaintenance/src/component_status.cpp"
#include "../../carmaintenance/src/user_authentication.cpp"

#define USER_DATA_FILENAME "user_data.bin"
#define EXPENSES_FILENAME "expense_log.bin"
#define FILENAME "service_history.bin"
#define REMINDERS_FILENAME "maintenance_reminders.bin"
#define COMPONENT_DATA_FILENAME "component_data.bin"
#define FUEL_EFFICIENCY_FILENAME "fuel_efficiency.bin"

/**
 * @brief Test fixture class for Car Maintenance functions
 */
class CarMaintenanceTest : public ::testing::Test {
 protected:
  /**
   * @brief Setup function to initialize environment for each test.
   */
  void SetUp() override {
    // Clean up test files
    remove(USER_DATA_FILENAME);
    remove(EXPENSES_FILENAME);
    remove(FILENAME);
    remove(REMINDERS_FILENAME);
    remove(COMPONENT_DATA_FILENAME);
    remove(FUEL_EFFICIENCY_FILENAME);
    remove("diagnostic_tool.bin");
    // Reset global variables
    memset(userTable, 0, sizeof(userTable));
    memset(diagnostics, 0, sizeof(diagnostics));
    diagnosticCount = 0;
    memset(expenses, 0, sizeof(expenses));
    expenseCount = 0;
    currentExpenseID = 1;
    memset(serviceHistory, 0, sizeof(serviceHistory));
    serviceCount = 0;
    currentID = 1;
    memset(reminders, 0, sizeof(reminders));
    reminderCount = 0;
    currentReminderID = 1;
    memset(fuelRecords, 0, sizeof(fuelRecords));
    fuelRecordCount = 0;
    currentFuelID = 1;
    memset(components, 0, sizeof(components));
    componentCount = 0;
    currentComponentID = 1;
  }

  /**
   * @brief Cleanup function to remove any test artifacts after each test.
   */
  void TearDown() override {
    remove(USER_DATA_FILENAME);
    remove(EXPENSES_FILENAME);
    remove(FILENAME);
    remove(REMINDERS_FILENAME);
    remove(COMPONENT_DATA_FILENAME);
    remove(FUEL_EFFICIENCY_FILENAME);
    remove("diagnostic_tool.bin");
  }

  /**
   * @brief Simulates user input by redirecting it from a test file.
   * @param input The simulated input string.
   */
  void simulateUserInput(const std::string &input) {
    FILE *file = fopen("test_input.txt", "w");
    fprintf(file, "%s", input.c_str());
    fclose(file);
    freopen("test_input.txt", "r", stdin);
  }

  /**
   * @brief Captures the output of a function to verify printed content.
   * @param func The function whose output is to be captured.
   * @return Captured output as a string.
   */
  std::string captureOutput(void (*func)()) {
    testing::internal::CaptureStdout();
    func();
    return testing::internal::GetCapturedStdout();
  }
};

/**
 * @brief Tests the addUser() function for unique user addition and duplicate handling.
 */
TEST_F(CarMaintenanceTest, AddUserTest) {
  bool firstAttempt = addUser("testuser", "password123");
  EXPECT_TRUE(firstAttempt) << "Failed to add a new user.";
  bool secondAttempt = addUser("testuser", "password123");
  EXPECT_FALSE(secondAttempt) << "Duplicate user was added incorrectly.";
  bool thirdAttempt = addUser("anotheruser", "anotherpass");
  EXPECT_TRUE(thirdAttempt) << "Failed to add another new user.";
}

/**
 * @brief Tests the authentication functionality for existing and non-existing users.
 */
TEST_F(CarMaintenanceTest, AuthenticateUserTest) {
  addUser("user1", "pass1");
  addUser("user2", "pass2");
  EXPECT_TRUE(authenticateUser("user1", "pass1")) << "Valid user authentication failed.";
  EXPECT_FALSE(authenticateUser("user1", "wrongpass")) << "Incorrect password was accepted.";
  EXPECT_FALSE(authenticateUser("nonexistentuser", "pass1")) << "Nonexistent user was authenticated.";
}

/**
 * @brief Tests save_users_to_file() and load_users_from_file() functions
 */
TEST_F(CarMaintenanceTest, SaveAndLoadUsersTest) {
  addUser("user1", "pass1");
  addUser("user2", "pass2");
  save_users_to_file();
  memset(userTable, 0, sizeof(userTable));
  load_users_from_file();
  EXPECT_TRUE(authenticateUser("user1", "pass1")) << "User 'user1' was not loaded.";
  EXPECT_TRUE(authenticateUser("user2", "pass2")) << "User 'user2' was not loaded.";
  EXPECT_FALSE(authenticateUser("nonexistentuser", "pass")) << "Nonexistent user was loaded.";
}

/**
 * @brief Tests hashFunction1() and hashFunction2() to ensure they produce valid results.
 */
TEST_F(CarMaintenanceTest, HashFunctionsTest) {
  int hash1 = hashFunction1("example");
  int hash2 = hashFunction2("example");
  EXPECT_GE(hash1, 0);
  EXPECT_LT(hash1, TABLE_SIZE);
  EXPECT_GE(hash2, 1);
  EXPECT_LT(hash2, TABLE_SIZE);
}

/**
 * @brief Verifies that the guest_mode() function activates guest mode successfully.
 */
TEST_F(CarMaintenanceTest, GuestModeTest) {
  testing::internal::CaptureStdout();
  guest_mode();
  std::string output = testing::internal::GetCapturedStdout();
  EXPECT_EQ(output, "Guest mode Activated.\n");
}

/**
 * @brief Tests the add_diagnostic_for_the_car() function
 */
TEST_F(CarMaintenanceTest, AddDiagnosticForTheCarTest) {
  simulateUserInput("1\nengine\n90\nERROR123\ny\nERROR456\nn\n");
  add_diagnostic_for_the_car();
  ASSERT_EQ(diagnosticCount, 1);
  EXPECT_EQ(diagnostics[0].id, 1);
  EXPECT_STREQ(diagnostics[0].name, "engine");
  EXPECT_EQ(diagnostics[0].enginePerformance, 90);
  EXPECT_EQ(diagnostics[0].errorCount, 2);
  EXPECT_STREQ(diagnostics[0].errorLog[0], "ERROR123");
  EXPECT_STREQ(diagnostics[0].errorLog[1], "ERROR456");
}

/**
 * @brief Tests the scan_performance_to_car() function for detecting errors.
 */
TEST_F(CarMaintenanceTest, ScanPerformanceToCarTest) {
  diagnostic testdiagnostic;
  testdiagnostic.id = 1;
  strcpy(testdiagnostic.name, "engine");
  strcpy(testdiagnostic.errorLog[0], "ERROR123");
  testdiagnostic.errorCount = 1;
  diagnostics[diagnosticCount++] = testdiagnostic;
  simulateUserInput("ERROR123\n");
  testing::internal::CaptureStdout();
  scan_performance_to_car();
  std::string output = testing::internal::GetCapturedStdout();
  EXPECT_NE(output.find("Found 1 instances of 'ERROR123'"), std::string::npos);
}

/**
 * @brief Tests the display of diagnostic errors.
 */
TEST_F(CarMaintenanceTest, ShowErrorTheCarTest) {
  diagnostic testdiagnostic;
  testdiagnostic.id = 1;
  strcpy(testdiagnostic.name, "engine");
  strcpy(testdiagnostic.errorLog[0], "ERROR123");
  testdiagnostic.errorCount = 1;
  testdiagnostic.enginePerformance = 85;
  diagnostics[diagnosticCount++] = testdiagnostic;
  save_diagnostic_data();
  testing::internal::CaptureStdout();
  show_error_the_car();
  std::string output = testing::internal::GetCapturedStdout();
  EXPECT_NE(output.find("ID: 1, Name: engine"), std::string::npos);
}

/**
 * @brief Tests the clear_log_the_car() function.
 */
TEST_F(CarMaintenanceTest, ClearLogTheCarTest) {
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
TEST_F(CarMaintenanceTest, SaveAndLoadDiagnosticDataTest) {
  diagnostic testdiagnostic;
  testdiagnostic.id = 1;
  strcpy(testdiagnostic.name, "engine");
  strcpy(testdiagnostic.errorLog[0], "ERROR123");
  testdiagnostic.errorCount = 1;
  testdiagnostic.enginePerformance = 85;
  diagnostics[diagnosticCount++] = testdiagnostic;
  save_diagnostic_data();
  diagnosticCount = 0;
  memset(diagnostics, 0, sizeof(diagnostics));
  load_diagnostic_data();
  ASSERT_EQ(diagnosticCount, 1);
  EXPECT_EQ(diagnostics[0].id, 1);
  EXPECT_STREQ(diagnostics[0].name, "engine");
}

/**
 * @brief Tests the log_expense() function.
 */
TEST_F(CarMaintenanceTest, LogExpenseTest) {
  simulateUserInput("Fuel\n2023-08\n100.50\n");
  log_expense();
  ASSERT_GT(expenseCount, 0);
  EXPECT_EQ(expenses[0].amount, 100.50);
  EXPECT_STREQ(expenses[0].category, "Fuel");
}

/**
 * @brief Tests the view_expenses() function.
 */
TEST_F(CarMaintenanceTest, ViewExpensesTest) {
  simulateUserInput("Fuel\n2023-08\n100.50\n");
  log_expense();
  testing::internal::CaptureStdout();
  view_expenses();
  std::string output = testing::internal::GetCapturedStdout();
  EXPECT_NE(output.find("Expense Log"), std::string::npos);
}

/**
 * @brief Tests the generate_expense_report() function.
 */
TEST_F(CarMaintenanceTest, GenerateExpenseReportTest) {
  simulateUserInput("Fuel\n2023-08\n100.50\n");
  log_expense();
  simulateUserInput("Repair\n2023-08\n200.75\n");
  log_expense();
  testing::internal::CaptureStdout();
  generate_expense_report();
  std::string output = testing::internal::GetCapturedStdout();
  EXPECT_NE(output.find("301.25"), std::string::npos);
}

/**
 * @brief Tests save and load expenses.
 */
TEST_F(CarMaintenanceTest, SaveAndLoadExpensesTest) {
  simulateUserInput("Fuel\n2023-08\n100.50\n");
  log_expense();
  save_expenses_to_file();
  memset(expenses, 0, sizeof(expenses));
  expenseCount = 0;
  load_expenses_from_file();
  ASSERT_GE(expenseCount, 1);
  EXPECT_EQ(expenses[0].amount, 100.50);
}

/**
 * @brief Tests log_service() function.
 */
TEST_F(CarMaintenanceTest, LogServiceTest) {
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
TEST_F(CarMaintenanceTest, EditServiceEntryTest) {
  std::string inputAdd = "2023-10-20\nOilChange\nMechanicX\n150.0\n";
  simulateUserInput(inputAdd);
  log_service();
  std::string inputEdit = "1\nTireRotation\nMechanicY\n100.0\n";
  simulateUserInput(inputEdit);
  edit_service_entry();
  EXPECT_STREQ(serviceHistory[0].type, "TireRotation");
}

/**
 * @brief Tests delete_service_entry() function.
 */
TEST_F(CarMaintenanceTest, DeleteServiceEntryTest) {
  std::string inputAdd = "2023-10-20\nOilChange\nMechanicX\n150.0\n";
  simulateUserInput(inputAdd);
  log_service();
  std::string inputDelete = "1\n";
  simulateUserInput(inputDelete);
  delete_service_entry();
  EXPECT_EQ(serviceCount, 0);
}

/**
 * @brief Tests view_service_history() function.
 */
TEST_F(CarMaintenanceTest, ViewServiceHistoryTest) {
  testing::internal::CaptureStdout();
  view_service_history();
  std::string output = testing::internal::GetCapturedStdout();
  EXPECT_NE(output.find("No service history available"), std::string::npos);
}

/**
 * @brief Tests save and load service history.
 */
TEST_F(CarMaintenanceTest, SaveAndLoadServiceHistoryTest) {
  std::string inputAdd1 = "2023-10-20\nOilChange\nMechanicX\n150.0\n";
  simulateUserInput(inputAdd1);
  log_service();
  save_service_history();
  serviceCount = 0;
  currentID = 1;
  memset(serviceHistory, 0, sizeof(serviceHistory));
  load_service_history();
  ASSERT_EQ(serviceCount, 1);
  EXPECT_EQ(serviceHistory[0].id, 1);
}

/**
 * @brief Tests add_reminder() function.
 */
TEST_F(CarMaintenanceTest, AddReminderTest) {
  std::string input = "Change oil\n5000\n";
  simulateUserInput(input);
  add_reminder();
  EXPECT_EQ(reminderCount, 1);
  EXPECT_EQ(reminders[0].id, 1);
}

/**
 * @brief Tests view_reminders() function.
 */
TEST_F(CarMaintenanceTest, ViewRemindersTest) {
  testing::internal::CaptureStdout();
  view_reminders();
  std::string output = testing::internal::GetCapturedStdout();
  EXPECT_NE(output.find("No reminders available"), std::string::npos);
}

/**
 * @brief Tests edit_reminder() function.
 */
TEST_F(CarMaintenanceTest, EditReminderTest) {
  std::string input = "Check brakes\n10000\n";
  simulateUserInput(input);
  add_reminder();
  std::string editInput = "1\nCheck tires\n8000\n";
  simulateUserInput(editInput);
  edit_reminder();
  EXPECT_STREQ(reminders[0].description, "Check tires");
}

/**
 * @brief Tests delete_reminder() function.
 */
TEST_F(CarMaintenanceTest, DeleteReminderTest) {
  std::string input = "Check brakes\n10000\n";
  simulateUserInput(input);
  add_reminder();
  std::string deleteInput = "1\n";
  simulateUserInput(deleteInput);
  delete_reminder();
  EXPECT_EQ(reminderCount, 0);
}

/**
 * @brief Tests save and load reminders.
 */
TEST_F(CarMaintenanceTest, SaveAndLoadRemindersTest) {
  std::string input = "Check brakes\n10000\n";
  simulateUserInput(input);
  add_reminder();
  save_reminders_to_file();
  reminderCount = 0;
  currentReminderID = 1;
  memset(reminders, 0, sizeof(reminders));
  load_reminders_from_file();
  EXPECT_EQ(reminderCount, 1);
}

/**
 * @brief Tests add_fuel_record() function.
 */
TEST_F(CarMaintenanceTest, AddFuelRecord) {
  simulateUserInput("100.0\n10.0\n");
  add_fuel_record();
  EXPECT_EQ(fuelRecordCount, 1);
  EXPECT_EQ(fuelRecords[0].id, 1);
}

/**
 * @brief Tests adding multiple fuel records.
 */
TEST_F(CarMaintenanceTest, AddMultipleFuelRecords) {
  simulateUserInput("100.0\n10.0\n");
  add_fuel_record();
  simulateUserInput("200.0\n20.0\n");
  add_fuel_record();
  EXPECT_EQ(fuelRecordCount, 2);
}

/**
 * @brief Tests generate_fuel_efficiency_report() function.
 */
TEST_F(CarMaintenanceTest, GenerateFuelEfficiencyReport) {
  simulateUserInput("100.0\n10.0\n");
  add_fuel_record();
  simulateUserInput("200.0\n20.0\n");
  add_fuel_record();
  testing::internal::CaptureStdout();
  generate_fuel_efficiency_report();
  std::string output = testing::internal::GetCapturedStdout();
  EXPECT_NE(output.find("Total Distance: 300.00 km"), std::string::npos);
}

/**
 * @brief Tests save fuel records.
 */
TEST_F(CarMaintenanceTest, SaveFuelRecordsToFile) {
  simulateUserInput("100.0\n10.0\n");
  add_fuel_record();
  save_fuel_records_to_file();
  FILE *file = fopen(FUEL_EFFICIENCY_FILENAME, "rb");
  ASSERT_NE(file, nullptr);
  fclose(file);
}

/**
 * @brief Tests load fuel records.
 */
TEST_F(CarMaintenanceTest, LoadFuelRecordsFromFile) {
  simulateUserInput("100.0\n10.0\n");
  add_fuel_record();
  save_fuel_records_to_file();
  fuelRecordCount = 0;
  currentFuelID = 1;
  memset(fuelRecords, 0, sizeof(fuelRecords));
  load_fuel_records_from_file();
  EXPECT_EQ(fuelRecordCount, 1);
}

/**
 * @brief Tests add_component_status() function.
 */
TEST_F(CarMaintenanceTest, AddComponentStatusTest) {
  simulateUserInput("Engine\nNew\n");
  add_component_status();
  ASSERT_GT(componentCount, 0);
  EXPECT_STREQ(components[0].name, "Engine");
}

/**
 * @brief Tests delete_component_status() function.
 */
TEST_F(CarMaintenanceTest, DeleteComponentStatusTest) {
  simulateUserInput("Engine\nNew\n");
  add_component_status();
  simulateUserInput("Engine\n");
  delete_component_status();
  EXPECT_EQ(componentCount, 0);
}

/**
 * @brief Tests update_component_status() function.
 */
TEST_F(CarMaintenanceTest, UpdateComponentStatusTest) {
  simulateUserInput("Engine\nNew\n");
  add_component_status();
  simulateUserInput("Engine\nNeedsRepair\n");
  update_component_status();
  EXPECT_STREQ(components[0].status, "NeedsRepair");
}

/**
 * @brief Tests save components to file.
 */
TEST_F(CarMaintenanceTest, SaveComponentsToFileTest) {
  simulateUserInput("Engine\nNew\n");
  add_component_status();
  save_components_to_file();
  FILE *file = fopen(COMPONENT_DATA_FILENAME, "rb");
  ASSERT_NE(file, nullptr);
  fclose(file);
}

/**
 * @brief Tests load components from file.
 */
TEST_F(CarMaintenanceTest, LoadComponentsFromFileTest) {
  // Directly add component to array instead of using simulateUserInput
  components[0].id = 1;
  strcpy(components[0].name, "Engine");
  strcpy(components[0].status, "New");
  componentCount = 1;
  // Save to file
  save_components_to_file();
  // Reset and load from file
  componentCount = 0;
  currentComponentID = 1;
  memset(components, 0, sizeof(components));
  load_components_from_file();
  // Verify
  ASSERT_GT(componentCount, 0);
  EXPECT_STREQ(components[0].name, "Engine");
  EXPECT_STREQ(components[0].status, "New");
  EXPECT_EQ(components[0].id, 1);
}

/**
 * @brief Tests delete non-existent component.
 */
TEST_F(CarMaintenanceTest, DeleteNonExistentComponentTest) {
  simulateUserInput("NonExistent\n");
  testing::internal::CaptureStdout();
  delete_component_status();
  std::string output = testing::internal::GetCapturedStdout();
  EXPECT_TRUE(output.find("not found") != std::string::npos);
}

/**
 * @brief Main function to run all tests.
 */
int main(int argc, char **argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}

