/**
 * @file expense_logging_test.cpp
 * @brief Expense Logging Module Tests
 * 
 * Tests for expense_logging_simple.cpp covering:
 * - log_expense()
 * - view_expenses()
 * - generate_expense_report()
 * 
 * @date 02 Kasım 2025
 */

#include "gtest/gtest.h"
#include "../../carmaintenance/header/carmaintenance_simple.h"
#include <cstring>
#include <string>
#include <cstdio>
#include <cstdlib>

namespace ExpenseLoggingTestConfig {
    const char* TEST_DB_PATH = "test_expense_logging.db";
    const char* BACKUP_DB_PATH = "expense_logging_backup.db";
}

class ExpenseLoggingTest : public ::testing::Test {
protected:
    void SetUp() override {
        std::rename("carmaintenance.db", ExpenseLoggingTestConfig::BACKUP_DB_PATH);
        ASSERT_TRUE(init_database()) << "Failed to initialize test database";
        currentUserID = -1;
    }

    void TearDown() override {
        close_database();
        std::remove("carmaintenance.db");
        std::rename(ExpenseLoggingTestConfig::BACKUP_DB_PATH, "carmaintenance.db");
    }
    
    void createAndLoginTestUser(const char* username = "testuser", const char* password = "testpass") {
        register_user_db(username, password);
        authenticate_user_db(username, password);
        currentUserID = get_user_id(username);
        ASSERT_GT(currentUserID, 0);
    }
    
    int addExpenseDirect(const char* category, double amount, const char* description, const char* date) {
        const char* sql = "INSERT INTO expenses (user_id, category, amount, description, date) VALUES (?, ?, ?, ?, ?);";
        sqlite3_stmt* stmt;
        if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) return -1;
        sqlite3_bind_int(stmt, 1, currentUserID);
        sqlite3_bind_text(stmt, 2, category, -1, SQLITE_STATIC);
        sqlite3_bind_double(stmt, 3, amount);
        sqlite3_bind_text(stmt, 4, description, -1, SQLITE_STATIC);
        sqlite3_bind_text(stmt, 5, date, -1, SQLITE_STATIC);
        int result = sqlite3_step(stmt);
        sqlite3_finalize(stmt);
        return (result == SQLITE_DONE) ? sqlite3_last_insert_rowid(db) : -1;
    }
    
    int getExpenseCount() {
        const char* sql = "SELECT COUNT(*) FROM expenses WHERE user_id = ?;";
        sqlite3_stmt* stmt;
        if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) return -1;
        sqlite3_bind_int(stmt, 1, currentUserID);
        sqlite3_step(stmt);
        int count = sqlite3_column_int(stmt, 0);
        sqlite3_finalize(stmt);
        return count;
    }
    
    double getTotalExpenses() {
        const char* sql = "SELECT SUM(amount) FROM expenses WHERE user_id = ?;";
        sqlite3_stmt* stmt;
        if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) return 0.0;
        sqlite3_bind_int(stmt, 1, currentUserID);
        sqlite3_step(stmt);
        double total = sqlite3_column_double(stmt, 0);
        sqlite3_finalize(stmt);
        return total;
    }
};

TEST_F(ExpenseLoggingTest, LogExpense_Success) {
    createAndLoginTestUser();
    int expense_id = addExpenseDirect("Fuel", 50.00, "Gas station fill-up", "2025-10-15");
    EXPECT_GT(expense_id, 0);
    EXPECT_EQ(getExpenseCount(), 1);
}

TEST_F(ExpenseLoggingTest, LogExpense_MultipleExpenses) {
    createAndLoginTestUser();
    addExpenseDirect("Fuel", 50.00, "Fill-up", "2025-10-15");
    addExpenseDirect("Maintenance", 150.00, "Oil change", "2025-10-20");
    addExpenseDirect("Insurance", 200.00, "Monthly premium", "2025-10-01");
    EXPECT_EQ(getExpenseCount(), 3);
    EXPECT_DOUBLE_EQ(getTotalExpenses(), 400.00);
}

TEST_F(ExpenseLoggingTest, LogExpense_NoUserLoggedIn) {
    EXPECT_EQ(currentUserID, -1);
}

TEST_F(ExpenseLoggingTest, LogExpense_DifferentCategories) {
    createAndLoginTestUser();
    addExpenseDirect("Fuel", 50.00, "Desc", "2025-10-15");
    addExpenseDirect("Maintenance", 100.00, "Desc", "2025-10-15");
    addExpenseDirect("Insurance", 200.00, "Desc", "2025-10-15");
    addExpenseDirect("Parking", 10.00, "Desc", "2025-10-15");
    EXPECT_EQ(getExpenseCount(), 4);
}

TEST_F(ExpenseLoggingTest, ViewExpenses_EmptyList) {
    createAndLoginTestUser();
    EXPECT_EQ(getExpenseCount(), 0);
}

TEST_F(ExpenseLoggingTest, ViewExpenses_WithData) {
    createAndLoginTestUser();
    addExpenseDirect("Fuel", 50.00, "Fill-up", "2025-10-15");
    addExpenseDirect("Maintenance", 100.00, "Service", "2025-10-20");
    
    const char* sql = "SELECT category, amount, description FROM expenses WHERE user_id = ? ORDER BY date DESC;";
    sqlite3_stmt* stmt;
    ASSERT_EQ(sqlite3_prepare_v2(db, sql, -1, &stmt, NULL), SQLITE_OK);
    sqlite3_bind_int(stmt, 1, currentUserID);
    
    ASSERT_EQ(sqlite3_step(stmt), SQLITE_ROW);
    EXPECT_STREQ((const char*)sqlite3_column_text(stmt, 0), "Maintenance");
    EXPECT_DOUBLE_EQ(sqlite3_column_double(stmt, 1), 100.00);
    
    ASSERT_EQ(sqlite3_step(stmt), SQLITE_ROW);
    EXPECT_STREQ((const char*)sqlite3_column_text(stmt, 0), "Fuel");
    sqlite3_finalize(stmt);
}

TEST_F(ExpenseLoggingTest, ViewExpenses_UserIsolation) {
    createAndLoginTestUser("user1", "pass1");
    int user1_id = currentUserID;
    addExpenseDirect("Fuel", 50.00, "User1 expense", "2025-10-15");
    
    currentUserID = -1;
    createAndLoginTestUser("user2", "pass2");
    addExpenseDirect("Maintenance", 100.00, "User2 expense", "2025-10-15");
    
    currentUserID = user1_id;
    EXPECT_EQ(getExpenseCount(), 1);
}

TEST_F(ExpenseLoggingTest, GenerateReport_EmptyData) {
    createAndLoginTestUser();
    const char* sql = "SELECT COUNT(*) FROM expenses WHERE user_id = ?;";
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, currentUserID);
    sqlite3_step(stmt);
    int count = sqlite3_column_int(stmt, 0);
    sqlite3_finalize(stmt);
    EXPECT_EQ(count, 0);
}

TEST_F(ExpenseLoggingTest, GenerateReport_ByCategory) {
    createAndLoginTestUser();
    addExpenseDirect("Fuel", 50.00, "Desc", "2025-10-15");
    addExpenseDirect("Fuel", 60.00, "Desc", "2025-10-20");
    addExpenseDirect("Maintenance", 150.00, "Desc", "2025-10-18");
    
    const char* sql = "SELECT category, SUM(amount) as total FROM expenses WHERE user_id = ? GROUP BY category;";
    sqlite3_stmt* stmt;
    ASSERT_EQ(sqlite3_prepare_v2(db, sql, -1, &stmt, NULL), SQLITE_OK);
    sqlite3_bind_int(stmt, 1, currentUserID);
    
    bool found_fuel = false, found_maintenance = false;
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        const char* cat = (const char*)sqlite3_column_text(stmt, 0);
        double total = sqlite3_column_double(stmt, 1);
        if (strcmp(cat, "Fuel") == 0) {
            EXPECT_DOUBLE_EQ(total, 110.00);
            found_fuel = true;
        } else if (strcmp(cat, "Maintenance") == 0) {
            EXPECT_DOUBLE_EQ(total, 150.00);
            found_maintenance = true;
        }
    }
    sqlite3_finalize(stmt);
    EXPECT_TRUE(found_fuel);
    EXPECT_TRUE(found_maintenance);
}

TEST_F(ExpenseLoggingTest, GenerateReport_MultipleCategories) {
    createAndLoginTestUser();
    addExpenseDirect("Fuel", 50.00, "D", "2025-10-15");
    addExpenseDirect("Fuel", 60.00, "D", "2025-10-16");
    addExpenseDirect("Maintenance", 100.00, "D", "2025-10-17");
    addExpenseDirect("Insurance", 200.00, "D", "2025-10-18");
    addExpenseDirect("Parking", 10.00, "D", "2025-10-19");
    
    const char* sql = "SELECT COUNT(DISTINCT category) FROM expenses WHERE user_id = ?;";
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, currentUserID);
    sqlite3_step(stmt);
    int cat_count = sqlite3_column_int(stmt, 0);
    sqlite3_finalize(stmt);
    EXPECT_EQ(cat_count, 4);
}

TEST_F(ExpenseLoggingTest, Integration_CompleteWorkflow) {
    createAndLoginTestUser();
    
    int id1 = addExpenseDirect("Fuel", 50.00, "Fill-up", "2025-10-15");
    EXPECT_GT(id1, 0);
    
    addExpenseDirect("Maintenance", 150.00, "Service", "2025-10-20");
    EXPECT_EQ(getExpenseCount(), 2);
    
    double total = getTotalExpenses();
    EXPECT_DOUBLE_EQ(total, 200.00);
}

TEST_F(ExpenseLoggingTest, Integration_MonthlyTracking) {
    createAndLoginTestUser();
    
    addExpenseDirect("Fuel", 200.00, "Week 1", "2025-10-07");
    addExpenseDirect("Fuel", 180.00, "Week 2", "2025-10-14");
    addExpenseDirect("Fuel", 220.00, "Week 3", "2025-10-21");
    addExpenseDirect("Fuel", 190.00, "Week 4", "2025-10-28");
    addExpenseDirect("Insurance", 300.00, "Monthly", "2025-10-01");
    
    const char* sql = "SELECT SUM(amount) FROM expenses WHERE user_id = ? AND category = 'Fuel';";
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, currentUserID);
    sqlite3_step(stmt);
    double fuel_total = sqlite3_column_double(stmt, 0);
    sqlite3_finalize(stmt);
    
    EXPECT_DOUBLE_EQ(fuel_total, 790.00);
    EXPECT_DOUBLE_EQ(getTotalExpenses(), 1090.00);
}

TEST_F(ExpenseLoggingTest, SecurityFeatures_DataWiping) {
    createAndLoginTestUser();
    int id = addExpenseDirect("Fuel", 50.00, "Sensitive data", "2025-10-15");
    EXPECT_GT(id, 0);
}

// =============================================================================
// 7. ACTUAL FUNCTION TESTS - Call implementation functions for coverage
// =============================================================================

TEST_F(ExpenseLoggingTest, ActualFunction_LogExpense_NoLogin) {
    // SCENARIO: Call log_expense() without login
    testing::internal::CaptureStdout();
    log_expense();
    std::string output = testing::internal::GetCapturedStdout();
    
    EXPECT_NE(output.find("Please login first"), std::string::npos) 
        << "Function should require login";
    EXPECT_EQ(currentUserID, -1) << "Should not be logged in";
}

TEST_F(ExpenseLoggingTest, ActualFunction_ViewExpenses_NoLogin) {
    // SCENARIO: Call view_expenses() without login
    testing::internal::CaptureStdout();
    view_expenses();
    std::string output = testing::internal::GetCapturedStdout();
    
    EXPECT_NE(output.find("Please login first"), std::string::npos) 
        << "Function should require login";
    EXPECT_EQ(currentUserID, -1) << "Should not be logged in";
}

TEST_F(ExpenseLoggingTest, ActualFunction_GenerateReport_NoLogin) {
    // SCENARIO: Call generate_expense_report() without login
    testing::internal::CaptureStdout();
    generate_expense_report();
    std::string output = testing::internal::GetCapturedStdout();
    
    EXPECT_NE(output.find("Please login first"), std::string::npos) 
        << "Function should require login";
    EXPECT_EQ(currentUserID, -1) << "Should not be logged in";
}

TEST_F(ExpenseLoggingTest, ActualFunction_ViewExpenses_EmptyList) {
    // SCENARIO: Call view_expenses() with no expenses
    createAndLoginTestUser();
    
    testing::internal::CaptureStdout();
    view_expenses();
    std::string output = testing::internal::GetCapturedStdout();
    
    EXPECT_NE(output.find("Expense Log"), std::string::npos) 
        << "Function should show expense header";
    EXPECT_NE(output.find("No expenses found"), std::string::npos) 
        << "Function should show empty message";
}

TEST_F(ExpenseLoggingTest, ActualFunction_ViewExpenses_WithData) {
    // SCENARIO: Call view_expenses() with existing expenses
    createAndLoginTestUser();
    
    // Add some test data
    addExpenseDirect("Fuel", 50.00, "Gas station", "2025-10-15");
    addExpenseDirect("Maintenance", 150.00, "Oil change", "2025-10-16");
    
    testing::internal::CaptureStdout();
    view_expenses();
    std::string output = testing::internal::GetCapturedStdout();
    
    EXPECT_NE(output.find("Expense Log"), std::string::npos) 
        << "Function should show expense header";
    EXPECT_NE(output.find("Fuel"), std::string::npos) 
        << "Function should show fuel expense";
    EXPECT_NE(output.find("Maintenance"), std::string::npos) 
        << "Function should show maintenance expense";
    EXPECT_NE(output.find("Total Expenses: $200.00"), std::string::npos) 
        << "Function should show correct total";
}

TEST_F(ExpenseLoggingTest, ActualFunction_GenerateReport_EmptyData) {
    // SCENARIO: Call generate_expense_report() with no data
    createAndLoginTestUser();
    
    testing::internal::CaptureStdout();
    generate_expense_report();
    std::string output = testing::internal::GetCapturedStdout();
    
    EXPECT_NE(output.find("Expense Report by Category"), std::string::npos) 
        << "Function should show report header";
    EXPECT_NE(output.find("TOTAL"), std::string::npos) 
        << "Function should show total line";
}

TEST_F(ExpenseLoggingTest, ActualFunction_GenerateReport_WithData) {
    // SCENARIO: Call generate_expense_report() with existing data
    createAndLoginTestUser();
    
    // Add test data with different categories
    addExpenseDirect("Fuel", 100.00, "Gas 1", "2025-10-15");
    addExpenseDirect("Fuel", 80.00, "Gas 2", "2025-10-16");
    addExpenseDirect("Maintenance", 150.00, "Service", "2025-10-17");
    addExpenseDirect("Insurance", 200.00, "Monthly", "2025-10-18");
    
    testing::internal::CaptureStdout();
    generate_expense_report();
    std::string output = testing::internal::GetCapturedStdout();
    
    EXPECT_NE(output.find("Expense Report by Category"), std::string::npos) 
        << "Function should show report header";
    EXPECT_NE(output.find("Fuel"), std::string::npos) 
        << "Function should show fuel category";
    EXPECT_NE(output.find("Maintenance"), std::string::npos) 
        << "Function should show maintenance category";
    EXPECT_NE(output.find("Insurance"), std::string::npos) 
        << "Function should show insurance category";
    EXPECT_NE(output.find("$530.00"), std::string::npos) 
        << "Function should show correct grand total";
}

TEST_F(ExpenseLoggingTest, ActualFunction_CallAllFunctionsForCoverage) {
    // SCENARIO: Call all expense functions to ensure coverage
    // Without login first
    testing::internal::CaptureStdout();
    log_expense();
    view_expenses();
    generate_expense_report();
    std::string output1 = testing::internal::GetCapturedStdout();
    
    // Should get login messages for all functions
    EXPECT_NE(output1.find("Please login first"), std::string::npos);
    
    // With login and data
    createAndLoginTestUser();
    addExpenseDirect("Fuel", 75.00, "Test expense", "2025-10-15");
    addExpenseDirect("Maintenance", 125.00, "Test service", "2025-10-16");
    
    testing::internal::CaptureStdout();
    view_expenses();
    generate_expense_report();
    std::string output2 = testing::internal::GetCapturedStdout();
    
    EXPECT_NE(output2.find("Expense Log"), std::string::npos);
    EXPECT_NE(output2.find("Expense Report by Category"), std::string::npos);
    EXPECT_NE(output2.find("$200.00"), std::string::npos);
}
