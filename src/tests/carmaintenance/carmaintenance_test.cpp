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

#define USER_DATA_COMPRESSED_FILENAME "user_data.huf"
#define EXPENSES_FILENAME "expense_log.bin"
#define FILENAME "service_history.bin" /**< Filename for ServiceHistory */
#define REMINDERS_FILENAME "maintenance_reminders.bin"
#define COMPONENT_DATA_FILENAME "component_data.bin"

// Declaration of external variables for accessibility in testing
extern Reminder reminderHeap[MAX_REMINDERS];
extern int reminderCount;
extern int currentReminderID;
extern BPlusNode *root;
extern int currentID;


/**
 * @brief Test fixture class for Car Maintenance functions
 */
class CarMaintenanceTest : public ::testing::Test {
 protected:
  const char *testFilePath = "test_diagnostic_tool.bin";

  /**
   * @brief Setup function to initialize environment for each test.
   */
  void SetUp() override {
    remove(USER_DATA_COMPRESSED_FILENAME);
    remove(testFilePath);
    remove("diagnostic_tool.bin");
    diagnosticCount = 0;
    memset(diagnostics, 0, sizeof(diagnostics));
    memset(userTable, 0, sizeof(userTable));
    memset(expenseList, 0, sizeof(expenseList));
    remove(USER_DATA_COMPRESSED_FILENAME);
    remove(EXPENSES_FILENAME);
    currentExpenseID = 1;
    remove(FILENAME);
    root = NULL;
    currentID = 1;
    reminderCount = 0;
    currentReminderID = 1;
    remove(REMINDERS_FILENAME);
    front = 0;
    rear = -1;
    fuelRecordCount = 0;
    currentFuelID = 1;
    remove(COMPONENT_DATA_FILENAME);
    head = nullptr;
  }

  /**
   * @brief Cleanup function to remove any test artifacts after each test.
   */
  void TearDown() override {
    remove(USER_DATA_COMPRESSED_FILENAME);
    remove(EXPENSES_FILENAME);
    remove(testFilePath);
    remove("diagnostic_tool.bin");
    remove(FILENAME);
    root = NULL;
    currentID = 1;
    remove(REMINDERS_FILENAME);
    ComponentNode *current = head;
    ComponentNode *prev = nullptr;

    while (current != nullptr) {
      ComponentNode *next = XOR(prev, current->npx);
      prev = current;
      free(current);
      current = next;
    }

    head = nullptr;
    remove(COMPONENT_DATA_FILENAME);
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

// Tests the authenticateUser() function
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

// Tests Huffman compression and decompression functions
/**
 * @brief Tests the compression and decompression functionality using Huffman encoding.
 */
TEST_F(CarMaintenanceTest, HuffmanCompressDecompressTest) {
  unsigned char input[] = "hello huffman compression!";
  unsigned char *compressedData = nullptr;
  size_t compressedSize = 0;
  compress_buffer(input, sizeof(input), &compressedData, &compressedSize);
  ASSERT_NE(compressedData, nullptr);
  ASSERT_GT(compressedSize, 0);
  unsigned char *decompressedData = nullptr;
  size_t decompressedSize = 0;
  decompress_buffer(compressedData, compressedSize, &decompressedData, &decompressedSize);
  ASSERT_EQ(decompressedSize, sizeof(input));
  EXPECT_EQ(memcmp(input, decompressedData, sizeof(input)), 0) << "Decompressed data does not match original data.";
  free(compressedData);
  free(decompressedData);
}

// Tests save_users_to_file() and load_users_from_file() functions
/**
 * @brief Tests saving and loading user data to and from a file.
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

// Tests hash functions for uniqueness and range
/**
 * @brief Tests hashFunction1() and hashFunction2() to ensure they produce valid results within the expected range.
 */
TEST_F(CarMaintenanceTest, HashFunctionsTest) {
  int hash1 = hashFunction1("example");
  int hash2 = hashFunction2("example");
  EXPECT_GE(hash1, 0);
  EXPECT_LT(hash1, TABLE_SIZE);
  EXPECT_GE(hash2, 1);
  EXPECT_LT(hash2, TABLE_SIZE);
}

// Tests the guest mode activation function
/**
 * @brief Verifies that the guest_mode() function activates guest mode successfully.
 */
TEST_F(CarMaintenanceTest, GuestModeTest) {
  testing::internal::CaptureStdout();
  guest_mode();
  std::string output = testing::internal::GetCapturedStdout();
  EXPECT_EQ(output, "Guest mode Activated.\n");
}

// Tests the login function for correct user login
/**
 * @brief Verifies the login() function for successful login with correct credentials.
 */
TEST_F(CarMaintenanceTest, LoginTest) {
  addUser("user", "pass");  // Add a user to the system
  simulateUserInput("user\npass\n");  // Simulate user input for login
  testing::internal::CaptureStdout();
  login();
  std::string output = testing::internal::GetCapturedStdout();
  EXPECT_TRUE(output.find("Login successful.") != std::string::npos);
}

// Tests user registration functionality
/**
 * @brief Tests the register_user() function for new user registration.
 */
TEST_F(CarMaintenanceTest, RegisterUserTest) {
  simulateUserInput("2\nnewuser\nnewpass\n");  // Simulate user input for registration
  testing::internal::CaptureStdout();
  register_user();
  std::string output = testing::internal::GetCapturedStdout();
  EXPECT_TRUE(output.find("User registered successfully.") != std::string::npos);
}

// Tests add_diagnostic_for_the_car() function
/**
 * @brief Tests the functionality of adding diagnostics for a car.
 */
TEST_F(CarMaintenanceTest, AdddiagnosticForTheCarTest) {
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

// Tests the scan_performance_to_car() function for error scanning
/**
 * @brief Tests the scan_performance_to_car() function for detecting specified errors in car diagnostics.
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
  EXPECT_NE(output.find("diagnostic: engine | Found 1 instances of 'ERROR123' error code."), std::string::npos);
}

// Tests show_error_the_car() function for error display
/**
 * @brief Tests the display of diagnostic errors and performance in show_error_the_car() function.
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
  EXPECT_NE(output.find("diagnostic ID: 1, Name: engine"), std::string::npos);
  EXPECT_NE(output.find("  Error: ERROR123"), std::string::npos);
  EXPECT_NE(output.find("Engine Performance: 85"), std::string::npos);
}

// Tests the clear_log_the_car() function for clearing diagnostic logs
/**
 * @brief Tests the clear_log_the_car() function to ensure diagnostic logs are cleared correctly.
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
 * @brief Tests the save_diagnostic_data() and load_diagnostic_data() functions for data persistence.
 */
TEST_F(CarMaintenanceTest, SaveAndLoadDiagnosticDataTest) {
  // Set FILE_PATH to use the test file
  FILE_PATH = testFilePath;
  // Add a diagnostic
  diagnostic testdiagnostic;
  testdiagnostic.id = 1;
  strcpy(testdiagnostic.name, "engine");
  strcpy(testdiagnostic.errorLog[0], "ERROR123");
  testdiagnostic.errorCount = 1;
  testdiagnostic.enginePerformance = 85;
  diagnostics[diagnosticCount++] = testdiagnostic;
  // Save the diagnostic data
  save_diagnostic_data();
  // Reset diagnostic count and diagnostics array
  diagnosticCount = 0;
  memset(diagnostics, 0, sizeof(diagnostics));
  // Load the diagnostic data
  load_diagnostic_data();
  ASSERT_EQ(diagnosticCount, 1);
  EXPECT_EQ(diagnostics[0].id, 1);
  EXPECT_STREQ(diagnostics[0].name, "engine");
  EXPECT_EQ(diagnostics[0].errorCount, 1);
  EXPECT_STREQ(diagnostics[0].errorLog[0], "ERROR123");
  EXPECT_EQ(diagnostics[0].enginePerformance, 85);
}

/**
 * @brief Tests the KMP_search() function for pattern matching in text.
 */
TEST_F(CarMaintenanceTest, KMPAlgorithmTest) {
  const char *text = "engine error code ERROR123 detected";
  const char *pattern = "ERROR123";
  int found = KMP_search(text, pattern);
  EXPECT_EQ(found, 1) << "Pattern not found.";
  const char *missingPattern = "NOTFOUND";
  found = KMP_search(text, missingPattern);
  EXPECT_EQ(found, 0) << "Non-existent pattern was found.";
}

/**
 * @brief Tests the log_expense() function for correct expense logging.
 */
TEST_F(CarMaintenanceTest, LogExpenseTest) {
  simulateUserInput("Fuel\n2023-08\n100.50\n");
  log_expense();
  int categoryIndex = getCategoryIndex("Fuel");
  int monthIndex = getMonthIndex("2023-08");
  ASSERT_NE(categoryIndex, -1);
  ASSERT_NE(monthIndex, -1);
  ExpenseNode *node = expenseList[categoryIndex][monthIndex];
  ASSERT_NE(node, nullptr);
  EXPECT_EQ(node->data.amount, 100.50);
  EXPECT_STREQ(node->data.category, "Fuel");
  EXPECT_STREQ(node->data.date, "2023-08");
}

/**
 * @brief Tests the edit_expense() function to verify correct expense editing.
 */
TEST_F(CarMaintenanceTest, EditExpenseTest) {
  simulateUserInput("Fuel\n2023-08\n100.50\n");
  log_expense();
  int categoryIndex = getCategoryIndex("Fuel");
  int monthIndex = getMonthIndex("2023-08");
  ASSERT_NE(categoryIndex, -1);
  ASSERT_NE(monthIndex, -1);
  ExpenseNode *node = expenseList[categoryIndex][monthIndex];
  ASSERT_NE(node, nullptr);
  simulateUserInput("1\n150.75\n");
  edit_expense();
  EXPECT_EQ(node->data.amount, 150.75);
}

/**
 * @brief Tests the delete_expense() function to verify correct expense deletion.
 */
TEST_F(CarMaintenanceTest, DeleteExpenseTest) {
  simulateUserInput("Fuel\n2023-08\n100.50\n");
  log_expense();
  int categoryIndex = getCategoryIndex("Fuel");
  int monthIndex = getMonthIndex("2023-08");
  ASSERT_NE(categoryIndex, -1);
  ASSERT_NE(monthIndex, -1);
  ExpenseNode *node = expenseList[categoryIndex][monthIndex];
  ASSERT_NE(node, nullptr);
  simulateUserInput("1\n");
  delete_expense();
  EXPECT_EQ(expenseList[categoryIndex][monthIndex], nullptr);
}

/**
 * @brief Tests the generate_expense_report() function for correct report generation.
 */
TEST_F(CarMaintenanceTest, GenerateExpenseReportTest) {
  simulateUserInput("Fuel\n2023-08\n100.50\n");
  log_expense();
  simulateUserInput("Repair\n2023-08\n200.75\n");
  log_expense();
  testing::internal::CaptureStdout();
  generate_expense_report();
  std::string output = testing::internal::GetCapturedStdout();
  EXPECT_TRUE(output.find("Total Expenses: 301.25") != std::string::npos);
}

/**
 * @brief Tests save_expenses_to_file() and load_expenses_from_file() functions for expense data persistence.
 */
TEST_F(CarMaintenanceTest, SaveAndLoadExpensesTest) {
  simulateUserInput("Fuel\n2023-08\n100.50\n");
  log_expense();
  simulateUserInput("Repair\n2023-08\n200.75\n");
  log_expense();
  save_expenses_to_file();
  memset(expenseList, 0, sizeof(expenseList));
  load_expenses_from_file();
  int categoryIndexFuel = getCategoryIndex("Fuel");
  int monthIndex = getMonthIndex("2023-08");
  int categoryIndexRepair = getCategoryIndex("Repair");
  ASSERT_NE(categoryIndexFuel, -1);
  ASSERT_NE(categoryIndexRepair, -1);
  ASSERT_NE(monthIndex, -1);
  ExpenseNode *nodeFuel = expenseList[categoryIndexFuel][monthIndex];
  ExpenseNode *nodeRepair = expenseList[categoryIndexRepair][monthIndex];
  ASSERT_NE(nodeFuel, nullptr);
  ASSERT_NE(nodeRepair, nullptr);
  EXPECT_EQ(nodeFuel->data.amount, 100.50);
  EXPECT_EQ(nodeRepair->data.amount, 200.75);
}

/**
 * @brief Tests getCategoryIndex() for valid and invalid category names.
 */
TEST_F(CarMaintenanceTest, GetCategoryIndexTest) {
  EXPECT_EQ(getCategoryIndex("Fuel"), 0);
  EXPECT_EQ(getCategoryIndex("Repair"), 1);
  EXPECT_EQ(getCategoryIndex("NonExistent"), -1);
}

/**
 * @brief Tests getMonthIndex() function for valid and invalid month formats.
 */
TEST_F(CarMaintenanceTest, GetMonthIndexTest) {
  EXPECT_EQ(getMonthIndex("2023-08"), 7);
  EXPECT_EQ(getMonthIndex("2023-12"), 11);
  EXPECT_EQ(getMonthIndex("2023-13"), -1);
  EXPECT_EQ(getMonthIndex("invalid-date"), -1);
}

/**
 * @brief Tests view_expenses() function for correct behavior with an empty expense list.
 */
TEST_F(CarMaintenanceTest, ViewExpensesEmptyTest) {
  testing::internal::CaptureStdout();
  view_expenses();
  std::string output = testing::internal::GetCapturedStdout();
  EXPECT_TRUE(output.find("Expense Log") != std::string::npos);
  EXPECT_TRUE(output.find("ID") == std::string::npos);
}

/**
 * @brief Tests generate_expense_report() function for correct output with an empty expense list.
 */
TEST_F(CarMaintenanceTest, GenerateExpenseReportEmptyTest) {
  testing::internal::CaptureStdout();
  generate_expense_report();
  std::string output = testing::internal::GetCapturedStdout();
  EXPECT_TRUE(output.find("Total Expenses: 0.00") != std::string::npos);
}

/**
 * @brief Tests save_expenses_to_file() function for successful file saving.
 */
TEST_F(CarMaintenanceTest, SaveExpensesToFileTest) {
  simulateUserInput("Fuel\n2023-08\n100.50\n");
  log_expense();
  save_expenses_to_file();
  FILE *file = fopen(EXPENSES_FILENAME, "rb");
  ASSERT_NE(file, nullptr) << "Expenses file was not saved.";
  fclose(file);
}

/**
 * @brief Tests load_expenses_from_file() function for successful file loading.
 */
TEST_F(CarMaintenanceTest, LoadExpensesFromFileTest) {
  simulateUserInput("Fuel\n2023-08\n100.50\n");
  log_expense();
  save_expenses_to_file();
  memset(expenseList, 0, sizeof(expenseList));
  load_expenses_from_file();
  int categoryIndex = getCategoryIndex("Fuel");
  int monthIndex = getMonthIndex("2023-08");
  ASSERT_NE(categoryIndex, -1);
  ASSERT_NE(monthIndex, -1);
  ExpenseNode *node = expenseList[categoryIndex][monthIndex];
  ASSERT_NE(node, nullptr) << "Expenses file was not loaded correctly.";
  EXPECT_EQ(node->data.amount, 100.50);
  EXPECT_STREQ(node->data.category, "Fuel");
  EXPECT_STREQ(node->data.date, "2023-08");
}

/**
 * @brief Tests log_expense() function with invalid category and date formats.
 */
TEST_F(CarMaintenanceTest, LogExpenseInvalidCategoryTest) {
  simulateUserInput("InvalidCategory\n2023-08\n100.50\n");
  testing::internal::CaptureStdout();
  log_expense();
  std::string output = testing::internal::GetCapturedStdout();
  EXPECT_TRUE(output.find("Invalid category or date format.") != std::string::npos);
}

TEST_F(CarMaintenanceTest, LogExpenseInvalidDateTest) {
  simulateUserInput("Fuel\ninvalid-date\n100.50\n");
  testing::internal::CaptureStdout();
  log_expense();
  std::string output = testing::internal::GetCapturedStdout();
  EXPECT_TRUE(output.find("Invalid category or date format.") != std::string::npos);
}

/**
 * @brief Tests log_service() function for successful service logging.
 */
TEST_F(CarMaintenanceTest, LogServiceTest) {
  std::string input = "2023-10-20\nOilChange\nMechanicX\n150.0\n";
  simulateUserInput(input);
  std::string output = captureOutput(log_service);
  EXPECT_NE(output.find("Service logged successfully."), std::string::npos);
  ASSERT_NE(root, nullptr);
  EXPECT_EQ(root->count, 1);
  EXPECT_EQ(root->entries[0].id, 1);
  EXPECT_STREQ(root->entries[0].date, "2023-10-20");
  EXPECT_STREQ(root->entries[0].type, "OilChange");
  EXPECT_STREQ(root->entries[0].provider, "MechanicX");
  EXPECT_DOUBLE_EQ(root->entries[0].cost, 150.0);
  FILE *file = fopen(FILENAME, "rb");
  ASSERT_NE(file, nullptr);
  ServiceEntry entry;
  size_t read = fread(&entry, sizeof(ServiceEntry), 1, file);
  fclose(file);
  EXPECT_EQ(read, 1);
  EXPECT_EQ(entry.id, 1);
  EXPECT_STREQ(entry.date, "2023-10-20");
  EXPECT_STREQ(entry.type, "OilChange");
  EXPECT_STREQ(entry.provider, "MechanicX");
  EXPECT_DOUBLE_EQ(entry.cost, 150.0);
}

/**
 * @brief Tests edit_service_entry() function for correct service entry update.
 */
TEST_F(CarMaintenanceTest, EditServiceEntryTest) {
  std::string inputAdd = "2023-10-20\nOilChange\nMechanicX\n150.0\n";
  simulateUserInput(inputAdd);
  captureOutput(log_service);
  std::string inputEdit = "1\nTireRotation\nMechanicY\n100.0\n";
  simulateUserInput(inputEdit);
  std::string output = captureOutput(edit_service_entry);
  EXPECT_NE(output.find("Service entry updated successfully."), std::string::npos);
  ASSERT_NE(root, nullptr);
  EXPECT_EQ(root->count, 1);
  EXPECT_EQ(root->entries[0].id, 1);
  EXPECT_STREQ(root->entries[0].type, "TireRotation");
  EXPECT_STREQ(root->entries[0].provider, "MechanicY");
  EXPECT_DOUBLE_EQ(root->entries[0].cost, 100.0);
  FILE *file = fopen(FILENAME, "rb");
  ASSERT_NE(file, nullptr);
  ServiceEntry entry;
  size_t read = fread(&entry, sizeof(ServiceEntry), 1, file);
  fclose(file);
  EXPECT_EQ(read, 1);
  EXPECT_EQ(entry.id, 1);
  EXPECT_STREQ(entry.type, "TireRotation");
  EXPECT_STREQ(entry.provider, "MechanicY");
  EXPECT_DOUBLE_EQ(entry.cost, 100.0);
}

/**
 * @brief Tests edit_service_entry() function with non-existent ID.
 */
TEST_F(CarMaintenanceTest, EditNonExistentServiceEntryTest) {
  std::string inputEdit = "1\n";
  simulateUserInput(inputEdit);
  std::string output = captureOutput(edit_service_entry);
  EXPECT_NE(output.find("Service entry not found."), std::string::npos);
}

/**
 * @brief Tests delete_service_entry() function for successful service entry deletion.
 */
TEST_F(CarMaintenanceTest, DeleteServiceEntryTest) {
  std::string inputAdd = "2023-10-20\nOilChange\nMechanicX\n150.0\n";
  simulateUserInput(inputAdd);
  captureOutput(log_service);
  std::string inputDelete = "1\n";
  simulateUserInput(inputDelete);
  std::string output = captureOutput(delete_service_entry);
  EXPECT_NE(output.find("Service entry deleted successfully."), std::string::npos);
  ASSERT_NE(root, nullptr);
  EXPECT_EQ(root->count, 0);
  FILE *file = fopen(FILENAME, "rb");
  ASSERT_NE(file, nullptr);
  ServiceEntry entry;
  size_t read = fread(&entry, sizeof(ServiceEntry), 1, file);
  fclose(file);
  EXPECT_EQ(read, 0);
}

/**
 * @brief Tests delete_service_entry() function with non-existent ID.
 */
TEST_F(CarMaintenanceTest, DeleteNonExistentServiceEntryTest) {
  std::string inputDelete = "1\n";
  simulateUserInput(inputDelete);
  std::string output = captureOutput(delete_service_entry);
  EXPECT_NE(output.find("Service entry not found."), std::string::npos);
}

/**
 * @brief Tests the view_service_history function.
 */
TEST_F(CarMaintenanceTest, ViewServiceHistoryTest) {
  std::string output = captureOutput(view_service_history);
  EXPECT_NE(output.find("No service history available."), std::string::npos);
  std::string inputAdd1 = "2023-10-20\nOilChange\nMechanicX\n150.0\n";
  simulateUserInput(inputAdd1);
  captureOutput(log_service);
  std::string inputAdd2 = "2023-10-21\nTireRotation\nMechanicY\n100.0\n";
  simulateUserInput(inputAdd2);
  captureOutput(log_service);
  output = captureOutput(view_service_history);
  EXPECT_NE(output.find("ID: 1, Date: 2023-10-20, Type: OilChange, Provider: MechanicX, Cost: 150.00"), std::string::npos);
  EXPECT_NE(output.find("ID: 2, Date: 2023-10-21, Type: TireRotation, Provider: MechanicY, Cost: 100.00"), std::string::npos);
}

/**
 * @brief Tests the save_service_history and load_service_history functions.
 */
TEST_F(CarMaintenanceTest, SaveAndLoadServiceHistoryTest) {
  std::string inputAdd1 = "2023-10-20\nOilChange\nMechanicX\n150.0\n";
  simulateUserInput(inputAdd1);
  captureOutput(log_service);
  std::string inputAdd2 = "2023-10-21\nTireRotation\nMechanicY\n100.0\n";
  simulateUserInput(inputAdd2);
  captureOutput(log_service);
  save_service_history();
  root = NULL;
  currentID = 1;
  load_service_history();
  ASSERT_NE(root, nullptr);
  EXPECT_EQ(root->count, 2);
  EXPECT_EQ(root->entries[0].id, 1);
  EXPECT_STREQ(root->entries[0].date, "2023-10-20");
  EXPECT_STREQ(root->entries[0].type, "OilChange");
  EXPECT_STREQ(root->entries[0].provider, "MechanicX");
  EXPECT_DOUBLE_EQ(root->entries[0].cost, 150.0);
  EXPECT_EQ(root->entries[1].id, 2);
  EXPECT_STREQ(root->entries[1].date, "2023-10-21");
  EXPECT_STREQ(root->entries[1].type, "TireRotation");
  EXPECT_STREQ(root->entries[1].provider, "MechanicY");
  EXPECT_DOUBLE_EQ(root->entries[1].cost, 100.0);
}

/**
 * @brief Tests load_service_history when the file is missing.
 */
TEST_F(CarMaintenanceTest, LoadServiceHistoryNoFileTest) {
  remove(FILENAME);
  testing::internal::CaptureStderr();
  load_service_history();
  std::string output = testing::internal::GetCapturedStderr();
  EXPECT_NE(output.find("Error opening file for reading"), std::string::npos);
}

/**
 * @brief Tests save_service_history with a write-protected file.
 */
TEST_F(CarMaintenanceTest, SaveServiceHistoryErrorTest) {
  FILE *file = fopen(FILENAME, "w");
  fclose(file);
  chmod(FILENAME, 0444);
  testing::internal::CaptureStderr();
  save_service_history();
  std::string output = testing::internal::GetCapturedStderr();
  EXPECT_NE(output.find("Error opening file for writing"), std::string::npos);
  chmod(FILENAME, 0644);
}

/**
 * @brief Tests insertNonFull by adding an entry to a non-full B+ tree node.
 */
TEST_F(CarMaintenanceTest, InsertNonFullTest) {
  BPlusNode *node = createNode(true);
  ServiceEntry entry;
  entry.id = 1;
  strcpy(entry.date, "2023-10-20");
  strcpy(entry.type, "OilChange");
  strcpy(entry.provider, "MechanicX");
  entry.cost = 150.0;
  insertNonFull(node, entry);
  EXPECT_EQ(node->count, 1);
  EXPECT_EQ(node->entries[0].id, 1);
  EXPECT_STREQ(node->entries[0].date, "2023-10-20");
}

/**
 * @brief Tests splitChild function for splitting a full child node in B+ tree.
 */
TEST_F(CarMaintenanceTest, SplitChildTest) {
  BPlusNode *child = createNode(true);
  child->count = MAX_ENTRIES;

  for (int i = 0; i < MAX_ENTRIES; ++i) {
    child->entries[i].id = i + 1;
    sprintf(child->entries[i].date, "2023-10-%02d", i + 1);
  }

  BPlusNode *parent = createNode(false);
  parent->children[0] = child;
  splitChild(parent, 0, child);
  EXPECT_EQ(parent->count, 1);
  EXPECT_STREQ(parent->entries[0].date, child->entries[MIN_ENTRIES].date);
  EXPECT_EQ(child->count, MIN_ENTRIES);
}

/**
 * @brief Tests createNode function to verify leaf and internal node creation.
 */
TEST_F(CarMaintenanceTest, CreateNodeTest) {
  BPlusNode *leafNode = createNode(true);
  EXPECT_TRUE(leafNode->isLeaf);
  EXPECT_EQ(leafNode->count, 0);
  EXPECT_EQ(leafNode->next, nullptr);
  BPlusNode *internalNode = createNode(false);
  EXPECT_FALSE(internalNode->isLeaf);
  EXPECT_EQ(internalNode->count, 0);
  EXPECT_EQ(internalNode->next, nullptr);
}

/**
 * @brief Tests the traverse function.
 */
TEST_F(CarMaintenanceTest, TraverseTest) {
  std::string inputAdd1 = "2023-10-20\nServiceA\nProviderA\n100.0\n";
  simulateUserInput(inputAdd1);
  captureOutput(log_service);
  std::string inputAdd2 = "2023-10-21\nServiceB\nProviderB\n200.0\n";
  simulateUserInput(inputAdd2);
  captureOutput(log_service);
  testing::internal::CaptureStdout();
  traverse(root);
  std::string output = testing::internal::GetCapturedStdout();
  EXPECT_NE(output.find("2023-10-20"), std::string::npos);
  EXPECT_NE(output.find("2023-10-21"), std::string::npos);
}

/**
 * @brief Tests the add_reminder function by adding a new reminder.
 */
TEST_F(CarMaintenanceTest, AddReminderTest) {
  std::string input = "Change oil\n5000\n";
  simulateUserInput(input);
  std::string output = captureOutput(add_reminder);
  EXPECT_NE(output.find("Reminder added successfully."), std::string::npos);
  EXPECT_EQ(reminderCount, 1);
  EXPECT_EQ(reminderHeap[0].id, 1);
  EXPECT_STREQ(reminderHeap[0].description, "Change oil");
  EXPECT_EQ(reminderHeap[0].priority, 5000);
  FILE *file = fopen(REMINDERS_FILENAME, "rb");
  ASSERT_NE(file, nullptr);
  Reminder remindersFromFile[MAX_REMINDERS];
  size_t count = fread(remindersFromFile, sizeof(Reminder), MAX_REMINDERS, file);
  fclose(file);
  EXPECT_EQ(count, 1);
  EXPECT_EQ(remindersFromFile[0].id, 1);
  EXPECT_STREQ(remindersFromFile[0].description, "Change oil");
  EXPECT_EQ(remindersFromFile[0].priority, 5000);
}

/**
 * @brief Tests heapifyUp function by adding reminders in a heap.
 */
TEST_F(CarMaintenanceTest, HeapifyUpTest) {
  reminderHeap[0].id = 1;
  strcpy(reminderHeap[0].description, "Reminder 1");
  reminderHeap[0].priority = 5000;
  reminderCount++;
  reminderHeap[1].id = 2;
  strcpy(reminderHeap[1].description, "Reminder 2");
  reminderHeap[1].priority = 3000;
  reminderCount++;
  heapifyUp(1);
  EXPECT_EQ(reminderHeap[0].id, 2);
  EXPECT_EQ(reminderHeap[0].priority, 3000);
  EXPECT_EQ(reminderHeap[1].id, 1);
  EXPECT_EQ(reminderHeap[1].priority, 5000);
}

/**
 * @brief Tests view_reminders by checking an empty and populated list.
 */
TEST_F(CarMaintenanceTest, ViewRemindersTest) {
  std::string output = captureOutput(view_reminders);
  EXPECT_NE(output.find("No reminders available."), std::string::npos);
  std::string input = "Check brakes\n10000\nReplace air filter\n7000\n";
  simulateUserInput(input);
  captureOutput(add_reminder);
  captureOutput(add_reminder);
  output = captureOutput(view_reminders);
  EXPECT_NE(output.find("ID: 1, Description: Check brakes, Priority: 10000"), std::string::npos);
  EXPECT_NE(output.find("ID: 2, Description: Replace air filter, Priority: 7000"), std::string::npos);
}

/**
 * @brief Tests the edit_reminder function by editing an existing reminder.
 */
TEST_F(CarMaintenanceTest, EditReminderTest) {
  std::string input = "Check brakes\n10000\n";
  simulateUserInput(input);
  captureOutput(add_reminder);
  std::string editInput = "1\nCheck tires\n8000\n";
  simulateUserInput(editInput);
  std::string output = captureOutput(edit_reminder);
  EXPECT_NE(output.find("Reminder updated successfully."), std::string::npos);
  EXPECT_STREQ(reminderHeap[0].description, "Check tires");
  EXPECT_EQ(reminderHeap[0].priority, 8000);
}

/**
 * @brief Tests the delete_reminder function by deleting a reminder from the list.
 */
TEST_F(CarMaintenanceTest, DeleteReminderTest) {
  std::string input = "Check brakes\n10000\nReplace air filter\n7000\n";
  simulateUserInput(input);
  captureOutput(add_reminder);
  captureOutput(add_reminder);
  std::string deleteInput = "2\n";
  simulateUserInput(deleteInput);
  std::string output = captureOutput(delete_reminder);
  EXPECT_NE(output.find("Reminder deleted successfully."), std::string::npos);
  EXPECT_EQ(reminderCount, 1);
  EXPECT_EQ(reminderHeap[0].id, 1);
  EXPECT_STREQ(reminderHeap[0].description, "Check brakes");
}

/**
 * @brief Tests saving and loading of reminders to and from a file.
 */
TEST_F(CarMaintenanceTest, SaveAndLoadRemindersTest) {
  std::string input = "Check brakes\n10000\nReplace air filter\n7000\n";
  simulateUserInput(input);
  captureOutput(add_reminder);
  captureOutput(add_reminder);
  save_reminders_to_file();
  reminderCount = 0;
  load_reminders_from_file();
  EXPECT_EQ(reminderCount, 2);
  EXPECT_EQ(reminderHeap[0].id, 2);
  EXPECT_STREQ(reminderHeap[0].description, "Replace air filter");
  EXPECT_EQ(reminderHeap[0].priority, 7000);
  EXPECT_EQ(reminderHeap[1].id, 1);
  EXPECT_STREQ(reminderHeap[1].description, "Check brakes");
  EXPECT_EQ(reminderHeap[1].priority, 10000);
}

/**
 * @brief Tests editing a non-existent reminder, expecting an error message.
 */
TEST_F(CarMaintenanceTest, EditNonExistentReminderTest) {
  std::string editInput = "1\n";
  simulateUserInput(editInput);
  std::string output = captureOutput(edit_reminder);
  EXPECT_NE(output.find("Reminder not found."), std::string::npos);
}

/**
 * @brief Tests deleting a non-existent reminder, expecting an error message.
 */
TEST_F(CarMaintenanceTest, DeleteNonExistentReminderTest) {
  std::string deleteInput = "1\n";
  simulateUserInput(deleteInput);
  std::string output = captureOutput(delete_reminder);
  EXPECT_NE(output.find("Reminder not found."), std::string::npos);
}

/**
 * @brief Tests adding reminders until the heap is full.
 */
TEST_F(CarMaintenanceTest, AddRemindersUntilFullTest) {
  for (int i = 0; i < MAX_REMINDERS; i++) {
    char description[50];
    sprintf(description, "Reminder %d", i + 1);
    int priority = (i + 1) * 1000;
    std::string input = std::string(description) + "\n" + std::to_string(priority) + "\n";
    simulateUserInput(input);
    captureOutput(add_reminder);
  }

  EXPECT_EQ(reminderCount, MAX_REMINDERS);
  std::string input = "Extra reminder\n1000000\n";
  simulateUserInput(input);
  std::string output = captureOutput(add_reminder);
  EXPECT_NE(output.find("Reminder list is full."), std::string::npos);
}

/**
 * @brief Tests the save_reminders_to_file function with a write-protected file.
 */
TEST_F(CarMaintenanceTest, SaveRemindersToFileErrorTest) {
  FILE *file = fopen(REMINDERS_FILENAME, "w");
  fclose(file);
  chmod(REMINDERS_FILENAME, 0444);
  testing::internal::CaptureStderr();
  save_reminders_to_file();
  std::string errorOutput = testing::internal::GetCapturedStderr();
  EXPECT_NE(errorOutput.find("Error opening file for writing"), std::string::npos);
  chmod(REMINDERS_FILENAME, 0644);
}

/**
 * @brief Tests load_reminders_from_file when the file is missing.
 */
TEST_F(CarMaintenanceTest, LoadRemindersFromFileErrorTest) {
  remove(REMINDERS_FILENAME);
  testing::internal::CaptureStderr();
  load_reminders_from_file();
  std::string errorOutput = testing::internal::GetCapturedStderr();
  EXPECT_NE(errorOutput.find("Error opening file for reading"), std::string::npos);
}

/**
 * @brief Tests heap property after multiple reminders are added.
 */
TEST_F(CarMaintenanceTest, HeapPropertyTest) {
  int priorities[] = { 5000, 3000, 4000, 2000, 1000 };
  const char *descriptions[] = { "R1", "R2", "R3", "R4", "R5" };

  for (int i = 0; i < 5; i++) {
    std::string input = std::string(descriptions[i]) + "\n" + std::to_string(priorities[i]) + "\n";
    simulateUserInput(input);
    captureOutput(add_reminder);
  }

  EXPECT_EQ(reminderHeap[0].priority, 1000);
  EXPECT_STREQ(reminderHeap[0].description, "R5");
}

/**
 * @brief Tests adding a fuel record to the system.
 */
TEST_F(CarMaintenanceTest, AddFuelRecord) {
  simulateUserInput("100.0\n10.0\n");
  add_fuel_record();
  EXPECT_EQ(fuelRecordCount, 1);
  EXPECT_EQ(fuelQueue[front].id, 1);
  EXPECT_EQ(fuelQueue[front].distance, 100.0);
  EXPECT_EQ(fuelQueue[front].fuel, 10.0);
}

/**
 * @brief Tests adding a second fuel record.
 */
TEST_F(CarMaintenanceTest, AddSecondFuelRecord) {
  simulateUserInput("100.0\n10.0\n");
  add_fuel_record();
  simulateUserInput("200.0\n20.0\n");
  add_fuel_record();
  EXPECT_EQ(fuelRecordCount, 2);
  EXPECT_EQ(fuelQueue[front].id, 1);
  EXPECT_EQ(fuelQueue[front + 1].id, 2);
}

/**
 * @brief Tests the queue overflow behavior in add_fuel_record function.
 */
TEST_F(CarMaintenanceTest, QueueOverflow) {
  simulateUserInput("100.0\n10.0\n");
  add_fuel_record();
  simulateUserInput("200.0\n20.0\n");
  add_fuel_record();
  simulateUserInput("300.0\n30.0\n");
  add_fuel_record();
  EXPECT_EQ(fuelRecordCount, 3);
  EXPECT_EQ(fuelQueue[front].id, 1);
}

/**
 * @brief Tests generating a fuel efficiency report.
 */
TEST_F(CarMaintenanceTest, GenerateFuelEfficiencyReport) {
  simulateUserInput("100.0\n10.0\n");
  add_fuel_record();
  simulateUserInput("200.0\n20.0\n");
  add_fuel_record();
  simulateUserInput("300.0\n30.0\n");
  add_fuel_record();
  generate_fuel_efficiency_report();
  double totalDistance = 0;
  double totalFuel = 0;
  int index = front;

  for (int i = 0; i < fuelRecordCount; i++) {
    totalDistance += fuelQueue[index].distance;
    totalFuel += fuelQueue[index].fuel;
    index = (index + 1) % MAX_RECORDS;
  }

  double expectedTotalDistance = 100.0 + 200.0 + 300.0;
  double expectedTotalFuel = 10.0 + 20.0 + 30.0;
  double expectedEfficiency = expectedTotalDistance / expectedTotalFuel;
  EXPECT_EQ(fuelRecordCount, 3);
  EXPECT_DOUBLE_EQ(totalDistance, expectedTotalDistance);
  EXPECT_DOUBLE_EQ(totalFuel, expectedTotalFuel);
  EXPECT_DOUBLE_EQ(totalDistance / totalFuel, expectedEfficiency);
  testing::internal::CaptureStdout();
  generate_fuel_efficiency_report();
  std::string output = testing::internal::GetCapturedStdout();
  EXPECT_NE(output.find("Total Distance: 600.00 km"), std::string::npos);
  EXPECT_NE(output.find("Total Fuel Consumed: 60.00 liters"), std::string::npos);
  EXPECT_NE(output.find("Average Fuel Efficiency: 10.00 km per liter"), std::string::npos);
}

/**
 * @brief Tests saving fuel efficiency records to a file.
 */
TEST_F(CarMaintenanceTest, SaveFuelRecordsToFile) {
  simulateUserInput("100.0\n10.0\n");
  add_fuel_record();
  simulateUserInput("200.0\n20.0\n");
  add_fuel_record();
  save_fuel_records_to_file();
  FILE *file = fopen(FUEL_EFFICIENCY_FILENAME, "rb");
  ASSERT_NE(file, nullptr);
  fclose(file);
}

/**
 * @brief Tests loading fuel efficiency records from a file.
 */
TEST_F(CarMaintenanceTest, LoadFuelRecordsFromFile) {
  simulateUserInput("100.0\n10.0\n");
  add_fuel_record();
  simulateUserInput("200.0\n20.0\n");
  add_fuel_record();
  save_fuel_records_to_file();
  load_fuel_records_from_file();
  EXPECT_EQ(fuelRecordCount, 4);
  EXPECT_EQ(fuelQueue[front].id, 1);
  EXPECT_EQ(fuelQueue[front + 1].id, 2);
}

/**
 * @brief Tests the dequeue function for removing a record from the queue.
 */
TEST_F(CarMaintenanceTest, DequeueFunction) {
  simulateUserInput("100.0\n10.0\n");
  add_fuel_record();
  simulateUserInput("200.0\n20.0\n");
  add_fuel_record();
  simulateUserInput("300.0\n30.0\n");
  add_fuel_record();
  FuelRecord removedRecord = dequeue();
  EXPECT_EQ(fuelRecordCount, 2);
  EXPECT_EQ(removedRecord.id, 1);
  EXPECT_EQ(fuelQueue[front].id, 2);
}

/**
 * @brief Tests queue overflow by adding a record when the queue is full.
 */
TEST_F(CarMaintenanceTest, EnqueueWhenFull) {
  for (int i = 0; i < MAX_RECORDS; ++i) {
    simulateUserInput("100.0\n10.0\n");
    add_fuel_record();
  }

  int initialRecordCount = fuelRecordCount;
  simulateUserInput("150.0\n15.0\n");
  add_fuel_record();
  EXPECT_EQ(fuelRecordCount, MAX_RECORDS);
  EXPECT_EQ(fuelQueue[front].id, 2);
}

/**
 * @brief Tests loading fuel records from an empty file.
 */
TEST_F(CarMaintenanceTest, LoadFuelRecordsFromEmptyFile) {
  FILE *file = fopen(FUEL_EFFICIENCY_FILENAME, "wb");

  if (file) fclose(file);

  load_fuel_records_from_file();
  EXPECT_EQ(fuelRecordCount, 0);
}

/**
 * @brief Tests adding a component status to the system.
 */
TEST_F(CarMaintenanceTest, AddComponentStatusTest) {
  simulateUserInput("Engine\nNew\n");
  add_component_status();
  ASSERT_NE(head, nullptr);
  EXPECT_STREQ(head->data.name, "Engine");
  EXPECT_STREQ(head->data.status, "New");
}

/**
 * @brief Tests deleting a component status.
 */
TEST_F(CarMaintenanceTest, DeleteComponentStatusTest) {
  simulateUserInput("Engine\nNew\n");
  add_component_status();
  simulateUserInput("Engine\n");
  delete_component_status();
  EXPECT_EQ(head, nullptr);
}

/**
 * @brief Tests updating a component status.
 */
TEST_F(CarMaintenanceTest, UpdateComponentStatusTest) {
  simulateUserInput("Engine\nNew\n");
  add_component_status();
  simulateUserInput("Engine\nNeedsRepair\n");
  update_component_status();
  ASSERT_NE(head, nullptr);
  EXPECT_STREQ(head->data.status, "NeedsRepair");
}

/**
 * @brief Tests saving components to a file.
 */
TEST_F(CarMaintenanceTest, SaveComponentsToFileTest) {
  simulateUserInput("Engine\nNew\n");
  add_component_status();
  simulateUserInput("Tire\nUsed\n");
  add_component_status();
  save_components_to_file();
  FILE *file = fopen(COMPONENT_DATA_FILENAME, "rb");
  ASSERT_NE(file, nullptr);
  fclose(file);
}

/**
 * @brief Tests loading components from a file.
 */
TEST_F(CarMaintenanceTest, LoadComponentsFromFileTest) {
  simulateUserInput("Engine\nNew\n");
  add_component_status();
  simulateUserInput("Tire\nUsed\n");
  add_component_status();
  save_components_to_file();
  ComponentNode *current = head;
  ComponentNode *prev = nullptr;

  while (current != nullptr) {
    ComponentNode *next = XOR(prev, current->npx);
    prev = current;
    free(current);
    current = next;
  }

  head = nullptr;
  load_components_from_file();
  ASSERT_NE(head, nullptr);
  EXPECT_STREQ(head->data.name, "Engine");
  EXPECT_STREQ(head->data.status, "New");
  ComponentNode *secondNode = XOR(nullptr, head->npx);
  ASSERT_NE(secondNode, nullptr);
  EXPECT_STREQ(secondNode->data.name, "Tire");
  EXPECT_STREQ(secondNode->data.status, "Used");
}

/**
 * @brief Tests attempting to delete a non-existent component.
 */
TEST_F(CarMaintenanceTest, DeleteNonExistentComponentTest) {
  simulateUserInput("NonExistentComponent\n");
  testing::internal::CaptureStdout();
  delete_component_status();
  std::string output = testing::internal::GetCapturedStdout();
  EXPECT_TRUE(output.find("Component not found.") != std::string::npos);
}

/**
 * @brief Tests attempting to update a non-existent component.
 */
TEST_F(CarMaintenanceTest, UpdateNonExistentComponentTest) {
  simulateUserInput("NonExistentComponent\nNeedsRepair\n");
  testing::internal::CaptureStdout();
  update_component_status();
  std::string output = testing::internal::GetCapturedStdout();
  EXPECT_TRUE(output.find("Component not found.") != std::string::npos);
}

/* Menu Test */

/**
 * @brief Tests navigation to the User Authentication menu and back to the Main Menu.
 */
TEST_F(CarMaintenanceTest, UserAuthenticationMenuNavigationTest) {
    simulateUserInput("0\n");  // Access "User Authentication" and return to Main Menu
    std::string output = captureOutput(main_menu);

    EXPECT_NE(output.find("Main Menu"), std::string::npos);
    EXPECT_NE(output.find("User Authentication"), std::string::npos);
}

/**
 * @brief Tests navigation within the Service History Tracking menu and checks if relevant options are available.
 */
TEST_F(CarMaintenanceTest, ServiceHistoryTrackingMenuNavigationTest) {
    simulateUserInput("1\n2\na\na\na\n1\n1\na\na\na\n0\n0\n");  // Access "Service History Tracking" and return to Main Menu
    std::string output = captureOutput(main_menu);

    EXPECT_NE(output.find("Main Menu"), std::string::npos);
    EXPECT_NE(output.find("Service History Tracking"), std::string::npos);
    EXPECT_NE(output.find("Maintenance Reminders"), std::string::npos);
    EXPECT_NE(output.find("Expense Logging"), std::string::npos);
    EXPECT_NE(output.find("Fuel Efficiency Reports"), std::string::npos);
    EXPECT_NE(output.find("Diagnostic Tools"), std::string::npos);
    EXPECT_NE(output.find("Component Status"), std::string::npos);
}

/**
 * @brief Tests complete navigation within the Maintenance Reminders menu.
 */
TEST_F(CarMaintenanceTest, MaintenanceRemindersMenuNavigationTest) {
    simulateUserInput("1\n3\n\n3\n0\n0\n"); // Login, Access Maintenance Reminders, Set Reminder, Back to Main Menu
    std::string output = captureOutput(main_menu);

    EXPECT_NE(output.find("Main Menu"), std::string::npos);
    EXPECT_NE(output.find("Maintenance Reminders"), std::string::npos);
    EXPECT_NE(output.find("Set Reminder"), std::string::npos);
    EXPECT_NE(output.find("View Reminders"), std::string::npos);
    EXPECT_NE(output.find("Edit Reminder"), std::string::npos);
    EXPECT_NE(output.find("Delete Reminder"), std::string::npos);
    EXPECT_NE(output.find("Exiting..."), std::string::npos);
}

/**
 * @brief Tests complete navigation within the Service History Tracking menu.
 */
TEST_F(CarMaintenanceTest, ServiceHistoryTrackingMenuNavigationTest1) {
    simulateUserInput("1\n3\n\n2\n0\n0\n"); // Login, Access Service History Tracking, Log Service, Back to Main Menu
    std::string output = captureOutput(main_menu);

    EXPECT_NE(output.find("Main Menu"), std::string::npos);
    EXPECT_NE(output.find("Service History Tracking"), std::string::npos);
    EXPECT_NE(output.find("Log Service"), std::string::npos);
    EXPECT_NE(output.find("View Service History"), std::string::npos);
    EXPECT_NE(output.find("Edit Service Entry"), std::string::npos);
    EXPECT_NE(output.find("Delete Service Entry"), std::string::npos);
    EXPECT_NE(output.find("Exiting..."), std::string::npos);
}

/**
 * @brief Tests complete navigation within the Expense Logging menu.
 */
TEST_F(CarMaintenanceTest, ExpenseLoggingMenuNavigationTest) {
    simulateUserInput("1\n3\n\n4\n0\n0\n"); // Login, Access Expense Logging, Log Expense, Back to Main Menu
    std::string output = captureOutput(main_menu);

    EXPECT_NE(output.find("Main Menu"), std::string::npos);
    EXPECT_NE(output.find("Expense Logging"), std::string::npos);
    EXPECT_NE(output.find("Log Expense"), std::string::npos);
    EXPECT_NE(output.find("View Expenses"), std::string::npos);
    EXPECT_NE(output.find("Generate Expense Report"), std::string::npos);
    EXPECT_NE(output.find("Exiting..."), std::string::npos);
}

/**
 * @brief Tests complete navigation within the Fuel Efficiency Reports menu.
 */
TEST_F(CarMaintenanceTest, FuelEfficiencyReportsMenuNavigationTest) {
    simulateUserInput("1\n3\n\n5\n0\n0\n"); // Login, Access Fuel Efficiency Reports, Add Fuel Efficiency Record, Back to Main Menu
    std::string output = captureOutput(main_menu);

    EXPECT_NE(output.find("Main Menu"), std::string::npos);
    EXPECT_NE(output.find("Fuel Efficiency Reports"), std::string::npos);
    EXPECT_NE(output.find("Add Fuel Efficiency Record"), std::string::npos);
    EXPECT_NE(output.find("Generate Fuel Efficiency Report"), std::string::npos);
    EXPECT_NE(output.find("Exiting..."), std::string::npos);
}

/**
 * @brief Tests complete navigation within the Diagnostic Tools menu.
 */
TEST_F(CarMaintenanceTest, DiagnosticToolsMenuNavigationTest) {
    simulateUserInput("1\n3\n\n6\n0\n0\n"); // Login, Access Diagnostic Tools, Add Component for the Car, Back to Main Menu
    std::string output = captureOutput(main_menu);

    EXPECT_NE(output.find("Main Menu"), std::string::npos);
    EXPECT_NE(output.find("Diagnostic Tools Menu"), std::string::npos);
    EXPECT_NE(output.find("Add Component for the Car"), std::string::npos);
    EXPECT_NE(output.find("Scan Performance of the Car"), std::string::npos);
    EXPECT_NE(output.find("Show Errors of the Car"), std::string::npos);
    EXPECT_NE(output.find("Clear the Log"), std::string::npos);
    EXPECT_NE(output.find("Exiting..."), std::string::npos);
}

/**
 * @brief Tests navigation to the Component Status menu and its options.
 */
TEST_F(CarMaintenanceTest, ComponentStatusMenuNavigationTest) {
    std::this_thread::sleep_for(std::chrono::seconds(5));

    simulateUserInput("1\n3\n7\n0\n0\n");
    std::string output = captureOutput(main_menu);

    EXPECT_NE(output.find("Main Menu"), std::string::npos);
    EXPECT_NE(output.find("Component Status"), std::string::npos);
    EXPECT_NE(output.find("Add Component"), std::string::npos);
    EXPECT_NE(output.find("Delete Component"), std::string::npos);
    EXPECT_NE(output.find("Update Component"), std::string::npos);
    EXPECT_NE(output.find("View Component"), std::string::npos);
    EXPECT_NE(output.find("Exiting..."), std::string::npos);
}

/**
 * @brief Tests adding a diagnostic entry within the Diagnostic Tools menu.
 */
TEST_F(CarMaintenanceTest, AddDiagnostic) {
    std::this_thread::sleep_for(std::chrono::seconds(5));

    simulateUserInput("1\n3\n\n6\n1\n1\nengine\n90\nen\nn\n\n0\n");
    std::string output = captureOutput(main_menu);

    std::vector<std::string> expected_outputs = { "Main Menu" };

    for (const auto& text : expected_outputs) {
        size_t pos = output.find(text);

        if (pos == std::string::npos) {
            std::cerr << "Missing text: " << text << std::endl;
            std::cerr << "Expected: " << text << std::endl;
            std::cerr << "Current Output: \n" << output << std::endl;
        }

        EXPECT_NE(pos, std::string::npos) << "Expected text not found: " << text
            << "\nExpected: " << text
            << "\nCurrent Output: " << output;
    }
}

/**
 * @brief Tests updating a diagnostic entry within the Diagnostic Tools menu.
 */
TEST_F(CarMaintenanceTest, UpdateDiagnostic) {
    std::this_thread::sleep_for(std::chrono::seconds(5));

    simulateUserInput("1\n3\n\n6\n1\n1\nengine\n90\nen\nn\n\n6\n2\nen\n\n0\n");
    std::string output = captureOutput(main_menu);

    std::vector<std::string> expected_outputs = { "Main Menu" };

    for (const auto& text : expected_outputs) {
        size_t pos = output.find(text);

        if (pos == std::string::npos) {
            std::cerr << "Missing text: " << text << std::endl;
            std::cerr << "Expected: " << text << std::endl;
            std::cerr << "Current Output: \n" << output << std::endl;
        }

        EXPECT_NE(pos, std::string::npos) << "Expected text not found: " << text
            << "\nExpected: " << text
            << "\nCurrent Output: " << output;
    }
}

/**
 * @brief Tests viewing diagnostic entries within the Diagnostic Tools menu.
 */
TEST_F(CarMaintenanceTest, ShowDiagnostic) {
    std::this_thread::sleep_for(std::chrono::seconds(5));

    simulateUserInput("1\n3\n\n6\n3\n\n0\n");
    std::string output = captureOutput(main_menu);

    std::vector<std::string> expected_outputs = { "Main Menu" };

    for (const auto& text : expected_outputs) {
        size_t pos = output.find(text);

        if (pos == std::string::npos) {
            std::cerr << "Missing text: " << text << std::endl;
            std::cerr << "Expected: " << text << std::endl;
            std::cerr << "Current Output: \n" << output << std::endl;
        }

        EXPECT_NE(pos, std::string::npos) << "Expected text not found: " << text
            << "\nExpected: " << text
            << "\nCurrent Output: " << output;
    }
}

/**
 * @brief Tests clearing diagnostic entries within the Diagnostic Tools menu.
 */
TEST_F(CarMaintenanceTest, ClearDiagnostic) {
    std::this_thread::sleep_for(std::chrono::seconds(5));

    simulateUserInput("1\n3\n\n6\n4\n\n0\n");
    std::string output = captureOutput(main_menu);

    std::vector<std::string> expected_outputs = { "Main Menu" };

    for (const auto& text : expected_outputs) {
        size_t pos = output.find(text);

        if (pos == std::string::npos) {
            std::cerr << "Missing text: " << text << std::endl;
            std::cerr << "Expected: " << text << std::endl;
            std::cerr << "Current Output: \n" << output << std::endl;
        }

        EXPECT_NE(pos, std::string::npos) << "Expected text not found: " << text
            << "\nExpected: " << text
            << "\nCurrent Output: " << output;
    }
}




/**
 * @brief Main function to run all tests.
 */
int main(int argc, char **argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}

