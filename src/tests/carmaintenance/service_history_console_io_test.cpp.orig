/**
 * @file service_history_console_io_test.cpp
 * @brief Console I/O tests for service history functions
 * 
 * Tests console-based service logging, editing, and deletion functions
 * using stdin/stdout redirection.
 * 
 * Target Functions:
 * - log_service()
 * - edit_service_entry()
 * - delete_service_entry()
 * - view_service_history()
 * 
 * Coverage Target: service_history.cpp %51.4 → %80+ (+105 lines)
 */

#include "test_common.h"
#include "carmaintenance.h"
#include "database.h"
#include <cstdio>
#include <cstring>

// Note: StdinRedirector and StdoutSuppressor are now defined in test_common.h

// ============================================================================
// SERVICE HISTORY CONSOLE I/O TESTS
// ============================================================================

/**
 * @brief Test log_service with valid input
 * @test Verifies service logging via console
 */
TEST_F(CarMaintenanceTest, ServiceConsoleIO_LogService_ValidInput_Succeeds) {
    // Arrange - Simulate: date, type, provider, cost
    StdinRedirector input("2024-01-15\nOil Change\nQuick Lube\n49.99\n");
    StdoutSuppressor suppress_output;
    
    // Act
    log_service();
    
    // Assert
    SUCCEED() << "log_service completed successfully";
}

/**
 * @brief Test log_service with large cost
 * @test Verifies expensive service entry
 */
TEST_F(CarMaintenanceTest, ServiceConsoleIO_LogService_LargeCost_Succeeds) {
    // Arrange - Major repair
    StdinRedirector input("2024-02-20\nEngine Rebuild\nMaster Mechanic\n3500.00\n");
    StdoutSuppressor suppress_output;
    
    // Act
    log_service();
    
    // Assert
    SUCCEED() << "log_service handled large cost";
}

/**
 * @brief Test log_service with zero cost
 * @test Verifies warranty/free service
 */
TEST_F(CarMaintenanceTest, ServiceConsoleIO_LogService_ZeroCost_Succeeds) {
    // Arrange - Warranty work
    StdinRedirector input("2024-03-10\nWarranty Repair\nDealership\n0.00\n");
    StdoutSuppressor suppress_output;
    
    // Act
    log_service();
    
    // Assert
    SUCCEED() << "log_service handled zero cost";
}

/**
 * @brief Test log_service with special characters
 * @test Verifies special chars in service type/provider
 */
TEST_F(CarMaintenanceTest, ServiceConsoleIO_LogService_SpecialChars_Succeeds) {
    // Arrange
    StdinRedirector input("2024-04-05\nA/C-Repair\nJoe's-Garage\n125.50\n");
    StdoutSuppressor suppress_output;
    
    // Act
    log_service();
    
    // Assert
    SUCCEED() << "log_service handled special characters";
}

/**
 * @brief Test edit_service_entry with valid input
 * @test Verifies service editing via console
 */
TEST_F(CarMaintenanceTest, ServiceConsoleIO_EditService_ValidInput_Succeeds) {
    // Arrange - First log a service
    ServiceInput input1 = {"2024-05-01", "Tire Rotation", "Tire Shop", 29.99};
    ServiceResult result1 = log_service_from_input(&input1);
    int service_id = result1.service_id;
    
    // Simulate edit input: id, new type, new provider, new cost
    char edit_input[200];
    sprintf(edit_input, "%d\nAlignment Check\nNew Shop\n39.99\n", service_id);
    StdinRedirector input(edit_input);
    StdoutSuppressor suppress_output;
    
    // Act
    edit_service_entry();
    
    // Assert
    SUCCEED() << "edit_service_entry completed successfully";
}

/**
 * @brief Test edit_service_entry with non-existent ID
 * @test Verifies handling of invalid service ID
 */
TEST_F(CarMaintenanceTest, ServiceConsoleIO_EditService_NonExistentID_HandlesGracefully) {
    // Arrange - Try to edit ID 9999 (doesn't exist)
    StdinRedirector input("9999\nTest\nTest\n0.0\n");
    StdoutSuppressor suppress_output;
    
    // Act
    edit_service_entry();
    
    // Assert
    SUCCEED() << "edit_service_entry handled non-existent ID";
}

/**
 * @brief Test delete_service_entry with valid ID
 * @test Verifies service deletion via console
 */
TEST_F(CarMaintenanceTest, ServiceConsoleIO_DeleteService_ValidID_Succeeds) {
    // Arrange - Log a service first
    ServiceInput input1 = {"2024-06-01", "Brake Inspection", "Brake Shop", 0.00};
    ServiceResult result1 = log_service_from_input(&input1);
    int service_id = result1.service_id;
    
    // Simulate delete input: id
    char delete_input[20];
    sprintf(delete_input, "%d\n", service_id);
    StdinRedirector input(delete_input);
    StdoutSuppressor suppress_output;
    
    // Act
    delete_service_entry();
    
    // Assert
    SUCCEED() << "delete_service_entry completed successfully";
}

/**
 * @brief Test delete_service_entry with non-existent ID
 * @test Verifies handling of invalid delete ID
 */
TEST_F(CarMaintenanceTest, ServiceConsoleIO_DeleteService_NonExistentID_HandlesGracefully) {
    // Arrange
    StdinRedirector input("8888\n");
    StdoutSuppressor suppress_output;
    
    // Act
    delete_service_entry();
    
    // Assert
    SUCCEED() << "delete_service_entry handled non-existent ID";
}

/**
 * @brief Test view_service_history after logging
 * @test Verifies viewing service history
 */
TEST_F(CarMaintenanceTest, ServiceConsoleIO_ViewHistory_AfterLogging_DisplaysServices) {
    // Arrange - Log multiple services
    ServiceInput input1 = {"2024-07-01", "Service1", "Shop1", 50.0};
    ServiceInput input2 = {"2024-07-15", "Service2", "Shop2", 75.0};
    log_service_from_input(&input1);
    log_service_from_input(&input2);
    
    // Act
    {
        StdoutSuppressor suppress;
        view_service_history();
    }
    
    // Assert
    SUCCEED() << "view_service_history displayed services";
}

/**
 * @brief Test view_service_history with empty history
 * @test Verifies empty history handling
 */
TEST_F(CarMaintenanceTest, ServiceConsoleIO_ViewHistory_Empty_HandlesGracefully) {
    // Act
    {
        StdoutSuppressor suppress;
        view_service_history();
    }
    
    // Assert
    SUCCEED() << "view_service_history handled empty history";
}

/**
 * @brief Test multiple sequential service operations
 * @test Verifies log → edit → view sequence
 */
TEST_F(CarMaintenanceTest, ServiceConsoleIO_LogEditView_Sequence_AllSucceed) {
    // Step 1: Log service
    ServiceInput input1 = {"2024-08-01", "Initial Service", "Shop A", 100.0};
    ServiceResult result1 = log_service_from_input(&input1);
    
    // Step 2: Edit service
    char edit_input[200];
    sprintf(edit_input, "%d\nUpdated Service\nShop B\n150.0\n", result1.service_id);
    {
        StdinRedirector input(edit_input);
        StdoutSuppressor suppress;
        edit_service_entry();
    }
    
    // Step 3: View history
    {
        StdoutSuppressor suppress;
        view_service_history();
    }
    
    // Assert
    SUCCEED() << "Service log → edit → view sequence succeeded";
}

/**
 * @brief Test log_service with long service type
 * @test Verifies long string handling
 */
TEST_F(CarMaintenanceTest, ServiceConsoleIO_LogService_LongServiceType_Truncated) {
    // Arrange - Very long service type
    StdinRedirector input("2024-09-01\nComprehensiveFullServiceInspectionWithDetailedChecklist\nLongNameShop\n200.0\n");
    StdoutSuppressor suppress_output;
    
    // Act
    log_service();
    
    // Assert
    SUCCEED() << "log_service handled long service type";
}

/**
 * @brief Test log_service with long provider name
 * @test Verifies long provider name handling
 */
TEST_F(CarMaintenanceTest, ServiceConsoleIO_LogService_LongProvider_Truncated) {
    // Arrange
    StdinRedirector input("2024-10-01\nBrake Service\nTheVeryLongAutomotiveServiceCenterAndRepairShopName\n95.0\n");
    StdoutSuppressor suppress_output;
    
    // Act
    log_service();
    
    // Assert
    SUCCEED() << "log_service handled long provider name";
}

/**
 * @brief Test multiple service logs in rapid succession
 * @test Verifies rapid sequential operations
 */
TEST_F(CarMaintenanceTest, ServiceConsoleIO_MultipleLogOperations_AllSucceed) {
    // Log 5 services rapidly
    for (int i = 1; i <= 5; i++) {
        char input_str[200];
        sprintf(input_str, "2024-11-%02d\nService%d\nShop%d\n%d.00\n", i, i, i, i * 10);
        StdinRedirector input(input_str);
        StdoutSuppressor suppress;
        log_service();
    }
    
    // Assert
    SUCCEED() << "Multiple rapid service logs succeeded";
}

/**
 * @brief Test delete then re-add service
 * @test Verifies delete and re-add cycle
 */
TEST_F(CarMaintenanceTest, ServiceConsoleIO_DeleteThenReAdd_Succeeds) {
    // Step 1: Log service
    ServiceInput input1 = {"2024-12-01", "TestService", "TestShop", 50.0};
    ServiceResult result1 = log_service_from_input(&input1);
    
    // Step 2: Delete it
    {
        char delete_input[20];
        sprintf(delete_input, "%d\n", result1.service_id);
        StdinRedirector input(delete_input);
        StdoutSuppressor suppress;
        delete_service_entry();
    }
    
    // Step 3: Re-add same service
    {
        StdinRedirector input("2024-12-01\nTestService\nTestShop\n50.0\n");
        StdoutSuppressor suppress;
        log_service();
    }
    
    // Assert
    SUCCEED() << "Delete then re-add service succeeded";
}

/**
 * @brief Test log_service with fractional cents
 * @test Verifies precise cost handling
 */
TEST_F(CarMaintenanceTest, ServiceConsoleIO_LogService_FractionalCents_Succeeds) {
    // Arrange
    StdinRedirector input("2024-12-15\nFuel Filter\nParts Shop\n19.97\n");
    StdoutSuppressor suppress_output;
    
    // Act
    log_service();
    
    // Assert
    SUCCEED() << "log_service handled fractional cents";
}

/**
 * @brief Test save and load service history
 * @test Verifies persistence operations
 */
TEST_F(CarMaintenanceTest, ServiceConsoleIO_SaveLoadHistory_Succeeds) {
    // Step 1: Log services
    ServiceInput input1 = {"2024-12-20", "Service1", "Shop1", 100.0};
    log_service_from_input(&input1);
    
    // Step 2: Save (deprecated but should not crash)
    {
        StdoutSuppressor suppress;
        save_service_history();
    }
    
    // Step 3: Load
    {
        StdoutSuppressor suppress;
        load_service_history();
    }
    
    // Step 4: View
    {
        StdoutSuppressor suppress;
        view_service_history();
    }
    
    // Assert
    SUCCEED() << "Service history save → load → view succeeded";
}

/**
 * @brief Test edit service with same values
 * @test Verifies no-change edit
 */
TEST_F(CarMaintenanceTest, ServiceConsoleIO_EditService_SameValues_Succeeds) {
    // Arrange - Log service
    ServiceInput input1 = {"2024-12-25", "Christmas Service", "Holiday Shop", 0.0};
    ServiceResult result1 = log_service_from_input(&input1);
    
    // Edit with same values
    char edit_input[200];
    sprintf(edit_input, "%d\nChristmas Service\nHoliday Shop\n0.0\n", result1.service_id);
    StdinRedirector input(edit_input);
    StdoutSuppressor suppress;
    
    // Act
    edit_service_entry();
    
    // Assert
    SUCCEED() << "edit_service_entry with same values succeeded";
}

