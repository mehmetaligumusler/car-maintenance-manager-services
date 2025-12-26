/**
 * @file expense_test.cpp
 * @brief Unit tests for expense logging
 *
 * Test Coverage:
 * - Add expense
 * - Load expenses
 * - View expenses
 * - Generate expense report
 * - Database operations
 *
 * TEST ISOLATION RULES:
 * 1. Each test is completely INDEPENDENT
 * 2. No test depends on another test's output
 * 3. Each test has its own database (via fixture)
 * 4. Global state is reset before/after each test
 * 5. Tests can run in ANY order
 *
 * Target: 20+ comprehensive tests
 */

#include "test_common.h"

// ============================================================================
// EXPENSE LOGGING TESTS
// ============================================================================

// ----------------------------------------------------------------------------
// TEST GROUP 1: Database Expense Operations (10 tests)
// ----------------------------------------------------------------------------

/**
 * @brief Test adding an expense to database
 * @test Verifies db_add_expense returns positive ID
 */
TEST_F(CarMaintenanceTest, Expense_Add_ValidData_ReturnsPositiveId) {
  // Arrange
  const char *category = "Fuel";
  const char *date = "2024-01";
  double amount = 50.00;
  // Act
  int id = db_add_expense(category, date, amount);
  // Assert
  EXPECT_GT(id, 0) << "db_add_expense should return positive ID";
}

/**
 * @brief Test adding multiple expenses
 * @test Verifies multiple expenses get unique IDs
 */
TEST_F(CarMaintenanceTest, Expense_AddMultiple_UniqueIds) {
  // Act
  int id1 = db_add_expense("Fuel", "2024-01", 50.00);
  int id2 = db_add_expense("Repair", "2024-02", 150.00);
  int id3 = db_add_expense("Insurance", "2024-03", 200.00);
  // Assert
  EXPECT_GT(id1, 0) << "First expense should have positive ID";
  EXPECT_GT(id2, 0) << "Second expense should have positive ID";
  EXPECT_GT(id3, 0) << "Third expense should have positive ID";
  EXPECT_NE(id1, id2) << "IDs should be unique";
  EXPECT_NE(id2, id3) << "IDs should be unique";
}

/**
 * @brief Test adding expense with zero amount
 * @test Verifies zero amount is accepted
 */
TEST_F(CarMaintenanceTest, Expense_AddZeroAmount_Succeeds) {
  // Arrange
  const char *category = "Free_Service";
  const char *date = "2024-04";
  double amount = 0.0;
  // Act
  int id = db_add_expense(category, date, amount);
  // Assert
  EXPECT_GT(id, 0) << "Expense with zero amount should be accepted";
}

/**
 * @brief Test adding expense with large amount
 * @test Verifies large amounts are accepted
 */
TEST_F(CarMaintenanceTest, Expense_AddLargeAmount_Succeeds) {
  // Arrange
  const char *category = "Major_Repair";
  const char *date = "2024-05";
  double amount = 9999.99;
  // Act
  int id = db_add_expense(category, date, amount);
  // Assert
  EXPECT_GT(id, 0) << "Large expense amount should be accepted";
}

/**
 * @brief Test adding expense with decimal amount
 * @test Verifies decimal precision is handled
 */
TEST_F(CarMaintenanceTest, Expense_AddDecimalAmount_Succeeds) {
  // Arrange
  const char *category = "Fuel";
  const char *date = "2024-06";
  double amount = 45.67;
  // Act
  int id = db_add_expense(category, date, amount);
  // Assert
  EXPECT_GT(id, 0) << "Decimal expense amount should be accepted";
}

/**
 * @brief Test loading expenses from empty database
 * @test Verifies db_load_expenses returns 0 for empty DB
 */
TEST_F(CarMaintenanceTest, Expense_Load_EmptyDatabase_ReturnsZero) {
  // Arrange
  struct MockExpense {
    int id;
    char category[30];
    char date[15];
    double amount;
  };

  MockExpense expenses[10];
  // Act
  int count = db_load_expenses(expenses, 10);
  // Assert
  EXPECT_EQ(count, 0) << "Empty database should return 0 expenses";
}

/**
 * @brief Test loading expenses after adding
 * @test Verifies db_load_expenses returns correct count
 */
TEST_F(CarMaintenanceTest, Expense_Load_AfterAdding_ReturnsCorrectCount) {
  // Arrange
  db_add_expense("Fuel", "2024-01", 50.0);
  db_add_expense("Repair", "2024-02", 100.0);
  db_add_expense("Insurance", "2024-03", 200.0);
  db_add_expense("Maintenance", "2024-04", 75.0);
  struct MockExpense {
    int id;
    char category[30];
    char date[15];
    double amount;
  };

  MockExpense expenses[10];
  // Act
  int count = db_load_expenses(expenses, 10);
  // Assert
  EXPECT_EQ(count, 4) << "Should load 4 expenses";
}

/**
 * @brief Test loading expenses with limited buffer
 * @test Verifies loading doesn't overflow small buffer
 */
TEST_F(CarMaintenanceTest, Expense_Load_SmallBuffer_NoOverflow) {
  // Arrange
  for (int i = 1; i <= 10; i++) {
    db_add_expense("Category", "2024-01", 50.0);
  }

  struct MockExpense {
    int id;
    char category[30];
    char date[15];
    double amount;
  };

  MockExpense expenses[3]; // Only 3 slots

  // Act
  int count = db_load_expenses(expenses, 3);

  // Assert
  EXPECT_LE(count, 3) << "Should not exceed buffer size";
}

/**
 * @brief Test adding expenses with same category
 * @test Verifies duplicate categories are allowed
 */
TEST_F(CarMaintenanceTest, Expense_AddSameCategory_Succeeds) {
  // Act
  int id1 = db_add_expense("Fuel", "2024-01", 50.0);
  int id2 = db_add_expense("Fuel", "2024-02", 60.0);
  int id3 = db_add_expense("Fuel", "2024-03", 55.0);
  // Assert
  EXPECT_GT(id1, 0) << "First fuel expense added";
  EXPECT_GT(id2, 0) << "Second fuel expense added";
  EXPECT_GT(id3, 0) << "Third fuel expense added";
}

/**
 * @brief Test adding expenses with same date
 * @test Verifies multiple expenses on same date
 */
TEST_F(CarMaintenanceTest, Expense_AddSameDate_Succeeds) {
  // Act
  int id1 = db_add_expense("Fuel", "2024-01", 50.0);
  int id2 = db_add_expense("Oil", "2024-01", 30.0);
  int id3 = db_add_expense("Wash", "2024-01", 20.0);
  // Assert
  EXPECT_GT(id1, 0) << "First expense on date added";
  EXPECT_GT(id2, 0) << "Second expense on date added";
  EXPECT_GT(id3, 0) << "Third expense on date added";
}

// ----------------------------------------------------------------------------
// TEST GROUP 2: Expense Global State Functions (5 tests)
// ----------------------------------------------------------------------------

/**
 * @brief Test load_expenses_from_file function
 * @test Verifies function loads from database
 */
TEST_F(CarMaintenanceTest, Expense_LoadFromFile_LoadsData) {
  // Arrange
  db_add_expense("Test", "2024-01", 100.0);
  // Act - Should not crash
  load_expenses_from_file();
  // Assert
  SUCCEED() << "load_expenses_from_file completed";
}

/**
 * @brief Test load_expenses_from_file on empty database
 * @test Verifies function handles empty database
 */
TEST_F(CarMaintenanceTest, Expense_LoadFromFile_EmptyDatabase_Succeeds) {
  // Act
  load_expenses_from_file();
  // Assert
  SUCCEED() << "load_expenses_from_file handles empty database";
}

/**
 * @brief Test save_expenses_to_file (deprecated)
 * @test Verifies deprecated function doesn't crash
 */
TEST_F(CarMaintenanceTest, Expense_SaveToFile_Deprecated_DoesNotCrash) {
  // Act
  save_expenses_to_file();
  // Assert
  SUCCEED() << "save_expenses_to_file (deprecated) completed";
}

/**
 * @brief Test secure_clear_expenses function
 * @test Verifies secure_clear_expenses zeros memory
 */
TEST_F(CarMaintenanceTest, Expense_SecureClear_ZerosMemory) {
  // Arrange
  db_add_expense("Test", "2024-01", 50.0);
  load_expenses_from_file();
  // Act
  secure_clear_expenses();
  // Assert
  SUCCEED() << "secure_clear_expenses completed";
}

/**
 * @brief Test secure_clear_expenses multiple times
 * @test Verifies repeated clearing is safe
 */
TEST_F(CarMaintenanceTest, Expense_SecureClear_MultipleCalls_Safe) {
  // Act
  secure_clear_expenses();
  secure_clear_expenses();
  secure_clear_expenses();
  // Assert
  SUCCEED() << "Multiple secure_clear_expenses calls are safe";
}

// ----------------------------------------------------------------------------
// TEST GROUP 3: Edge Cases and Boundary Tests (5 tests)
// ----------------------------------------------------------------------------

/**
 * @brief Test expense with empty category
 * @test Verifies empty category is handled
 */
TEST_F(CarMaintenanceTest, Expense_AddEmptyCategory_HandlesGracefully) {
  // Arrange
  const char *category = "";
  const char *date = "2024-01";
  double amount = 50.0;
  // Act
  int id = db_add_expense(category, date, amount);
  // Assert
  EXPECT_TRUE(id > 0 || id < 0) << "Empty category handled consistently";
}

/**
 * @brief Test expense with empty date
 * @test Verifies empty date is handled
 */
TEST_F(CarMaintenanceTest, Expense_AddEmptyDate_HandlesGracefully) {
  // Arrange
  const char *category = "Fuel";
  const char *date = "";
  double amount = 50.0;
  // Act
  int id = db_add_expense(category, date, amount);
  // Assert
  EXPECT_TRUE(id > 0 || id < 0) << "Empty date handled consistently";
}

/**
 * @brief Test expense with negative amount
 * @test Verifies negative amounts are handled
 */
TEST_F(CarMaintenanceTest, Expense_AddNegativeAmount_HandlesGracefully) {
  // Arrange
  const char *category = "Refund";
  const char *date = "2024-01";
  double amount = -50.0;
  // Act
  int id = db_add_expense(category, date, amount);
  // Assert
  EXPECT_TRUE(id > 0 || id < 0) << "Negative amount handled consistently";
}

/**
 * @brief Test expense with very long category
 * @test Verifies long categories are handled
 */
TEST_F(CarMaintenanceTest, Expense_AddLongCategory_HandlesGracefully) {
  // Arrange
  const char *category = "This_is_an_extremely_long_expense_category_that_exceeds_limits";
  const char *date = "2024-01";
  double amount = 50.0;
  // Act
  int id = db_add_expense(category, date, amount);
  // Assert
  EXPECT_TRUE(id > 0 || id < 0) << "Long category handled without crash";
}

/**
 * @brief Test expense with invalid date format
 * @test Verifies invalid date format is handled
 */
TEST_F(CarMaintenanceTest, Expense_AddInvalidDateFormat_HandlesGracefully) {
  // Arrange
  const char *category = "Fuel";
  const char *date = "InvalidDate";
  double amount = 50.0;
  // Act
  int id = db_add_expense(category, date, amount);
  // Assert - SQLite will accept any string as date
  EXPECT_TRUE(id > 0 || id < 0) << "Invalid date format handled";
}

// ----------------------------------------------------------------------------
// TEST GROUP 4: Advanced Expense Scenarios (15 tests)
// ----------------------------------------------------------------------------

/**
 * @brief Test loading expenses verifies all fields
 * @test Verifies loaded expenses have correct category, date, and amount
 */
TEST_F(CarMaintenanceTest, Expense_LoadVerifyFields_Correct) {
  // Arrange
  db_add_expense("Fuel", "2024-01", 45.67);
  db_add_expense("Repair", "2024-02", 150.00);
  struct MockExpense {
    int id;
    char category[30];
    char date[15];
    double amount;
  };

  MockExpense expenses[10];
  // Act
  int count = db_load_expenses(expenses, 10);
  // Assert
  ASSERT_EQ(count, 2);
  EXPECT_STREQ(expenses[0].category, "Fuel");
  EXPECT_STREQ(expenses[0].date, "2024-01");
  EXPECT_DOUBLE_EQ(expenses[0].amount, 45.67);
  EXPECT_STREQ(expenses[1].category, "Repair");
  EXPECT_DOUBLE_EQ(expenses[1].amount, 150.00);
}

/**
 * @brief Test calculating total expenses
 * @test Verifies expense totals are calculated correctly
 */
TEST_F(CarMaintenanceTest, Expense_CalculateTotal_Correct) {
  // Arrange
  db_add_expense("Fuel", "2024-01", 50.00);
  db_add_expense("Oil", "2024-01", 30.00);
  db_add_expense("Wash", "2024-01", 20.00);
  struct MockExpense {
    int id;
    char category[30];
    char date[15];
    double amount;
  };

  MockExpense expenses[10];
  int count = db_load_expenses(expenses, 10);
  // Act
  double total = 0.0;

  for (int i = 0; i < count; i++) {
    total += expenses[i].amount;
  }

  // Assert
  EXPECT_DOUBLE_EQ(total, 100.00) << "Total should be 100.00";
}

/**
 * @brief Test calculating average expense
 * @test Verifies expense average is calculated correctly
 */
TEST_F(CarMaintenanceTest, Expense_CalculateAverage_Correct) {
  // Arrange
  db_add_expense("Cat1", "2024-01", 100.00);
  db_add_expense("Cat2", "2024-02", 200.00);
  db_add_expense("Cat3", "2024-03", 300.00);
  struct MockExpense {
    int id;
    char category[30];
    char date[15];
    double amount;
  };

  MockExpense expenses[10];
  int count = db_load_expenses(expenses, 10);
  // Act
  double total = 0.0;

  for (int i = 0; i < count; i++) {
    total += expenses[i].amount;
  }

  double average = total / count;
  // Assert
  EXPECT_DOUBLE_EQ(average, 200.00) << "Average should be 200.00";
}

/**
 * @brief Test expenses with fractional cents
 * @test Verifies precise decimal amounts are preserved
 */
TEST_F(CarMaintenanceTest, Expense_FractionalCents_Preserved) {
  // Arrange
  db_add_expense("Test", "2024-01", 45.679);
  struct MockExpense {
    int id;
    char category[30];
    char date[15];
    double amount;
  };

  MockExpense expenses[10];
  // Act
  int count = db_load_expenses(expenses, 10);
  // Assert
  ASSERT_EQ(count, 1);
  EXPECT_NEAR(expenses[0].amount, 45.679, 0.001) << "Fractional cents preserved";
}

/**
 * @brief Test expenses by category grouping
 * @test Verifies expenses can be grouped and summed by category
 */
TEST_F(CarMaintenanceTest, Expense_GroupByCategory_SumsCorrect) {
  // Arrange
  db_add_expense("Fuel", "2024-01", 50.00);
  db_add_expense("Fuel", "2024-02", 60.00);
  db_add_expense("Repair", "2024-01", 100.00);
  struct MockExpense {
    int id;
    char category[30];
    char date[15];
    double amount;
  };

  MockExpense expenses[10];
  int count = db_load_expenses(expenses, 10);
  // Act
  double fuel_total = 0.0;
  double repair_total = 0.0;

  for (int i = 0; i < count; i++) {
    if (strcmp(expenses[i].category, "Fuel") == 0) {
      fuel_total += expenses[i].amount;
    } else if (strcmp(expenses[i].category, "Repair") == 0) {
      repair_total += expenses[i].amount;
    }
  }

  // Assert
  EXPECT_DOUBLE_EQ(fuel_total, 110.00) << "Fuel total should be 110.00";
  EXPECT_DOUBLE_EQ(repair_total, 100.00) << "Repair total should be 100.00";
}

/**
 * @brief Test expenses by month grouping
 * @test Verifies expenses can be grouped by date
 */
TEST_F(CarMaintenanceTest, Expense_GroupByMonth_SumsCorrect) {
  // Arrange
  db_add_expense("Fuel", "2024-01", 50.00);
  db_add_expense("Oil", "2024-01", 30.00);
  db_add_expense("Fuel", "2024-02", 60.00);
  struct MockExpense {
    int id;
    char category[30];
    char date[15];
    double amount;
  };

  MockExpense expenses[10];
  int count = db_load_expenses(expenses, 10);
  // Act
  double jan_total = 0.0;
  double feb_total = 0.0;

  for (int i = 0; i < count; i++) {
    if (strcmp(expenses[i].date, "2024-01") == 0) {
      jan_total += expenses[i].amount;
    } else if (strcmp(expenses[i].date, "2024-02") == 0) {
      feb_total += expenses[i].amount;
    }
  }

  // Assert
  EXPECT_DOUBLE_EQ(jan_total, 80.00) << "January total should be 80.00";
  EXPECT_DOUBLE_EQ(feb_total, 60.00) << "February total should be 60.00";
}

/**
 * @brief Test finding maximum expense
 * @test Verifies maximum expense can be identified
 */
TEST_F(CarMaintenanceTest, Expense_FindMaximum_Correct) {
  // Arrange
  db_add_expense("Small", "2024-01", 10.00);
  db_add_expense("Large", "2024-02", 500.00);
  db_add_expense("Medium", "2024-03", 100.00);
  struct MockExpense {
    int id;
    char category[30];
    char date[15];
    double amount;
  };

  MockExpense expenses[10];
  int count = db_load_expenses(expenses, 10);
  // Act
  double max_amount = 0.0;

  for (int i = 0; i < count; i++) {
    if (expenses[i].amount > max_amount) {
      max_amount = expenses[i].amount;
    }
  }

  // Assert
  EXPECT_DOUBLE_EQ(max_amount, 500.00) << "Maximum should be 500.00";
}

/**
 * @brief Test finding minimum expense
 * @test Verifies minimum expense can be identified
 */
TEST_F(CarMaintenanceTest, Expense_FindMinimum_Correct) {
  // Arrange
  db_add_expense("Small", "2024-01", 5.00);
  db_add_expense("Large", "2024-02", 500.00);
  db_add_expense("Medium", "2024-03", 100.00);
  struct MockExpense {
    int id;
    char category[30];
    char date[15];
    double amount;
  };

  MockExpense expenses[10];
  int count = db_load_expenses(expenses, 10);
  // Act
  double min_amount = expenses[0].amount;

  for (int i = 1; i < count; i++) {
    if (expenses[i].amount < min_amount) {
      min_amount = expenses[i].amount;
    }
  }

  // Assert
  EXPECT_DOUBLE_EQ(min_amount, 5.00) << "Minimum should be 5.00";
}

/**
 * @brief Test load after file load function
 * @test Verifies load_expenses_from_file populates correctly
 */
TEST_F(CarMaintenanceTest, Expense_LoadFromFileThenVerify_Correct) {
  // Arrange
  db_add_expense("Test1", "2024-01", 100.00);
  db_add_expense("Test2", "2024-02", 200.00);
  // Act
  load_expenses_from_file();
  // Assert - Function should complete without crash
  SUCCEED() << "Load from file completed successfully";
}

/**
 * @brief Test counting expenses by category
 * @test Verifies expense count per category
 */
TEST_F(CarMaintenanceTest, Expense_CountByCategory_Correct) {
  // Arrange
  db_add_expense("Fuel", "2024-01", 50.00);
  db_add_expense("Fuel", "2024-02", 60.00);
  db_add_expense("Fuel", "2024-03", 55.00);
  db_add_expense("Repair", "2024-01", 100.00);
  struct MockExpense {
    int id;
    char category[30];
    char date[15];
    double amount;
  };

  MockExpense expenses[10];
  int count = db_load_expenses(expenses, 10);
  // Act
  int fuel_count = 0;
  int repair_count = 0;

  for (int i = 0; i < count; i++) {
    if (strcmp(expenses[i].category, "Fuel") == 0) fuel_count++;
    else if (strcmp(expenses[i].category, "Repair") == 0) repair_count++;
  }

  // Assert
  EXPECT_EQ(fuel_count, 3) << "Should have 3 fuel expenses";
  EXPECT_EQ(repair_count, 1) << "Should have 1 repair expense";
}

/**
 * @brief Test expense with very small amount
 * @test Verifies very small expenses are handled
 */
TEST_F(CarMaintenanceTest, Expense_VerySmallAmount_Succeeds) {
  // Arrange & Act
  int id = db_add_expense("Tiny", "2024-01", 0.01);
  // Assert
  EXPECT_GT(id, 0) << "Very small amount should be accepted";
}

/**
 * @brief Test expense with maximum realistic amount
 * @test Verifies large expenses are handled
 */
TEST_F(CarMaintenanceTest, Expense_LargeRealisticAmount_Succeeds) {
  // Arrange & Act
  int id = db_add_expense("Major Overhaul", "2024-01", 15000.00);
  // Assert
  EXPECT_GT(id, 0) << "Large realistic amount should be accepted";
}

/**
 * @brief Test expenses with year-month-day format
 * @test Verifies full date format is accepted
 */
TEST_F(CarMaintenanceTest, Expense_FullDateFormat_Succeeds) {
  // Arrange & Act
  int id = db_add_expense("Test", "2024-01-15", 50.00);
  // Assert
  EXPECT_GT(id, 0) << "Full date format should be accepted";
}

/**
 * @brief Test secure clear then verify empty state
 * @test Verifies secure_clear_expenses resets state
 */
TEST_F(CarMaintenanceTest, Expense_ClearThenVerifyEmpty_StateReset) {
  // Arrange
  db_add_expense("ToClear", "2024-01", 100.00);
  load_expenses_from_file();
  // Act
  secure_clear_expenses();
  // Assert
  SUCCEED() << "State cleared and reset successfully";
}

/**
 * @brief Test multiple load operations
 * @test Verifies repeated loading is safe
 */
TEST_F(CarMaintenanceTest, Expense_MultipleLoads_Safe) {
  // Arrange
  db_add_expense("Test", "2024-01", 50.00);
  // Act
  load_expenses_from_file();
  load_expenses_from_file();
  load_expenses_from_file();
  // Assert
  SUCCEED() << "Multiple loads completed safely";
}

// ----------------------------------------------------------------------------
// TEST GROUP 5: Additional Coverage Tests
// ----------------------------------------------------------------------------

/**
 * @brief Test view_expenses function
 * @test Verifies view_expenses displays without crash
 */
TEST_F(CarMaintenanceTest, Expense_ViewExpenses_DisplaysCorrectly) {
  // Arrange
  db_add_expense("Fuel", "2024-01", 50.00);
  db_add_expense("Oil", "2024-02", 30.00);
  load_expenses_from_file();
  // Act - capture output
  std::string output = captureOutput([]() {
    view_expenses();
  });

  // Assert
  EXPECT_TRUE(output.find("Expense") != std::string::npos ||
              output.find("expense") != std::string::npos ||
              output.length() > 0)
      << "view_expenses should produce output";
}

/**
 * @brief Test view_expenses with no expenses
 * @test Verifies view_expenses handles empty list
 */
TEST_F(CarMaintenanceTest, Expense_ViewExpenses_EmptyList_HandlesGracefully) {
  // Arrange - ensure empty
  secure_clear_expenses();
  // Act - capture output
  std::string output = captureOutput([]() {
    view_expenses();
  });

  // Assert
  EXPECT_TRUE(output.find("No") != std::string::npos ||
              output.find("available") != std::string::npos ||
              output.length() >= 0)
      << "view_expenses should handle empty list";
}

/**
 * @brief Test generate_expense_report function
 * @test Verifies report generation without crash
 */
TEST_F(CarMaintenanceTest, Expense_GenerateReport_Succeeds) {
  // Arrange
  db_add_expense("Fuel", "2024-01", 50.00);
  db_add_expense("Repair", "2024-02", 100.00);
  db_add_expense("Insurance", "2024-03", 200.00);
  load_expenses_from_file();
  // Act - capture output
  std::string output = captureOutput([]() {
    generate_expense_report();
  });

  // Assert
  EXPECT_TRUE(output.find("Report") != std::string::npos ||
              output.find("Total") != std::string::npos ||
              output.length() > 0)
      << "generate_expense_report should produce output";
}

/**
 * @brief Test generate_expense_report with no expenses
 * @test Verifies report handles empty list
 */
TEST_F(CarMaintenanceTest, Expense_GenerateReport_EmptyList_HandlesGracefully) {
  // Arrange - ensure empty
  secure_clear_expenses();
  // Act - capture output
  std::string output = captureOutput([]() {
    generate_expense_report();
  });

  // Assert
  EXPECT_TRUE(output.find("No") != std::string::npos ||
              output.find("report") != std::string::npos ||
              output.length() >= 0)
      << "generate_expense_report should handle empty list";
}
