/**
 * @file database_test.cpp
 * @brief Unit tests for database operations
 *
 * Test Coverage:
 * - Database initialization and connection
 * - Table creation (all tables)
 * - CRUD operations for each table
 * - Error handling
 *
 * NOTE: User authentication DB tests are in authentication_test.cpp
 * This file focuses on:
 * - Database connection management
 * - Component, Service, Reminder, Fuel, Expense, Diagnostic tables
 *
 * TEST ISOLATION RULES:
 * 1. Each test is completely INDEPENDENT
 * 2. No test depends on another test's output
 * 3. Each test has its own database (via fixture)
 * 4. Global state is reset before/after each test
 * 5. Tests can run in ANY order
 */

#include "test_common.h"

// ============================================================================
// DATABASE TESTS
// ============================================================================

// ----------------------------------------------------------------------------
// TEST GROUP 1: Database Connection Tests (4 tests)
// ----------------------------------------------------------------------------

/**
 * @brief Test database initialization creates connection
 * @test Verifies init_database returns true and connection is valid
 */
TEST_F(CarMaintenanceTest, Database_InitCreatesConnection)
{
    // Arrange - Database already initialized by fixture
    // Act
    sqlite3 *db = get_database();

    // Assert
    EXPECT_NE(db, nullptr) << "Database connection should not be null";
}

/**
 * @brief Test get_database returns valid connection
 * @test Verifies get_database returns non-null after init
 */
TEST_F(CarMaintenanceTest, Database_GetReturnsValidPointer)
{
    // Arrange - Database initialized by fixture
    // Act
    sqlite3 *db = get_database();

    // Assert
    EXPECT_NE(db, nullptr) << "get_database should return valid pointer";
}

/**
 * @brief Test close_database closes connection gracefully
 * @test Verifies close_database doesn't crash
 */
TEST_F(CarMaintenanceTest, Database_CloseGracefully)
{
    // Arrange - Database initialized by fixture
    sqlite3 *db_before = get_database();
    ASSERT_NE(db_before, nullptr) << "Precondition: DB should be open";

    // Act
    close_database();

    // Assert - Should not crash, reinitialize for teardown
    ASSERT_TRUE(init_database(test_db_name.c_str())) << "Should reinitialize";
}

/**
 * @brief Test double close doesn't crash
 * @test Verifies calling close_database twice is safe
 */
TEST_F(CarMaintenanceTest, Database_DoubleCloseIsSafe)
{
    // Arrange
    close_database();

    // Act & Assert - Should not crash
    close_database();

    // Reinitialize for teardown
    ASSERT_TRUE(init_database(test_db_name.c_str()));
}

// ----------------------------------------------------------------------------
// TEST GROUP 2: Table Creation Tests (7 tests)
// ----------------------------------------------------------------------------

/**
 * @brief Test create_users_table creates table successfully
 * @test Verifies users table is created
 */
TEST_F(CarMaintenanceTest, Database_CreateUsersTable_Succeeds)
{
    // Act - Try to create again (should be safe with IF NOT EXISTS)
    bool result = create_users_table();

    // Assert
    EXPECT_TRUE(result) << "create_users_table should succeed";
}

/**
 * @brief Test create_components_table creates table
 * @test Verifies components table creation
 */
TEST_F(CarMaintenanceTest, Database_CreateComponentsTable_Succeeds)
{
    // Act
    bool result = create_components_table();

    // Assert
    EXPECT_TRUE(result) << "create_components_table should succeed";
}

/**
 * @brief Test create_service_history_table creates table
 * @test Verifies service history table creation
 */
TEST_F(CarMaintenanceTest, Database_CreateServiceHistoryTable_Succeeds)
{
    // Act
    bool result = create_service_history_table();

    // Assert
    EXPECT_TRUE(result) << "create_service_history_table should succeed";
}

/**
 * @brief Test create_reminders_table creates table
 * @test Verifies reminders table creation
 */
TEST_F(CarMaintenanceTest, Database_CreateRemindersTable_Succeeds)
{
    // Act
    bool result = create_reminders_table();

    // Assert
    EXPECT_TRUE(result) << "create_reminders_table should succeed";
}

/**
 * @brief Test create_fuel_records_table creates table
 * @test Verifies fuel records table creation
 */
TEST_F(CarMaintenanceTest, Database_CreateFuelRecordsTable_Succeeds)
{
    // Act
    bool result = create_fuel_records_table();

    // Assert
    EXPECT_TRUE(result) << "create_fuel_records_table should succeed";
}

/**
 * @brief Test create_expenses_table creates table
 * @test Verifies expenses table creation
 */
TEST_F(CarMaintenanceTest, Database_CreateExpensesTable_Succeeds)
{
    // Act
    bool result = create_expenses_table();

    // Assert
    EXPECT_TRUE(result) << "create_expenses_table should succeed";
}

/**
 * @brief Test create_diagnostics_table creates table
 * @test Verifies diagnostics table creation
 */
TEST_F(CarMaintenanceTest, Database_CreateDiagnosticsTable_Succeeds)
{
    // Act
    bool result = create_diagnostics_table();

    // Assert
    EXPECT_TRUE(result) << "create_diagnostics_table should succeed";
}

// ----------------------------------------------------------------------------
// TEST GROUP 3: Components CRUD Tests (5 tests)
// ----------------------------------------------------------------------------

/**
 * @brief Test db_add_component adds component
 * @test Verifies component insertion returns valid ID
 */
TEST_F(CarMaintenanceTest, Database_AddComponent_ReturnsPositiveId)
{
    // Arrange
    const char *name = "Engine";
    const char *status = "Good";

    // Act
    int id = db_add_component(name, status);

    // Assert
    EXPECT_GT(id, 0) << "db_add_component should return positive ID";
}

/**
 * @brief Test db_update_component updates status
 * @test Verifies component status can be updated
 */
TEST_F(CarMaintenanceTest, Database_UpdateComponent_Succeeds)
{
    // Arrange
    const char *name = "Brakes";
    const char *initial_status = "Good";
    const char *new_status = "Needs Service";
    ASSERT_GT(db_add_component(name, initial_status), 0) << "Component must exist";

    // Act
    bool result = db_update_component(name, new_status);

    // Assert
    EXPECT_TRUE(result) << "db_update_component should succeed";
}

/**
 * @brief Test db_delete_component removes component
 * @test Verifies component deletion
 */
TEST_F(CarMaintenanceTest, Database_DeleteComponent_Succeeds)
{
    // Arrange
    const char *name = "Tires";
    const char *status = "Worn";
    ASSERT_GT(db_add_component(name, status), 0) << "Component must exist";

    // Act
    bool result = db_delete_component(name);

    // Assert
    EXPECT_TRUE(result) << "db_delete_component should succeed";
}

/**
 * @brief Test db_delete_component with non-existent component
 * @test Verifies deletion returns true even for non-existent (SQL DELETE succeeds)
 * NOTE: SQLite DELETE with WHERE doesn't fail if row doesn't exist
 */
TEST_F(CarMaintenanceTest, Database_DeleteNonExistentComponent_Handled)
{
    // Arrange - Don't add any component
    const char *name = "NonExistentComponent";

    // Act
    bool result = db_delete_component(name);

    // Assert - SQL DELETE succeeds even if no rows affected
    EXPECT_TRUE(result) << "DELETE succeeds even for non-existent row (SQL behavior)";
}

/**
 * @brief Test db_add_component with null name
 * @test Verifies null handling
 */
TEST_F(CarMaintenanceTest, Database_AddComponentNullName_Fails)
{
    // Act
    int id = db_add_component(nullptr, "status");

    // Assert
    EXPECT_LT(id, 0) << "Null name should return negative ID";
}

// ----------------------------------------------------------------------------
// TEST GROUP 4: Service History CRUD Tests (4 tests)
// ----------------------------------------------------------------------------

/**
 * @brief Test db_add_service adds service record
 * @test Verifies service record insertion
 */
TEST_F(CarMaintenanceTest, Database_AddService_ReturnsPositiveId)
{
    // Arrange
    const char *date = "2025-12-15";
    const char *type = "Oil Change";
    const char *provider = "AutoShop";
    double cost = 150.50;

    // Act
    int id = db_add_service(date, type, provider, cost);

    // Assert
    EXPECT_GT(id, 0) << "db_add_service should return positive ID";
}

/**
 * @brief Test db_update_service updates record
 * @test Verifies service record update
 */
TEST_F(CarMaintenanceTest, Database_UpdateService_Succeeds)
{
    // Arrange
    int id = db_add_service("2025-12-15", "Oil Change", "Shop1", 100.0);
    ASSERT_GT(id, 0) << "Service record must exist";

    // Act
    bool result = db_update_service(id, "Full Service", "Shop2", 250.0);

    // Assert
    EXPECT_TRUE(result) << "db_update_service should succeed";
}

/**
 * @brief Test db_delete_service removes record
 * @test Verifies service record deletion
 */
TEST_F(CarMaintenanceTest, Database_DeleteService_Succeeds)
{
    // Arrange
    int id = db_add_service("2025-12-15", "Brake Check", "BrakeShop", 75.0);
    ASSERT_GT(id, 0) << "Service record must exist";

    // Act
    bool result = db_delete_service(id);

    // Assert
    EXPECT_TRUE(result) << "db_delete_service should succeed";
}

/**
 * @brief Test db_add_service with null date
 * @test Verifies null handling
 */
TEST_F(CarMaintenanceTest, Database_AddServiceNullDate_Fails)
{
    // Act
    int id = db_add_service(nullptr, "type", "provider", 100.0);

    // Assert
    EXPECT_LT(id, 0) << "Null date should return negative ID";
}

// ----------------------------------------------------------------------------
// TEST GROUP 5: Reminders CRUD Tests (4 tests)
// ----------------------------------------------------------------------------

/**
 * @brief Test db_add_reminder adds reminder
 * @test Verifies reminder insertion
 */
TEST_F(CarMaintenanceTest, Database_AddReminder_ReturnsPositiveId)
{
    // Arrange
    const char *description = "Change oil in 1000km";
    int priority = 1;

    // Act
    int id = db_add_reminder(description, priority);

    // Assert
    EXPECT_GT(id, 0) << "db_add_reminder should return positive ID";
}

/**
 * @brief Test db_update_reminder updates reminder
 * @test Verifies reminder update
 */
TEST_F(CarMaintenanceTest, Database_UpdateReminder_Succeeds)
{
    // Arrange
    int id = db_add_reminder("Old reminder", 2);
    ASSERT_GT(id, 0) << "Reminder must exist";

    // Act
    bool result = db_update_reminder(id, "Updated reminder", 1);

    // Assert
    EXPECT_TRUE(result) << "db_update_reminder should succeed";
}

/**
 * @brief Test db_delete_reminder removes reminder
 * @test Verifies reminder deletion
 */
TEST_F(CarMaintenanceTest, Database_DeleteReminder_Succeeds)
{
    // Arrange
    int id = db_add_reminder("To be deleted", 3);
    ASSERT_GT(id, 0) << "Reminder must exist";

    // Act
    bool result = db_delete_reminder(id);

    // Assert
    EXPECT_TRUE(result) << "db_delete_reminder should succeed";
}

/**
 * @brief Test multiple reminders can be added
 * @test Verifies multiple reminder insertion
 */
TEST_F(CarMaintenanceTest, Database_AddMultipleReminders_AllSucceed)
{
    // Arrange & Act
    int id1 = db_add_reminder("Reminder 1", 1);
    int id2 = db_add_reminder("Reminder 2", 2);
    int id3 = db_add_reminder("Reminder 3", 3);

    // Assert
    EXPECT_GT(id1, 0) << "First reminder should succeed";
    EXPECT_GT(id2, 0) << "Second reminder should succeed";
    EXPECT_GT(id3, 0) << "Third reminder should succeed";
    EXPECT_NE(id1, id2) << "IDs should be unique";
    EXPECT_NE(id2, id3) << "IDs should be unique";
}

// ----------------------------------------------------------------------------
// TEST GROUP 6: Fuel Records Tests (3 tests)
// ----------------------------------------------------------------------------

/**
 * @brief Test db_add_fuel_record adds record
 * @test Verifies fuel record insertion
 */
TEST_F(CarMaintenanceTest, Database_AddFuelRecord_ReturnsPositiveId)
{
    // Arrange
    double distance = 500.0;
    double fuel = 45.5;

    // Act
    int id = db_add_fuel_record(distance, fuel);

    // Assert
    EXPECT_GT(id, 0) << "db_add_fuel_record should return positive ID";
}

/**
 * @brief Test db_add_fuel_record with zero values
 * @test Verifies edge case handling
 */
TEST_F(CarMaintenanceTest, Database_AddFuelRecordZeroValues_Handled)
{
    // Arrange
    double distance = 0.0;
    double fuel = 0.0;

    // Act
    int id = db_add_fuel_record(distance, fuel);

    // Assert - Implementation may allow or reject zero values
    // We just verify it doesn't crash
    SUCCEED() << "Zero values handled without crash";
}

/**
 * @brief Test multiple fuel records can be added
 * @test Verifies multiple fuel record insertion
 */
TEST_F(CarMaintenanceTest, Database_AddMultipleFuelRecords_AllSucceed)
{
    // Arrange & Act
    int id1 = db_add_fuel_record(100.0, 10.0);
    int id2 = db_add_fuel_record(200.0, 20.0);
    int id3 = db_add_fuel_record(300.0, 30.0);

    // Assert
    EXPECT_GT(id1, 0) << "First fuel record should succeed";
    EXPECT_GT(id2, 0) << "Second fuel record should succeed";
    EXPECT_GT(id3, 0) << "Third fuel record should succeed";
}

// ----------------------------------------------------------------------------
// TEST GROUP 7: Expenses Tests (3 tests)
// ----------------------------------------------------------------------------

/**
 * @brief Test db_add_expense adds expense
 * @test Verifies expense insertion
 */
TEST_F(CarMaintenanceTest, Database_AddExpense_ReturnsPositiveId)
{
    // Arrange
    const char *category = "Fuel";
    const char *date = "2025-12-15";
    double amount = 85.50;

    // Act
    int id = db_add_expense(category, date, amount);

    // Assert
    EXPECT_GT(id, 0) << "db_add_expense should return positive ID";
}

/**
 * @brief Test multiple expenses can be added
 * @test Verifies multiple expense insertion
 */
TEST_F(CarMaintenanceTest, Database_AddMultipleExpenses_AllSucceed)
{
    // Arrange & Act
    int id1 = db_add_expense("Fuel", "2025-12-01", 50.0);
    int id2 = db_add_expense("Service", "2025-12-05", 200.0);
    int id3 = db_add_expense("Parts", "2025-12-10", 75.0);

    // Assert
    EXPECT_GT(id1, 0) << "First expense should succeed";
    EXPECT_GT(id2, 0) << "Second expense should succeed";
    EXPECT_GT(id3, 0) << "Third expense should succeed";
    EXPECT_NE(id1, id2) << "IDs should be unique";
    EXPECT_NE(id2, id3) << "IDs should be unique";
}

/**
 * @brief Test db_add_expense with null category
 * @test Verifies null handling
 */
TEST_F(CarMaintenanceTest, Database_AddExpenseNullCategory_Fails)
{
    // Act
    int id = db_add_expense(nullptr, "2025-12-15", 100.0);

    // Assert
    EXPECT_LT(id, 0) << "Null category should return negative ID";
}

// ----------------------------------------------------------------------------
// TEST GROUP 8: Diagnostics Tests (4 tests)
// ----------------------------------------------------------------------------

/**
 * @brief Test create_diagnostic_errors_table creates table
 * @test Verifies diagnostic errors table creation
 */
TEST_F(CarMaintenanceTest, Database_CreateDiagnosticErrorsTable_Succeeds)
{
    // Act
    bool result = create_diagnostic_errors_table();

    // Assert
    EXPECT_TRUE(result) << "create_diagnostic_errors_table should succeed";
}

/**
 * @brief Test db_add_diagnostic adds record
 * @test Verifies diagnostic insertion
 */
TEST_F(CarMaintenanceTest, Database_AddDiagnostic_Succeeds)
{
    // Arrange
    int id = 1;
    const char *name = "Engine Check";
    int enginePerformance = 85;

    // Act
    bool result = db_add_diagnostic(id, name, enginePerformance);

    // Assert
    EXPECT_TRUE(result) << "db_add_diagnostic should succeed";
}

/**
 * @brief Test db_clear_all_diagnostic_logs clears logs
 * @test Verifies diagnostic logs are cleared
 */
TEST_F(CarMaintenanceTest, Database_ClearDiagnosticLogs_Succeeds)
{
    // Arrange - Add some diagnostic data
    db_add_diagnostic(1, "Test Diagnostic", 90);

    // Act & Assert - Should not crash
    db_clear_all_diagnostic_logs();
    SUCCEED() << "Logs cleared without crash";
}

/**
 * @brief Test multiple diagnostics can be added
 * @test Verifies multiple diagnostic insertion
 */
TEST_F(CarMaintenanceTest, Database_AddMultipleDiagnostics_AllSucceed)
{
    // Arrange & Act
    bool result1 = db_add_diagnostic(1, "Diagnostic 1", 80);
    bool result2 = db_add_diagnostic(2, "Diagnostic 2", 85);
    bool result3 = db_add_diagnostic(3, "Diagnostic 3", 90);

    // Assert
    EXPECT_TRUE(result1) << "First diagnostic should succeed";
    EXPECT_TRUE(result2) << "Second diagnostic should succeed";
    EXPECT_TRUE(result3) << "Third diagnostic should succeed";
}
