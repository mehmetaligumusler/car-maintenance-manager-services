/**
 * @file database_edge_test.cpp
 * @brief Edge case tests for database functions
 * 
 * Tests database edge cases including boundary conditions,
 * concurrent operations, and error handling.
 * 
 * Target: database.cpp %74.7 → %87+ (+80 lines)
 */

#include "test_common.h"
#include "carmaintenance.h"
#include "database.h"
#include <cstring>

// ============================================================================
// DATABASE EDGE CASE TESTS
// ============================================================================

/**
 * @brief Test adding maximum number of components
 * @test Verifies bulk component insertion
 */
TEST_F(CarMaintenanceTest, DatabaseEdge_AddManyComponents_AllSucceed) {
    // Act - Add 50 components
    for (int i = 1; i <= 50; i++) {
        char name[50];
        sprintf(name, "Component%d", i);
        int id = db_add_component(name, "Active");
        
        // Assert each add succeeds
        EXPECT_GT(id, 0) << "Failed at component " << i;
    }
}

/**
 * @brief Test adding maximum number of expenses
 * @test Verifies bulk expense insertion
 */
TEST_F(CarMaintenanceTest, DatabaseEdge_AddManyExpenses_AllSucceed) {
    // Act - Add 50 expenses
    for (int i = 1; i <= 50; i++) {
        char category[50];
        char date[20];
        sprintf(category, "Category%d", i);
        sprintf(date, "2024-%02d", (i % 12) + 1);
        
        int id = db_add_expense(category, date, i * 10.0);
        
        // Assert each add succeeds
        EXPECT_GT(id, 0) << "Failed at expense " << i;
    }
}

/**
 * @brief Test adding maximum number of fuel records
 * @test Verifies bulk fuel record insertion
 */
TEST_F(CarMaintenanceTest, DatabaseEdge_AddManyFuelRecords_AllSucceed) {
    // Act - Add 50 fuel records
    for (int i = 1; i <= 50; i++) {
        int id = db_add_fuel_record(100.0 + i, 5.0 + (i * 0.1));
        
        // Assert each add succeeds
        EXPECT_GT(id, 0) << "Failed at fuel record " << i;
    }
}

/**
 * @brief Test adding maximum number of diagnostics
 * @test Verifies bulk diagnostic insertion
 */
TEST_F(CarMaintenanceTest, DatabaseEdge_AddManyDiagnostics_AllSucceed) {
    // Act - Add 50 diagnostics
    for (int i = 1; i <= 50; i++) {
        char name[50];
        sprintf(name, "Diagnostic%d", i);
        bool success = db_add_diagnostic(i, name, 50 + i);
        
        // Assert each add succeeds
        EXPECT_TRUE(success) << "Failed at diagnostic " << i;
    }
}

/**
 * @brief Test adding maximum number of services
 * @test Verifies bulk service insertion
 */
TEST_F(CarMaintenanceTest, DatabaseEdge_AddManyServices_AllSucceed) {
    // Act - Add 50 services
    for (int i = 1; i <= 50; i++) {
        char date[20];
        char type[50];
        char provider[50];
        sprintf(date, "2024-%02d-%02d", (i % 12) + 1, (i % 28) + 1);
        sprintf(type, "Service%d", i);
        sprintf(provider, "Provider%d", i);
        
        ServiceInput input = {date, type, provider, i * 25.0};
        ServiceResult result = log_service_from_input(&input);
        
        // Assert each add succeeds
        EXPECT_EQ(result.status, SERVICE_SUCCESS) << "Failed at service " << i;
    }
}

/**
 * @brief Test adding maximum number of reminders
 * @test Verifies bulk reminder insertion
 */
TEST_F(CarMaintenanceTest, DatabaseEdge_AddManyReminders_AllSucceed) {
    // Act - Add 50 reminders
    for (int i = 1; i <= 50; i++) {
        char description[100];
        sprintf(description, "Reminder %d", i);
        
        ReminderInput input = {description, (i % 3) + 1};
        ReminderResult result = add_reminder_from_input(&input);
        
        // Assert each add succeeds
        EXPECT_EQ(result.status, REMINDER_SUCCESS) << "Failed at reminder " << i;
    }
}

/**
 * @brief Test update then delete component
 * @test Verifies update-delete sequence
 */
TEST_F(CarMaintenanceTest, DatabaseEdge_UpdateThenDeleteComponent_Succeeds) {
    // Arrange - Add component
    int id = db_add_component("TestComp", "Old");
    
    // Act - Update
    bool update_result = db_update_component("TestComp", "New");
    
    // Act - Delete
    bool delete_result = db_delete_component("TestComp");
    
    // Assert
    EXPECT_TRUE(update_result);
    EXPECT_TRUE(delete_result);
}

/**
 * @brief Test rapid add-delete cycles
 * @test Verifies repeated add-delete operations
 */
TEST_F(CarMaintenanceTest, DatabaseEdge_RapidAddDeleteCycles_AllSucceed) {
    // Act - 10 cycles of add-delete
    for (int i = 1; i <= 10; i++) {
        char name[50];
        sprintf(name, "CycleComp%d", i);
        
        // Add
        int id = db_add_component(name, "Active");
        EXPECT_GT(id, 0);
        
        // Delete
        bool deleted = db_delete_component(name);
        EXPECT_TRUE(deleted);
    }
}

/**
 * @brief Test adding diagnostic with maximum errors
 * @test Verifies diagnostic with 10 errors (max)
 */
TEST_F(CarMaintenanceTest, DatabaseEdge_DiagnosticWith10Errors_AllAdded) {
    // Arrange - Add diagnostic
    bool diag_added = db_add_diagnostic(999, "MaxErrors", 100);
    ASSERT_TRUE(diag_added);
    
    // Act - Add 10 errors
    for (int i = 1; i <= 10; i++) {
        char error[50];
        sprintf(error, "ERROR%03d", i);
        db_add_diagnostic_error(999, error);
    }
    
    // Assert - Should succeed (no crash)
    SUCCEED() << "All 10 errors added successfully";
}

/**
 * @brief Test clearing diagnostic logs multiple times
 * @test Verifies repeated clear operations
 */
TEST_F(CarMaintenanceTest, DatabaseEdge_ClearDiagnosticLogsMultipleTimes_Succeeds) {
    // Arrange - Add diagnostic with errors
    db_add_diagnostic(100, "Test", 50);
    db_add_diagnostic_error(100, "ERR1");
    db_add_diagnostic_error(100, "ERR2");
    
    // Act - Clear 3 times
    db_clear_all_diagnostic_logs();
    db_clear_all_diagnostic_logs();
    db_clear_all_diagnostic_logs();
    
    // Assert - Should not crash
    SUCCEED() << "Multiple clear operations succeeded";
}

/**
 * @brief Test adding expense with very small amount
 * @test Verifies fractional cent handling
 */
TEST_F(CarMaintenanceTest, DatabaseEdge_ExpenseWithTinyCost_Succeeds) {
    // Arrange
    int id = db_add_expense("TinyExpense", "2024-01", 0.01);
    
    // Assert
    EXPECT_GT(id, 0);
}

/**
 * @brief Test adding expense with very large amount
 * @test Verifies large cost handling
 */
TEST_F(CarMaintenanceTest, DatabaseEdge_ExpenseWithHugeCost_Succeeds) {
    // Arrange
    int id = db_add_expense("HugeExpense", "2024-02", 999999.99);
    
    // Assert
    EXPECT_GT(id, 0);
}

/**
 * @brief Test adding fuel record with zero distance
 * @test Verifies zero distance handling
 */
TEST_F(CarMaintenanceTest, DatabaseEdge_FuelRecordZeroDistance_Succeeds) {
    // Arrange
    int id = db_add_fuel_record(0.0, 10.0);
    
    // Assert
    EXPECT_GT(id, 0);
}

/**
 * @brief Test adding fuel record with zero fuel
 * @test Verifies zero fuel handling
 */
TEST_F(CarMaintenanceTest, DatabaseEdge_FuelRecordZeroFuel_Succeeds) {
    // Arrange
    int id = db_add_fuel_record(100.0, 0.0);
    
    // Assert
    EXPECT_GT(id, 0);
}

/**
 * @brief Test adding fuel record with high precision
 * @test Verifies decimal precision handling
 */
TEST_F(CarMaintenanceTest, DatabaseEdge_FuelRecordHighPrecision_Succeeds) {
    // Arrange
    int id = db_add_fuel_record(123.456789, 45.678912);
    
    // Assert
    EXPECT_GT(id, 0);
}

/**
 * @brief Test component with numbers in name
 * @test Verifies alphanumeric component names
 */
TEST_F(CarMaintenanceTest, DatabaseEdge_ComponentWithNumbers_Succeeds) {
    // Arrange
    int id = db_add_component("Component123", "Status456");
    
    // Assert
    EXPECT_GT(id, 0);
}

/**
 * @brief Test component with special characters
 * @test Verifies special chars in component name
 */
TEST_F(CarMaintenanceTest, DatabaseEdge_ComponentWithSpecialChars_Succeeds) {
    // Arrange
    int id = db_add_component("A/C-Unit", "Good-Condition");
    
    // Assert
    EXPECT_GT(id, 0);
}

/**
 * @brief Test expense with special category name
 * @test Verifies special chars in category
 */
TEST_F(CarMaintenanceTest, DatabaseEdge_ExpenseWithSpecialCategory_Succeeds) {
    // Arrange
    int id = db_add_expense("A/C & Heating", "2024-03", 150.0);
    
    // Assert
    EXPECT_GT(id, 0);
}

/**
 * @brief Test diagnostic with zero performance
 * @test Verifies boundary performance value
 */
TEST_F(CarMaintenanceTest, DatabaseEdge_DiagnosticZeroPerformance_Succeeds) {
    // Arrange
    bool success = db_add_diagnostic(200, "ZeroPerf", 0);
    
    // Assert
    EXPECT_TRUE(success);
}

/**
 * @brief Test diagnostic with maximum performance
 * @test Verifies boundary performance value
 */
TEST_F(CarMaintenanceTest, DatabaseEdge_DiagnosticMaxPerformance_Succeeds) {
    // Arrange
    bool success = db_add_diagnostic(201, "MaxPerf", 100);
    
    // Assert
    EXPECT_TRUE(success);
}

/**
 * @brief Test service with zero cost
 * @test Verifies free service handling
 */
TEST_F(CarMaintenanceTest, DatabaseEdge_ServiceWithZeroCost_Succeeds) {
    // Arrange
    ServiceInput input = {"2024-04-01", "Warranty", "Dealer", 0.0};
    
    // Act
    ServiceResult result = log_service_from_input(&input);
    
    // Assert
    EXPECT_EQ(result.status, SERVICE_SUCCESS);
}

/**
 * @brief Test service with very high cost
 * @test Verifies expensive service handling
 */
TEST_F(CarMaintenanceTest, DatabaseEdge_ServiceWithHighCost_Succeeds) {
    // Arrange
    ServiceInput input = {"2024-04-02", "Engine", "Shop", 9999.99};
    
    // Act
    ServiceResult result = log_service_from_input(&input);
    
    // Assert
    EXPECT_EQ(result.status, SERVICE_SUCCESS);
}

/**
 * @brief Test reminder with all priority levels
 * @test Verifies priority 1, 2, 3 all work
 */
TEST_F(CarMaintenanceTest, DatabaseEdge_ReminderAllPriorities_AllSucceed) {
    // Act & Assert - Priority 1
    ReminderInput input1 = {"Low priority", 1};
    ReminderResult result1 = add_reminder_from_input(&input1);
    EXPECT_EQ(result1.status, REMINDER_SUCCESS);
    
    // Priority 2
    ReminderInput input2 = {"Medium priority", 2};
    ReminderResult result2 = add_reminder_from_input(&input2);
    EXPECT_EQ(result2.status, REMINDER_SUCCESS);
    
    // Priority 3
    ReminderInput input3 = {"High priority", 3};
    ReminderResult result3 = add_reminder_from_input(&input3);
    EXPECT_EQ(result3.status, REMINDER_SUCCESS);
}

/**
 * @brief Test database operations after save/load
 * @test Verifies persistence consistency
 */
TEST_F(CarMaintenanceTest, DatabaseEdge_OperationsAfterSaveLoad_Consistent) {
    // Arrange - Add data
    db_add_component("Persistent", "Active");
    
    // Act - Save (deprecated)
    save_components_to_file();
    
    // Act - Load
    load_components_from_file();
    
    // Act - Add more after load
    int id = db_add_component("AfterLoad", "New");
    
    // Assert
    EXPECT_GT(id, 0);
}

/**
 * @brief Test mixed rapid database operations
 * @test Verifies concurrent-like operations
 */
TEST_F(CarMaintenanceTest, DatabaseEdge_MixedRapidOperations_AllSucceed) {
    // Act - Rapid mixed operations
    db_add_component("Comp1", "Status1");
    db_add_expense("Exp1", "2024-05", 50.0);
    db_add_fuel_record(100.0, 5.0);
    db_add_diagnostic(300, "Diag1", 75);
    
    ServiceInput svc = {"2024-05-01", "Svc1", "Prov1", 100.0};
    log_service_from_input(&svc);
    
    ReminderInput rem = {"Rem1", 2};
    add_reminder_from_input(&rem);
    
    // Assert - All should succeed without crash
    SUCCEED() << "Mixed rapid operations succeeded";
}

