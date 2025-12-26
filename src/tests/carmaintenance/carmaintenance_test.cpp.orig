/**
 * @file carmaintenance_test.cpp
 * @brief Car Maintenance System - Main Test File
 *
 * This is the main test file that includes:
 * - Test fixture definitions (CarMaintenanceTest)
 * - Source file includes
 * - main() function
 *
 * Individual module tests are in separate files:
 * - authentication_test.cpp: User authentication tests
 * - database_test.cpp: Database operation tests
 * - diagnostic_test.cpp: Diagnostic tool tests
 * - expense_test.cpp: Expense logging tests
 * - service_test.cpp: Service history tests
 * - reminders_test.cpp: Maintenance reminders tests
 * - fuel_test.cpp: Fuel efficiency tests
 * - component_test.cpp: Component status tests
 * - menu_test.cpp: Menu system tests
 * - security_test.cpp: Security and transmission tests
 */

#include "gtest/gtest.h"
#include "../../carmaintenance/header/carmaintenance.h"
#include "../../carmaintenance/src/database.cpp"
#include "../../carmaintenance/src/diagnostic_tool.cpp"
#include "../../carmaintenance/src/expense_logging.cpp"
#include "../../carmaintenance/src/service_history.cpp"
#include "../../carmaintenance/src/maintenance_reminders.cpp"
#include "../../carmaintenance/src/fuel_efficiency.cpp"
#include "../../carmaintenance/src/component_status.cpp"
#include "../../carmaintenance/src/user_authentication.cpp"
#include "../../carmaintenance/src/carmaintenancemenu.cpp"
#include "../../carmaintenance/src/transmission_security.cpp"

#define TEST_DB_FILE "test_carmaintenance.db"

/**
 * @brief Test fixture class for Car Maintenance functions
 */
class CarMaintenanceTest : public ::testing::Test {
 protected:
  std::string test_db_name;

  /**
   * @brief Setup function to initialize environment for each test.
   *
   * This function ensures complete test isolation by:
   * 1. Creating a unique database for each test
   * 2. Clearing all global state variables
   * 3. Resetting all counters and IDs
   *
   * Test isolation is critical for reliable test execution.
   */
  void SetUp() override {
    const ::testing::TestInfo *const test_info =
      ::testing::UnitTest::GetInstance()->current_test_info();
    test_db_name = std::string("test_") +
                   test_info->test_suite_name() + "_" +
                   test_info->name() + ".db";
    // STEP 1: Reset ALL global state using master reset function
    // This single function replaces all the individual memset calls
    reset_all_carmaintenance_state();
    // STEP 2: Close any existing database connection
    close_database();
    // STEP 3: Remove any leftover test database files (defensive cleanup)
    remove(test_db_name.c_str());

    // STEP 4: Initialize fresh database for this test
    if (!init_database(test_db_name.c_str())) {
      FAIL() << "Failed to initialize database!";
    }

    // STEP 5: Verify clean state
    currentUserID = -1;
  }

  /**
   * @brief Cleanup function to remove any test artifacts after each test.
   *
   * This function ensures:
   * 1. Input streams are restored to normal
   * 2. Temporary test files are removed
   * 3. Database connections are closed
   * 4. Test database files are deleted
   * 5. All global state is cleared (defensive cleanup)
   *
   * The global state clearing here is defensive - it ensures
   * that even if SetUp fails, the next test starts clean.
   */
  void TearDown() override {
    // Restore standard input stream
#ifdef _WIN32
    freopen("CON", "r", stdin);
#else
    freopen("/dev/tty", "r", stdin);
#endif
    // Remove temporary test input file
    remove("test_input.txt");
    // Close database and remove test database file
    close_database();
    remove(test_db_name.c_str());
    // Defensive cleanup: Reset ALL global state using master reset function
    // This ensures next test starts clean even if something went wrong
    reset_all_carmaintenance_state();
    // Remove any remaining test database files
    remove("test_carmaintenance.db");
    remove("carmaintenance.db");
  }

  /**
   * @brief Simulates user input by redirecting it from a test file.
   * @param input The simulated input string.
   */
  void simulateUserInput(const std::string &input) {
    FILE *file = fopen("test_input.txt", "w");

    if (file) {
      fprintf(file, "%s", input.c_str());
      fclose(file);
    }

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

// ==================== Include Module Test Files ====================
// Note: These files contain TEST_F macros that use CarMaintenanceTest fixture

#include "authentication_test.cpp"
#include "database_test.cpp"
#include "diagnostic_test.cpp"
#include "expense_test.cpp"
#include "service_test.cpp"
#include "reminders_test.cpp"
#include "fuel_test.cpp"
#include "component_test.cpp"
#include "menu_test.cpp"
#include "security_test.cpp"
#include "transmission_security_test.cpp"
#include "transmission_test.cpp"
#include "wrapper_functions_test.cpp"
#include "console_io_test.cpp"
#include "service_history_console_io_test.cpp"
#include "maintenance_reminders_console_io_test.cpp"
#include "user_authentication_edge_test.cpp"
#include "database_edge_test.cpp"

/**
 * @brief Main function to run all tests.
 */
int main(int argc, char **argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
