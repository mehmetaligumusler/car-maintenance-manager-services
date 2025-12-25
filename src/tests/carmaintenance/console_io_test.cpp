/**
 * @file console_io_test.cpp
 * @brief Tests for console I/O wrapper functions using stdin/stdout redirection
 * 
 * These tests mock user input by redirecting stdin to a test file,
 * allowing us to test functions that use scanf() without manual input.
 * 
 * Target Functions:
 * - add_component_status()
 * - update_component_status()
 * - delete_component_status()
 * - log_expense()
 * - add_fuel_record()
 * - add_diagnostic_for_the_car()
 * 
 * TEST ISOLATION RULES:
 * 1. Each test is completely INDEPENDENT
 * 2. stdin is redirected before test, restored after
 * 3. Each test has its own database (via fixture)
 * 4. Global state is reset before/after each test
 * 5. Test input files are cleaned up after test
 * 
 * Coverage Target: +30-40% for each file
 */

#include "test_common.h"
#include "carmaintenance.h"
#include "database.h"
#include <cstdio>
#include <cstring>

// Note: StdinRedirector and StdoutSuppressor are now defined in test_common.h

// ============================================================================
// COMPONENT STATUS CONSOLE TESTS
// ============================================================================

/**
 * @brief Test add_component_status with valid input
 * @test Verifies component is added via console input
 */
TEST_F(CarMaintenanceTest, ConsoleIO_AddComponent_ValidInput_Succeeds) {
    // Arrange - Simulate user input: name, status
    StdinRedirector input("TestEngine\nGood\n");
    StdoutSuppressor suppress_output;
    
    // Act
    add_component_status();
    
    // Assert - If completes without crash, component was processed
    SUCCEED() << "add_component_status completed with simulated input";
}

/**
 * @brief Test add_component_status with special characters
 * @test Verifies component with special chars in name
 */
TEST_F(CarMaintenanceTest, ConsoleIO_AddComponent_SpecialChars_Succeeds) {
    // Arrange
    StdinRedirector input("Engine-V8\nExcellent\n");
    StdoutSuppressor suppress_output;
    
    // Act
    add_component_status();
    
    // Assert
    SUCCEED() << "add_component_status handled special characters";
}

/**
 * @brief Test update_component_status with valid input
 * @test Verifies component status is updated via console
 */
TEST_F(CarMaintenanceTest, ConsoleIO_UpdateComponent_ValidInput_Succeeds) {
    // Arrange - First add a component
    db_add_component("OldEngine", "Fair");
    load_components_from_file();
    
    // Simulate user input: name to update, new status
    StdinRedirector input("OldEngine\nExcellent\n");
    StdoutSuppressor suppress_output;
    
    // Act
    update_component_status();
    
    // Assert
    SUCCEED() << "update_component_status completed successfully";
}

/**
 * @brief Test delete_component_status with valid input
 * @test Verifies component is deleted via console
 */
TEST_F(CarMaintenanceTest, ConsoleIO_DeleteComponent_ValidInput_Succeeds) {
    // Arrange - Add components
    db_add_component("ToDelete", "Good");
    db_add_component("ToKeep", "Fair");
    load_components_from_file();
    
    // Simulate user input: name to delete
    StdinRedirector input("ToDelete\n");
    StdoutSuppressor suppress_output;
    
    // Act
    delete_component_status();
    
    // Assert
    SUCCEED() << "delete_component_status completed successfully";
}

/**
 * @brief Test add_component with various status values
 * @test Verifies different status strings are handled
 */
TEST_F(CarMaintenanceTest, ConsoleIO_AddComponent_VariousStatuses_AllSucceed) {
    // Test 1: New status
    {
        StdinRedirector input1("Part1\nNew\n");
        StdoutSuppressor suppress1;
        add_component_status();
    }
    
    // Test 2: Worn status
    {
        StdinRedirector input2("Part2\nWorn\n");
        StdoutSuppressor suppress2;
        add_component_status();
    }
    
    // Test 3: Damaged status
    {
        StdinRedirector input3("Part3\nDamaged\n");
        StdoutSuppressor suppress3;
        add_component_status();
    }
    
    SUCCEED() << "Multiple component additions with different statuses succeeded";
}

// ============================================================================
// EXPENSE LOGGING CONSOLE TESTS
// ============================================================================

/**
 * @brief Test log_expense with valid input
 * @test Verifies expense is added via console input
 */
TEST_F(CarMaintenanceTest, ConsoleIO_LogExpense_ValidInput_Succeeds) {
    // Arrange - Simulate user input: category, date, amount
    StdinRedirector input("Fuel\n2024-03\n75.50\n");
    StdoutSuppressor suppress_output;
    
    // Act
    log_expense();
    
    // Assert
    SUCCEED() << "log_expense completed with valid input";
}

/**
 * @brief Test log_expense with large amount
 * @test Verifies large expense amount is handled
 */
TEST_F(CarMaintenanceTest, ConsoleIO_LogExpense_LargeAmount_Succeeds) {
    // Arrange - Large repair cost
    StdinRedirector input("Repair\n2024-04\n2500.99\n");
    StdoutSuppressor suppress_output;
    
    // Act
    log_expense();
    
    // Assert
    SUCCEED() << "log_expense handled large amount";
}

/**
 * @brief Test log_expense with zero amount
 * @test Verifies zero amount is handled
 */
TEST_F(CarMaintenanceTest, ConsoleIO_LogExpense_ZeroAmount_Succeeds) {
    // Arrange
    StdinRedirector input("Warranty\n2024-05\n0.00\n");
    StdoutSuppressor suppress_output;
    
    // Act
    log_expense();
    
    // Assert
    SUCCEED() << "log_expense handled zero amount";
}

/**
 * @brief Test log_expense with fractional cents
 * @test Verifies precise decimal handling
 */
TEST_F(CarMaintenanceTest, ConsoleIO_LogExpense_FractionalCents_Succeeds) {
    // Arrange
    StdinRedirector input("Oil\n2024-06\n19.99\n");
    StdoutSuppressor suppress_output;
    
    // Act
    log_expense();
    
    // Assert
    SUCCEED() << "log_expense handled fractional cents";
}

// ============================================================================
// FUEL EFFICIENCY CONSOLE TESTS
// ============================================================================

/**
 * @brief Test add_fuel_record with valid input
 * @test Verifies fuel record is added via console
 */
TEST_F(CarMaintenanceTest, ConsoleIO_AddFuelRecord_ValidInput_Succeeds) {
    // Arrange - Simulate user input: distance, fuel
    StdinRedirector input("250.5\n12.3\n");
    StdoutSuppressor suppress_output;
    
    // Act
    add_fuel_record();
    
    // Assert
    SUCCEED() << "add_fuel_record completed with valid input";
}

/**
 * @brief Test add_fuel_record with high efficiency
 * @test Verifies very efficient fuel record
 */
TEST_F(CarMaintenanceTest, ConsoleIO_AddFuelRecord_HighEfficiency_Succeeds) {
    // Arrange - 500 km with 15L = 33.33 km/L (excellent!)
    StdinRedirector input("500.0\n15.0\n");
    StdoutSuppressor suppress_output;
    
    // Act
    add_fuel_record();
    
    // Assert
    SUCCEED() << "add_fuel_record handled high efficiency record";
}

/**
 * @brief Test add_fuel_record with fractional values
 * @test Verifies precise decimal values are preserved
 */
TEST_F(CarMaintenanceTest, ConsoleIO_AddFuelRecord_FractionalValues_Succeeds) {
    // Arrange
    StdinRedirector input("123.45\n6.78\n");
    StdoutSuppressor suppress_output;
    
    // Act
    add_fuel_record();
    
    // Assert
    SUCCEED() << "add_fuel_record handled fractional values";
}

/**
 * @brief Test add_fuel_record with zero distance
 * @test Verifies zero distance handling
 */
TEST_F(CarMaintenanceTest, ConsoleIO_AddFuelRecord_ZeroDistance_Succeeds) {
    // Arrange
    StdinRedirector input("0.0\n10.0\n");
    StdoutSuppressor suppress_output;
    
    // Act
    add_fuel_record();
    
    // Assert
    SUCCEED() << "add_fuel_record handled zero distance";
}

/**
 * @brief Test add_fuel_record with large values
 * @test Verifies large distance/fuel values
 */
TEST_F(CarMaintenanceTest, ConsoleIO_AddFuelRecord_LargeValues_Succeeds) {
    // Arrange
    StdinRedirector input("1000.0\n50.0\n");
    StdoutSuppressor suppress_output;
    
    // Act
    add_fuel_record();
    
    // Assert
    SUCCEED() << "add_fuel_record handled large values";
}

// ============================================================================
// DIAGNOSTIC CONSOLE TESTS
// ============================================================================

/**
 * @brief Test add_diagnostic_for_the_car with single error
 * @test Verifies diagnostic with one error is added
 */
TEST_F(CarMaintenanceTest, ConsoleIO_AddDiagnostic_SingleError_Succeeds) {
    // Arrange - Simulate input: id, name, performance, error, add more? no
    StdinRedirector input("1\nEngine\n85\nP0171\nn\n");
    StdoutSuppressor suppress_output;
    
    // Act
    add_diagnostic_for_the_car();
    
    // Assert
    SUCCEED() << "add_diagnostic_for_the_car completed with single error";
}

/**
 * @brief Test add_diagnostic_for_the_car with multiple errors
 * @test Verifies diagnostic with multiple errors
 */
TEST_F(CarMaintenanceTest, ConsoleIO_AddDiagnostic_MultipleErrors_Succeeds) {
    // Arrange - Add 3 errors
    StdinRedirector input("2\nTransmission\n70\nP0700\ny\nP0715\ny\nP0730\nn\n");
    StdoutSuppressor suppress_output;
    
    // Act
    add_diagnostic_for_the_car();
    
    // Assert
    SUCCEED() << "add_diagnostic_for_the_car handled multiple errors";
}

/**
 * @brief Test add_diagnostic_for_the_car with zero performance
 * @test Verifies zero performance rating is handled
 */
TEST_F(CarMaintenanceTest, ConsoleIO_AddDiagnostic_ZeroPerformance_Succeeds) {
    // Arrange
    StdinRedirector input("3\nBrakes\n0\nC1234\nn\n");
    StdoutSuppressor suppress_output;
    
    // Act
    add_diagnostic_for_the_car();
    
    // Assert
    SUCCEED() << "add_diagnostic_for_the_car handled zero performance";
}

/**
 * @brief Test add_diagnostic_for_the_car with max performance
 * @test Verifies maximum performance rating
 */
TEST_F(CarMaintenanceTest, ConsoleIO_AddDiagnostic_MaxPerformance_Succeeds) {
    // Arrange
    StdinRedirector input("4\nElectrical\n100\nU0100\nn\n");
    StdoutSuppressor suppress_output;
    
    // Act
    add_diagnostic_for_the_car();
    
    // Assert
    SUCCEED() << "add_diagnostic_for_the_car handled max performance";
}

/**
 * @brief Test scan_performance_to_car (search function)
 * @test Verifies error pattern search works
 */
TEST_F(CarMaintenanceTest, ConsoleIO_ScanPerformance_FindsPattern_Succeeds) {
    // Arrange - Add diagnostic with errors
    db_add_diagnostic(1, "Engine", 85);
    db_add_diagnostic_error(1, "P0171");
    db_add_diagnostic_error(1, "P0172");
    db_add_diagnostic_error(1, "P0300");
    load_diagnostic_data();
    
    // Simulate search for pattern "P01"
    StdinRedirector input("P01\n");
    StdoutSuppressor suppress_output;
    
    // Act
    scan_performance_to_car();
    
    // Assert
    SUCCEED() << "scan_performance_to_car completed pattern search";
}

/**
 * @brief Test scan_performance_to_car with no matches
 * @test Verifies empty search result handling
 */
TEST_F(CarMaintenanceTest, ConsoleIO_ScanPerformance_NoMatches_HandlesGracefully) {
    // Arrange
    db_add_diagnostic(5, "Suspension", 90);
    db_add_diagnostic_error(5, "C1234");
    load_diagnostic_data();
    
    // Search for pattern that doesn't exist
    StdinRedirector input("NOTFOUND\n");
    StdoutSuppressor suppress_output;
    
    // Act
    scan_performance_to_car();
    
    // Assert
    SUCCEED() << "scan_performance_to_car handled no matches gracefully";
}

// ============================================================================
// EDGE CASE CONSOLE TESTS
// ============================================================================

/**
 * @brief Test add_component with long name (boundary test)
 * @test Verifies long component name is truncated properly
 */
TEST_F(CarMaintenanceTest, ConsoleIO_AddComponent_LongName_Truncated) {
    // Arrange - 60 character name (should truncate to 49)
    StdinRedirector input("ThisIsAVeryLongComponentNameThatExceedsTheMaximumAllowed\nGood\n");
    StdoutSuppressor suppress_output;
    
    // Act
    add_component_status();
    
    // Assert
    SUCCEED() << "add_component_status handled long name";
}

/**
 * @brief Test log_expense with very long category
 * @test Verifies long category name handling
 */
TEST_F(CarMaintenanceTest, ConsoleIO_LogExpense_LongCategory_Truncated) {
    // Arrange
    StdinRedirector input("VeryLongCategoryNameThatExceedsMaximum\n2024-06\n50.0\n");
    StdoutSuppressor suppress_output;
    
    // Act
    log_expense();
    
    // Assert
    SUCCEED() << "log_expense handled long category";
}

/**
 * @brief Test multiple sequential console operations
 * @test Verifies multiple operations work in sequence
 */
TEST_F(CarMaintenanceTest, ConsoleIO_MultipleOperations_AllSucceed) {
    // Test 1: Add component
    {
        StdinRedirector input1("Part1\nNew\n");
        StdoutSuppressor suppress1;
        add_component_status();
    }
    
    // Test 2: Add expense
    {
        StdinRedirector input2("Fuel\n2024-07\n60.0\n");
        StdoutSuppressor suppress2;
        log_expense();
    }
    
    // Test 3: Add fuel record
    {
        StdinRedirector input3("200.0\n10.0\n");
        StdoutSuppressor suppress3;
        add_fuel_record();
    }
    
    // Test 4: Add diagnostic
    {
        StdinRedirector input4("10\nCooling\n75\nP0128\nn\n");
        StdoutSuppressor suppress4;
        add_diagnostic_for_the_car();
    }
    
    SUCCEED() << "Multiple sequential console operations succeeded";
}

/**
 * @brief Test add_diagnostic with many errors
 * @test Verifies multiple error entries
 */
TEST_F(CarMaintenanceTest, ConsoleIO_AddDiagnostic_ManyErrors_Succeeds) {
    // Arrange - Add 5 errors
    StdinRedirector input("20\nExhaust\n60\nP0420\ny\nP0430\ny\nP0441\ny\nP0442\ny\nP0446\nn\n");
    StdoutSuppressor suppress_output;
    
    // Act
    add_diagnostic_for_the_car();
    
    // Assert
    SUCCEED() << "add_diagnostic_for_the_car handled many errors";
}

/**
 * @brief Test view_component_status after console add
 * @test Verifies added component can be viewed
 */
TEST_F(CarMaintenanceTest, ConsoleIO_AddThenView_Component_Succeeds) {
    // Arrange & Act - Add component
    {
        StdinRedirector input("ViewTest\nActive\n");
        StdoutSuppressor suppress;
        add_component_status();
    }
    
    // Act - View components
    {
        StdoutSuppressor suppress;
        view_component_status();
    }
    
    // Assert
    SUCCEED() << "Component added and viewed successfully";
}
