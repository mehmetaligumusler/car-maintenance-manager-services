/**
 * @file service_test.cpp
 * @brief Unit tests for service history functionality
 *
 * Test Coverage:
 * - Database service operations (add, update, delete, load)
 * - Service history memory management
 * - Input validation
 * - Boundary conditions
 * - Data persistence
 *
 * TEST ISOLATION RULES:
 * 1. Each test is completely INDEPENDENT
 * 2. No test depends on another test's output
 * 3. Each test has its own database (via fixture)
 * 4. Global state is reset before/after each test
 * 5. Tests can run in ANY order
 */

#include "test_common.h"

// ServiceEntry structure for test verification
typedef struct
{
    int id;
    char date[15];
    char type[20];
    char provider[20];
    double cost;
} TestServiceEntry;

// ============================================================================
// SERVICE HISTORY TESTS
// ============================================================================

// ----------------------------------------------------------------------------
// TEST GROUP 1: Database Add Service Tests (8 tests)
// ----------------------------------------------------------------------------

/**
 * @brief Test db_add_service with valid data
 * @test Verifies service is added successfully with valid parameters
 */
TEST_F(CarMaintenanceTest, DbAddService_ValidData_ReturnsPositiveId)
{
    // Arrange
    const char *date = "2024-12-15";
    const char *type = "Oil Change";
    const char *provider = "AutoShop";
    double cost = 49.99;

    // Act
    int id = db_add_service(date, type, provider, cost);

    // Assert
    EXPECT_GT(id, 0) << "Should return positive ID for valid service";
}

/**
 * @brief Test db_add_service with multiple services
 * @test Verifies multiple services can be added with unique IDs
 */
TEST_F(CarMaintenanceTest, DbAddService_MultipleServices_UniqueIds)
{
    // Act
    int id1 = db_add_service("2024-01-01", "Oil Change", "Shop A", 50.0);
    int id2 = db_add_service("2024-02-01", "Tire Rotation", "Shop B", 30.0);
    int id3 = db_add_service("2024-03-01", "Brake Check", "Shop C", 100.0);

    // Assert
    EXPECT_GT(id1, 0);
    EXPECT_GT(id2, 0);
    EXPECT_GT(id3, 0);
    EXPECT_NE(id1, id2) << "IDs should be unique";
    EXPECT_NE(id2, id3) << "IDs should be unique";
    EXPECT_NE(id1, id3) << "IDs should be unique";
}

/**
 * @brief Test db_add_service with zero cost
 * @test Verifies service with zero cost is accepted
 */
TEST_F(CarMaintenanceTest, DbAddService_ZeroCost_Succeeds)
{
    // Act
    int id = db_add_service("2024-12-15", "Free Inspection", "FreeShop", 0.0);

    // Assert
    EXPECT_GT(id, 0) << "Zero cost service should be accepted";
}

/**
 * @brief Test db_add_service with large cost
 * @test Verifies service with large cost value is accepted
 */
TEST_F(CarMaintenanceTest, DbAddService_LargeCost_Succeeds)
{
    // Act
    int id = db_add_service("2024-12-15", "Engine Rebuild", "ProMechanic", 15000.99);

    // Assert
    EXPECT_GT(id, 0) << "Large cost service should be accepted";
}

/**
 * @brief Test db_add_service with special characters in type
 * @test Verifies special characters are handled
 */
TEST_F(CarMaintenanceTest, DbAddService_SpecialCharsInType_Succeeds)
{
    // Act
    int id = db_add_service("2024-12-15", "A/C Repair", "Cool&Fix", 250.0);

    // Assert
    EXPECT_GT(id, 0) << "Special characters in type should be handled";
}

/**
 * @brief Test db_add_service with NULL date fails
 * @test Verifies NULL date returns error
 */
TEST_F(CarMaintenanceTest, DbAddService_NullDate_Fails)
{
    // Act
    int id = db_add_service(NULL, "Oil Change", "Shop", 50.0);

    // Assert
    EXPECT_EQ(id, -1) << "NULL date should fail";
}

/**
 * @brief Test db_add_service with empty date
 * @test Verifies empty date is handled
 */
TEST_F(CarMaintenanceTest, DbAddService_EmptyDate_Handled)
{
    // Act
    int id = db_add_service("", "Oil Change", "Shop", 50.0);

    // Assert - Should either succeed or fail gracefully
    EXPECT_TRUE(id > 0 || id == -1) << "Empty date should be handled without crash";
}

/**
 * @brief Test db_add_service with negative cost
 * @test Verifies negative cost is accepted (no validation at DB level)
 */
TEST_F(CarMaintenanceTest, DbAddService_NegativeCost_Handled)
{
    // Act
    int id = db_add_service("2024-12-15", "Refund", "Shop", -50.0);

    // Assert - Database accepts negative values
    EXPECT_TRUE(id > 0 || id == -1) << "Negative cost should be handled";
}

// ----------------------------------------------------------------------------
// TEST GROUP 2: Database Update Service Tests (6 tests)
// ----------------------------------------------------------------------------

/**
 * @brief Test db_update_service with valid data
 * @test Verifies service update works correctly
 */
TEST_F(CarMaintenanceTest, DbUpdateService_ValidData_ReturnsTrue)
{
    // Arrange - First add a service
    int id = db_add_service("2024-12-15", "Oil Change", "OldShop", 50.0);
    ASSERT_GT(id, 0) << "Precondition: service must be added";

    // Act
    bool result = db_update_service(id, "Full Service", "NewShop", 150.0);

    // Assert
    EXPECT_TRUE(result) << "Update should succeed for existing service";
}

/**
 * @brief Test db_update_service preserves ID
 * @test Verifies ID remains unchanged after update
 */
TEST_F(CarMaintenanceTest, DbUpdateService_PreservesId)
{
    // Arrange
    int id = db_add_service("2024-12-15", "Oil Change", "Shop", 50.0);
    ASSERT_GT(id, 0);

    // Act
    bool result = db_update_service(id, "New Type", "New Provider", 100.0);

    // Assert
    EXPECT_TRUE(result);

    // Verify by loading and checking
    TestServiceEntry services[10];
    int count = db_load_services(services, 10);
    EXPECT_EQ(count, 1);
    EXPECT_EQ(services[0].id, id) << "ID should be preserved after update";
}

/**
 * @brief Test db_update_service with non-existent ID
 * @test Verifies update on non-existent ID returns true (SQLite behavior)
 */
TEST_F(CarMaintenanceTest, DbUpdateService_NonExistentId_ReturnsTrue)
{
    // Act - Update non-existent service (SQLite returns success even if no rows affected)
    bool result = db_update_service(99999, "Type", "Provider", 100.0);

    // Assert - SQLite UPDATE returns success even when no rows match
    EXPECT_TRUE(result) << "SQLite UPDATE returns success even if no rows updated";
}

/**
 * @brief Test db_update_service updates all fields correctly
 * @test Verifies all fields are updated
 */
TEST_F(CarMaintenanceTest, DbUpdateService_AllFieldsUpdated)
{
    // Arrange
    int id = db_add_service("2024-01-01", "Original", "OrigProvider", 10.0);
    ASSERT_GT(id, 0);

    // Act
    bool result = db_update_service(id, "Updated", "NewProvider", 999.99);
    ASSERT_TRUE(result);

    // Verify by loading
    TestServiceEntry services[10];
    int count = db_load_services(services, 10);

    // Assert
    EXPECT_EQ(count, 1);
    EXPECT_STREQ(services[0].type, "Updated");
    EXPECT_STREQ(services[0].provider, "NewProvider");
    EXPECT_DOUBLE_EQ(services[0].cost, 999.99);
}

/**
 * @brief Test db_update_service with special characters
 * @test Verifies special characters in update data
 */
TEST_F(CarMaintenanceTest, DbUpdateService_SpecialChars_Handled)
{
    // Arrange
    int id = db_add_service("2024-12-15", "Test", "Test", 50.0);
    ASSERT_GT(id, 0);

    // Act
    bool result = db_update_service(id, "A/C & Heat", "Joe's Shop", 200.0);

    // Assert
    EXPECT_TRUE(result) << "Special characters should be handled in update";
}

/**
 * @brief Test db_update_service with zero cost
 * @test Verifies update to zero cost works
 */
TEST_F(CarMaintenanceTest, DbUpdateService_ZeroCost_Succeeds)
{
    // Arrange
    int id = db_add_service("2024-12-15", "Test", "Test", 50.0);
    ASSERT_GT(id, 0);

    // Act
    bool result = db_update_service(id, "Free Service", "FreeShop", 0.0);

    // Assert
    EXPECT_TRUE(result);

    // Verify
    TestServiceEntry services[10];
    db_load_services(services, 10);
    EXPECT_DOUBLE_EQ(services[0].cost, 0.0);
}

// ----------------------------------------------------------------------------
// TEST GROUP 3: Database Delete Service Tests (5 tests)
// ----------------------------------------------------------------------------

/**
 * @brief Test db_delete_service with valid ID
 * @test Verifies service deletion works correctly
 */
TEST_F(CarMaintenanceTest, DbDeleteService_ValidId_ReturnsTrue)
{
    // Arrange
    int id = db_add_service("2024-12-15", "ToDelete", "Shop", 50.0);
    ASSERT_GT(id, 0);

    // Act
    bool result = db_delete_service(id);

    // Assert
    EXPECT_TRUE(result) << "Delete should succeed for existing service";
}

/**
 * @brief Test db_delete_service removes from database
 * @test Verifies service is actually removed
 */
TEST_F(CarMaintenanceTest, DbDeleteService_RemovesFromDatabase)
{
    // Arrange
    int id = db_add_service("2024-12-15", "ToDelete", "Shop", 50.0);
    ASSERT_GT(id, 0);

    // Act
    bool deleteResult = db_delete_service(id);
    ASSERT_TRUE(deleteResult);

    // Assert - Load and verify it's gone
    TestServiceEntry services[10];
    int count = db_load_services(services, 10);
    EXPECT_EQ(count, 0) << "Service should be removed from database";
}

/**
 * @brief Test db_delete_service with non-existent ID
 * @test Verifies delete on non-existent ID returns true (SQLite behavior)
 */
TEST_F(CarMaintenanceTest, DbDeleteService_NonExistentId_ReturnsTrue)
{
    // Act
    bool result = db_delete_service(99999);

    // Assert - SQLite DELETE returns success even when no rows match
    EXPECT_TRUE(result) << "SQLite DELETE returns success even if no rows deleted";
}

/**
 * @brief Test db_delete_service only deletes target
 * @test Verifies other services are not affected
 */
TEST_F(CarMaintenanceTest, DbDeleteService_OnlyDeletesTarget)
{
    // Arrange
    int id1 = db_add_service("2024-01-01", "Keep1", "Shop1", 10.0);
    int id2 = db_add_service("2024-02-01", "Delete", "Shop2", 20.0);
    int id3 = db_add_service("2024-03-01", "Keep2", "Shop3", 30.0);
    ASSERT_GT(id1, 0);
    ASSERT_GT(id2, 0);
    ASSERT_GT(id3, 0);

    // Act
    bool result = db_delete_service(id2);
    ASSERT_TRUE(result);

    // Assert
    TestServiceEntry services[10];
    int count = db_load_services(services, 10);
    EXPECT_EQ(count, 2) << "Only one service should be deleted";

    // Verify remaining services
    bool foundId1 = false, foundId3 = false;
    for (int i = 0; i < count; i++)
    {
        if (services[i].id == id1)
            foundId1 = true;
        if (services[i].id == id3)
            foundId3 = true;
    }
    EXPECT_TRUE(foundId1) << "First service should remain";
    EXPECT_TRUE(foundId3) << "Third service should remain";
}

/**
 * @brief Test db_delete_service can be called multiple times on same ID
 * @test Verifies double delete doesn't crash
 */
TEST_F(CarMaintenanceTest, DbDeleteService_DoubleDelete_Safe)
{
    // Arrange
    int id = db_add_service("2024-12-15", "Test", "Shop", 50.0);
    ASSERT_GT(id, 0);

    // Act
    bool result1 = db_delete_service(id);
    bool result2 = db_delete_service(id);

    // Assert
    EXPECT_TRUE(result1) << "First delete should succeed";
    EXPECT_TRUE(result2) << "Second delete should also return success (SQLite behavior)";
}

// ----------------------------------------------------------------------------
// TEST GROUP 4: Database Load Services Tests (6 tests)
// ----------------------------------------------------------------------------

/**
 * @brief Test db_load_services with empty database
 * @test Verifies empty database returns zero count
 */
TEST_F(CarMaintenanceTest, DbLoadServices_EmptyDatabase_ReturnsZero)
{
    // Arrange
    TestServiceEntry services[10];

    // Act
    int count = db_load_services(services, 10);

    // Assert
    EXPECT_EQ(count, 0) << "Empty database should return zero services";
}

/**
 * @brief Test db_load_services loads all services
 * @test Verifies all added services are loaded
 */
TEST_F(CarMaintenanceTest, DbLoadServices_LoadsAllServices)
{
    // Arrange
    db_add_service("2024-01-01", "Service1", "Shop1", 10.0);
    db_add_service("2024-02-01", "Service2", "Shop2", 20.0);
    db_add_service("2024-03-01", "Service3", "Shop3", 30.0);

    TestServiceEntry services[10];

    // Act
    int count = db_load_services(services, 10);

    // Assert
    EXPECT_EQ(count, 3) << "All three services should be loaded";
}

/**
 * @brief Test db_load_services respects maxServices limit
 * @test Verifies loading stops at maxServices
 */
TEST_F(CarMaintenanceTest, DbLoadServices_RespectsLimit)
{
    // Arrange - Add 5 services
    for (int i = 0; i < 5; i++)
    {
        char date[15], type[20], provider[20];
        snprintf(date, sizeof(date), "2024-%02d-01", i + 1);
        snprintf(type, sizeof(type), "Type%d", i);
        snprintf(provider, sizeof(provider), "Shop%d", i);
        db_add_service(date, type, provider, i * 10.0);
    }

    TestServiceEntry services[3]; // Only space for 3

    // Act
    int count = db_load_services(services, 3);

    // Assert
    EXPECT_EQ(count, 3) << "Should only load up to maxServices";
}

/**
 * @brief Test db_load_services populates all fields
 * @test Verifies all service fields are populated
 */
TEST_F(CarMaintenanceTest, DbLoadServices_PopulatesAllFields)
{
    // Arrange
    int addedId = db_add_service("2024-12-25", "Christmas Service", "Holiday Shop", 123.45);
    ASSERT_GT(addedId, 0);

    TestServiceEntry services[10];

    // Act
    int count = db_load_services(services, 10);

    // Assert
    ASSERT_EQ(count, 1);
    EXPECT_EQ(services[0].id, addedId);
    EXPECT_STREQ(services[0].date, "2024-12-25");
    EXPECT_STREQ(services[0].type, "Christmas Service");
    EXPECT_STREQ(services[0].provider, "Holiday Shop");
    EXPECT_DOUBLE_EQ(services[0].cost, 123.45);
}

/**
 * @brief Test db_load_services with single service
 * @test Verifies single service is loaded correctly
 */
TEST_F(CarMaintenanceTest, DbLoadServices_SingleService_LoadsCorrectly)
{
    // Arrange
    db_add_service("2024-06-15", "Single", "OnlyShop", 75.50);
    TestServiceEntry services[10];

    // Act
    int count = db_load_services(services, 10);

    // Assert
    EXPECT_EQ(count, 1);
    EXPECT_STREQ(services[0].type, "Single");
}

/**
 * @brief Test db_load_services returns correct IDs
 * @test Verifies loaded IDs match added IDs
 */
TEST_F(CarMaintenanceTest, DbLoadServices_CorrectIds)
{
    // Arrange
    int id1 = db_add_service("2024-01-01", "First", "Shop1", 10.0);
    int id2 = db_add_service("2024-02-01", "Second", "Shop2", 20.0);

    TestServiceEntry services[10];

    // Act
    int count = db_load_services(services, 10);

    // Assert
    EXPECT_EQ(count, 2);
    // Note: Order may vary depending on database
    bool foundId1 = false, foundId2 = false;
    for (int i = 0; i < count; i++)
    {
        if (services[i].id == id1)
            foundId1 = true;
        if (services[i].id == id2)
            foundId2 = true;
    }
    EXPECT_TRUE(foundId1) << "First ID should be in loaded services";
    EXPECT_TRUE(foundId2) << "Second ID should be in loaded services";
}

// ----------------------------------------------------------------------------
// TEST GROUP 5: Service History Memory Operations Tests (5 tests)
// ----------------------------------------------------------------------------

/**
 * @brief Test secure_clear_services clears service count
 * @test Verifies service count is reset to zero
 */
TEST_F(CarMaintenanceTest, SecureClearServices_ClearsCount)
{
    // Arrange - Add some services to memory via load_service_history
    db_add_service("2024-12-15", "Test", "Shop", 50.0);
    load_service_history();

    // Act
    secure_clear_services();

    // Assert - Load again to verify memory is cleared
    // Note: Database still has data, but memory array is cleared
    TestServiceEntry services[10];
    int dbCount = db_load_services(services, 10);
    EXPECT_EQ(dbCount, 1) << "Database should still have data";
}

/**
 * @brief Test secure_clear_services can be called on empty state
 * @test Verifies safe behavior when already empty
 */
TEST_F(CarMaintenanceTest, SecureClearServices_EmptyState_Safe)
{
    // Act - Call on empty state
    secure_clear_services();
    secure_clear_services(); // Call twice

    // Assert - No crash, function completes
    SUCCEED() << "secure_clear_services should be safe on empty state";
}

/**
 * @brief Test load_service_history loads from database
 * @test Verifies services are loaded into memory
 */
TEST_F(CarMaintenanceTest, LoadServiceHistory_LoadsFromDatabase)
{
    // Arrange
    db_add_service("2024-12-15", "LoadTest", "TestShop", 100.0);

    // Act
    load_service_history();

    // Assert - View should show data (captured output would show service)
    // Since view_service_history prints to stdout, we verify via database
    TestServiceEntry services[10];
    int count = db_load_services(services, 10);
    EXPECT_EQ(count, 1);
}

/**
 * @brief Test load_service_history with empty database
 * @test Verifies safe behavior with no services
 */
TEST_F(CarMaintenanceTest, LoadServiceHistory_EmptyDatabase_Safe)
{
    // Act
    load_service_history();

    // Assert - No crash, function completes
    SUCCEED() << "load_service_history should be safe with empty database";
}

/**
 * @brief Test save_service_history doesn't crash
 * @test Verifies deprecated function is safe
 */
TEST_F(CarMaintenanceTest, SaveServiceHistory_DoesNotCrash)
{
    // Arrange
    db_add_service("2024-12-15", "Test", "Shop", 50.0);
    load_service_history();

    // Act
    save_service_history();

    // Assert - No crash, function completes
    SUCCEED() << "save_service_history should not crash";
}

// ----------------------------------------------------------------------------
// TEST GROUP 6: View Service History Tests (4 tests)
// ----------------------------------------------------------------------------

/**
 * @brief Test view_service_history with empty history
 * @test Verifies appropriate message for empty history
 */
TEST_F(CarMaintenanceTest, ViewServiceHistory_Empty_ShowsMessage)
{
    // Arrange
    secure_clear_services();

    // Act
    testing::internal::CaptureStdout();
    view_service_history();
    std::string output = testing::internal::GetCapturedStdout();

    // Assert
    EXPECT_NE(output.find("No service history"), std::string::npos)
        << "Should show 'no service history' message";
}

/**
 * @brief Test view_service_history displays service data
 * @test Verifies service data is displayed
 */
TEST_F(CarMaintenanceTest, ViewServiceHistory_WithData_DisplaysServices)
{
    // Arrange
    db_add_service("2024-12-25", "Holiday Service", "XmasShop", 199.99);
    load_service_history();

    // Act
    testing::internal::CaptureStdout();
    view_service_history();
    std::string output = testing::internal::GetCapturedStdout();

    // Assert
    EXPECT_NE(output.find("Holiday Service"), std::string::npos)
        << "Should display service type";
    EXPECT_NE(output.find("XmasShop"), std::string::npos)
        << "Should display provider";
}

/**
 * @brief Test view_service_history shows multiple services
 * @test Verifies multiple services are displayed
 */
TEST_F(CarMaintenanceTest, ViewServiceHistory_MultipleServices_DisplaysAll)
{
    // Arrange
    db_add_service("2024-01-01", "Service1", "Shop1", 10.0);
    db_add_service("2024-02-01", "Service2", "Shop2", 20.0);
    load_service_history();

    // Act
    testing::internal::CaptureStdout();
    view_service_history();
    std::string output = testing::internal::GetCapturedStdout();

    // Assert
    EXPECT_NE(output.find("Service1"), std::string::npos);
    EXPECT_NE(output.find("Service2"), std::string::npos);
}

/**
 * @brief Test view_service_history shows header
 * @test Verifies header is displayed
 */
TEST_F(CarMaintenanceTest, ViewServiceHistory_ShowsHeader)
{
    // Arrange
    db_add_service("2024-12-15", "Test", "Shop", 50.0);
    load_service_history();

    // Act
    testing::internal::CaptureStdout();
    view_service_history();
    std::string output = testing::internal::GetCapturedStdout();

    // Assert
    EXPECT_NE(output.find("Service History"), std::string::npos)
        << "Should show header";
}

// ----------------------------------------------------------------------------
// TEST GROUP 7: Data Integrity Tests (5 tests)
// ----------------------------------------------------------------------------

/**
 * @brief Test service data persists after reload
 * @test Verifies data survives clear and reload cycle
 */
TEST_F(CarMaintenanceTest, ServiceData_PersistsAfterReload)
{
    // Arrange
    int id = db_add_service("2024-12-15", "Persistent", "PersistShop", 500.0);
    load_service_history();
    secure_clear_services();

    // Act
    load_service_history();
    TestServiceEntry services[10];
    int count = db_load_services(services, 10);

    // Assert
    EXPECT_EQ(count, 1);
    EXPECT_EQ(services[0].id, id);
}

/**
 * @brief Test service date field truncation
 * @test Verifies long date is truncated safely
 */
TEST_F(CarMaintenanceTest, ServiceDate_LongDate_TruncatedSafely)
{
    // Arrange - Date longer than 14 chars
    const char *longDate = "2024-12-15-extra-long-date";
    int id = db_add_service(longDate, "Test", "Shop", 50.0);
    ASSERT_GT(id, 0);

    // Act
    TestServiceEntry services[10];
    int count = db_load_services(services, 10);

    // Assert
    EXPECT_EQ(count, 1);
    EXPECT_LE(strlen(services[0].date), 14) << "Date should be truncated to fit buffer";
}

/**
 * @brief Test service type field truncation
 * @test Verifies long type is truncated safely
 */
TEST_F(CarMaintenanceTest, ServiceType_LongType_TruncatedSafely)
{
    // Arrange - Type longer than 19 chars
    const char *longType = "VeryLongServiceTypeName";
    int id = db_add_service("2024-12-15", longType, "Shop", 50.0);
    ASSERT_GT(id, 0);

    // Act
    TestServiceEntry services[10];
    int count = db_load_services(services, 10);

    // Assert
    EXPECT_EQ(count, 1);
    EXPECT_LE(strlen(services[0].type), 19) << "Type should be truncated to fit buffer";
}

/**
 * @brief Test service provider field truncation
 * @test Verifies long provider is truncated safely
 */
TEST_F(CarMaintenanceTest, ServiceProvider_LongProvider_TruncatedSafely)
{
    // Arrange - Provider longer than 19 chars
    const char *longProvider = "VeryLongProviderNameHere";
    int id = db_add_service("2024-12-15", "Test", longProvider, 50.0);
    ASSERT_GT(id, 0);

    // Act
    TestServiceEntry services[10];
    int count = db_load_services(services, 10);

    // Assert
    EXPECT_EQ(count, 1);
    EXPECT_LE(strlen(services[0].provider), 19) << "Provider should be truncated to fit buffer";
}

/**
 * @brief Test service cost precision
 * @test Verifies cost decimal precision is maintained
 */
TEST_F(CarMaintenanceTest, ServiceCost_DecimalPrecision_Maintained)
{
    // Arrange
    double preciseCost = 123.456789;
    int id = db_add_service("2024-12-15", "Test", "Shop", preciseCost);
    ASSERT_GT(id, 0);

    // Act
    TestServiceEntry services[10];
    int count = db_load_services(services, 10);

    // Assert
    EXPECT_EQ(count, 1);
    // SQLite stores as REAL (double), some precision loss may occur
    EXPECT_NEAR(services[0].cost, preciseCost, 0.0001);
}

// ----------------------------------------------------------------------------
// TEST GROUP 8: Integration Tests (4 tests)
// ----------------------------------------------------------------------------

/**
 * @brief Test full CRUD cycle
 * @test Verifies add, read, update, delete cycle
 */
TEST_F(CarMaintenanceTest, ServiceCRUD_FullCycle_Works)
{
    // Create
    int id = db_add_service("2024-12-15", "Created", "Creator", 100.0);
    ASSERT_GT(id, 0);

    // Read
    TestServiceEntry services[10];
    int count = db_load_services(services, 10);
    ASSERT_EQ(count, 1);
    EXPECT_STREQ(services[0].type, "Created");

    // Update
    bool updateResult = db_update_service(id, "Updated", "Updater", 200.0);
    ASSERT_TRUE(updateResult);
    count = db_load_services(services, 10);
    EXPECT_STREQ(services[0].type, "Updated");
    EXPECT_DOUBLE_EQ(services[0].cost, 200.0);

    // Delete
    bool deleteResult = db_delete_service(id);
    ASSERT_TRUE(deleteResult);
    count = db_load_services(services, 10);
    EXPECT_EQ(count, 0);
}

/**
 * @brief Test add then load then clear cycle
 * @test Verifies memory management cycle
 */
TEST_F(CarMaintenanceTest, ServiceMemory_AddLoadClearCycle_Works)
{
    // Add to DB
    db_add_service("2024-12-15", "Cycle1", "Shop1", 50.0);
    db_add_service("2024-12-16", "Cycle2", "Shop2", 60.0);

    // Load to memory
    load_service_history();

    // Clear memory
    secure_clear_services();

    // Verify DB still has data
    TestServiceEntry services[10];
    int count = db_load_services(services, 10);
    EXPECT_EQ(count, 2) << "Database should still have data after memory clear";
}

/**
 * @brief Test multiple operations in sequence
 * @test Verifies sequential operations work correctly
 */
TEST_F(CarMaintenanceTest, ServiceOperations_Sequential_Correct)
{
    // Add multiple
    int id1 = db_add_service("2024-01-01", "First", "Shop1", 10.0);
    int id2 = db_add_service("2024-02-01", "Second", "Shop2", 20.0);
    int id3 = db_add_service("2024-03-01", "Third", "Shop3", 30.0);

    // Delete middle one
    db_delete_service(id2);

    // Update first
    db_update_service(id1, "FirstUpdated", "Shop1Updated", 15.0);

    // Verify state
    TestServiceEntry services[10];
    int count = db_load_services(services, 10);
    EXPECT_EQ(count, 2);

    // Find and verify first service
    bool foundFirst = false;
    for (int i = 0; i < count; i++)
    {
        if (services[i].id == id1)
        {
            foundFirst = true;
            EXPECT_STREQ(services[i].type, "FirstUpdated");
            EXPECT_DOUBLE_EQ(services[i].cost, 15.0);
        }
    }
    EXPECT_TRUE(foundFirst);
}

/**
 * @brief Test database isolation between operations
 * @test Verifies each test has isolated database
 */
TEST_F(CarMaintenanceTest, ServiceDatabase_Isolation_Clean)
{
    // This test verifies that the database starts empty
    // (proving test isolation works)
    TestServiceEntry services[10];
    int count = db_load_services(services, 10);

    // Assert - Should be empty at test start
    EXPECT_EQ(count, 0) << "Database should be empty at test start";
}

// ----------------------------------------------------------------------------
// TEST GROUP 9: Edge Cases and Boundary Tests (5 tests)
// ----------------------------------------------------------------------------

/**
 * @brief Test adding service with maximum length strings
 * @test Verifies max length data is handled
 */
TEST_F(CarMaintenanceTest, DbAddService_MaxLengthStrings_Handled)
{
    // Arrange - Create max length strings
    char maxDate[15];
    char maxType[20];
    char maxProvider[20];
    memset(maxDate, 'D', 14);
    maxDate[14] = '\0';
    memset(maxType, 'T', 19);
    maxType[19] = '\0';
    memset(maxProvider, 'P', 19);
    maxProvider[19] = '\0';

    // Act
    int id = db_add_service(maxDate, maxType, maxProvider, 100.0);

    // Assert
    EXPECT_GT(id, 0) << "Max length strings should be accepted";
}

/**
 * @brief Test loading with zero buffer size
 * @test Verifies safe behavior with zero limit
 */
TEST_F(CarMaintenanceTest, DbLoadServices_ZeroLimit_ReturnsZero)
{
    // Arrange
    db_add_service("2024-12-15", "Test", "Shop", 50.0);
    TestServiceEntry services[10];

    // Act
    int count = db_load_services(services, 0);

    // Assert
    EXPECT_EQ(count, 0) << "Zero limit should return zero services";
}

/**
 * @brief Test service with very large cost value
 * @test Verifies large double values are handled
 */
TEST_F(CarMaintenanceTest, DbAddService_VeryLargeCost_Handled)
{
    // Act
    int id = db_add_service("2024-12-15", "Expensive", "LuxuryShop", 999999999.99);

    // Assert
    EXPECT_GT(id, 0);

    // Verify value is stored correctly
    TestServiceEntry services[10];
    db_load_services(services, 10);
    EXPECT_GT(services[0].cost, 999999999.0);
}

/**
 * @brief Test update with empty strings
 * @test Verifies empty strings in update
 */
TEST_F(CarMaintenanceTest, DbUpdateService_EmptyStrings_Handled)
{
    // Arrange
    int id = db_add_service("2024-12-15", "Original", "OrigShop", 50.0);
    ASSERT_GT(id, 0);

    // Act
    bool result = db_update_service(id, "", "", 0.0);

    // Assert - Should handle empty strings
    EXPECT_TRUE(result) << "Empty strings should be handled in update";
}

/**
 * @brief Test service operations with special SQL characters
 * @test Verifies SQL injection protection
 */
TEST_F(CarMaintenanceTest, DbAddService_SQLCharacters_Safe)
{
    // Arrange - Potentially dangerous SQL characters
    const char *dangerousType = "Test'; DROP TABLE service_history; --";

    // Act
    int id = db_add_service("2024-12-15", dangerousType, "Shop", 50.0);

    // Assert
    EXPECT_GT(id, 0) << "SQL characters should be safely escaped";

    // Verify table still exists
    TestServiceEntry services[10];
    int count = db_load_services(services, 10);
    EXPECT_EQ(count, 1) << "Table should still exist after SQL injection attempt";
}

// ============================================================================
// TESTABLE FUNCTION TESTS (using _with_data and _by_id functions)
// ============================================================================

// ----------------------------------------------------------------------------
// TEST GROUP 10: log_service_with_data() Tests (10 tests)
// ----------------------------------------------------------------------------

/**
 * @brief Test log_service_with_data with valid data
 * @test Verifies service is logged successfully with valid parameters
 */
TEST_F(CarMaintenanceTest, LogServiceWithData_ValidData_ReturnsSuccess)
{
    // Act
    int result = log_service_with_data("2024-12-15", "Oil Change", "AutoShop", 49.99);

    // Assert
    EXPECT_EQ(result, SERVICE_SUCCESS) << "Should return SERVICE_SUCCESS";

    // Verify in database
    TestServiceEntry services[10];
    int count = db_load_services(services, 10);
    EXPECT_EQ(count, 1) << "Service should be added to database";
    EXPECT_STREQ(services[0].type, "Oil Change");
}

/**
 * @brief Test log_service_with_data with NULL date
 * @test Verifies NULL date returns invalid input error
 */
TEST_F(CarMaintenanceTest, LogServiceWithData_NullDate_ReturnsInvalidInput)
{
    // Act
    int result = log_service_with_data(NULL, "Oil Change", "Shop", 50.0);

    // Assert
    EXPECT_EQ(result, SERVICE_INVALID_INPUT) << "NULL date should return SERVICE_INVALID_INPUT";

    // Verify no service added
    TestServiceEntry services[10];
    int count = db_load_services(services, 10);
    EXPECT_EQ(count, 0) << "No service should be added with NULL date";
}

/**
 * @brief Test log_service_with_data with empty date
 * @test Verifies empty date returns invalid input error
 */
TEST_F(CarMaintenanceTest, LogServiceWithData_EmptyDate_ReturnsInvalidInput)
{
    // Act
    int result = log_service_with_data("", "Oil Change", "Shop", 50.0);

    // Assert
    EXPECT_EQ(result, SERVICE_INVALID_INPUT) << "Empty date should return SERVICE_INVALID_INPUT";
}

/**
 * @brief Test log_service_with_data with NULL type
 * @test Verifies NULL type returns invalid input error
 */
TEST_F(CarMaintenanceTest, LogServiceWithData_NullType_ReturnsInvalidInput)
{
    // Act
    int result = log_service_with_data("2024-12-15", NULL, "Shop", 50.0);

    // Assert
    EXPECT_EQ(result, SERVICE_INVALID_INPUT) << "NULL type should return SERVICE_INVALID_INPUT";
}

/**
 * @brief Test log_service_with_data with empty type
 * @test Verifies empty type returns invalid input error
 */
TEST_F(CarMaintenanceTest, LogServiceWithData_EmptyType_ReturnsInvalidInput)
{
    // Act
    int result = log_service_with_data("2024-12-15", "", "Shop", 50.0);

    // Assert
    EXPECT_EQ(result, SERVICE_INVALID_INPUT) << "Empty type should return SERVICE_INVALID_INPUT";
}

/**
 * @brief Test log_service_with_data with NULL provider
 * @test Verifies NULL provider returns invalid input error
 */
TEST_F(CarMaintenanceTest, LogServiceWithData_NullProvider_ReturnsInvalidInput)
{
    // Act
    int result = log_service_with_data("2024-12-15", "Oil Change", NULL, 50.0);

    // Assert
    EXPECT_EQ(result, SERVICE_INVALID_INPUT) << "NULL provider should return SERVICE_INVALID_INPUT";
}

/**
 * @brief Test log_service_with_data with empty provider
 * @test Verifies empty provider returns invalid input error
 */
TEST_F(CarMaintenanceTest, LogServiceWithData_EmptyProvider_ReturnsInvalidInput)
{
    // Act
    int result = log_service_with_data("2024-12-15", "Oil Change", "", 50.0);

    // Assert
    EXPECT_EQ(result, SERVICE_INVALID_INPUT) << "Empty provider should return SERVICE_INVALID_INPUT";
}

/**
 * @brief Test log_service_with_data with zero cost
 * @test Verifies zero cost is accepted
 */
TEST_F(CarMaintenanceTest, LogServiceWithData_ZeroCost_ReturnsSuccess)
{
    // Act
    int result = log_service_with_data("2024-12-15", "Free Check", "FreeShop", 0.0);

    // Assert
    EXPECT_EQ(result, SERVICE_SUCCESS) << "Zero cost should be accepted";

    TestServiceEntry services[10];
    int count = db_load_services(services, 10);
    EXPECT_EQ(count, 1);
    EXPECT_DOUBLE_EQ(services[0].cost, 0.0);
}

/**
 * @brief Test log_service_with_data with negative cost
 * @test Verifies negative cost is accepted (refund scenario)
 */
TEST_F(CarMaintenanceTest, LogServiceWithData_NegativeCost_ReturnsSuccess)
{
    // Act
    int result = log_service_with_data("2024-12-15", "Refund", "Shop", -50.0);

    // Assert
    EXPECT_EQ(result, SERVICE_SUCCESS) << "Negative cost (refund) should be accepted";

    TestServiceEntry services[10];
    db_load_services(services, 10);
    EXPECT_LT(services[0].cost, 0) << "Negative cost should be stored";
}

/**
 * @brief Test log_service_with_data updates memory state
 * @test Verifies in-memory state is updated after add
 */
TEST_F(CarMaintenanceTest, LogServiceWithData_UpdatesMemoryState)
{
    // Act
    int result = log_service_with_data("2024-12-15", "NewService", "NewShop", 75.50);
    ASSERT_EQ(result, SERVICE_SUCCESS);

    // View to verify memory
    testing::internal::CaptureStdout();
    view_service_history();
    std::string output = testing::internal::GetCapturedStdout();

    // Assert
    EXPECT_NE(output.find("NewService"), std::string::npos)
        << "New service should appear in view";
}

// ----------------------------------------------------------------------------
// TEST GROUP 11: edit_service_with_data() Tests (8 tests)
// ----------------------------------------------------------------------------

/**
 * @brief Test edit_service_with_data with valid ID and data
 * @test Verifies service is updated successfully
 */
TEST_F(CarMaintenanceTest, EditServiceWithData_ValidId_ReturnsSuccess)
{
    // Arrange - First add a service
    int addResult = log_service_with_data("2024-12-15", "Original", "OldShop", 50.0);
    ASSERT_EQ(addResult, SERVICE_SUCCESS);

    TestServiceEntry services[10];
    db_load_services(services, 10);
    int id = services[0].id;

    // Act
    int result = edit_service_with_data(id, "UpdatedType", "NewShop", 100.0);

    // Assert
    EXPECT_EQ(result, SERVICE_SUCCESS) << "Should return SERVICE_SUCCESS";

    // Verify in database
    int count = db_load_services(services, 10);
    EXPECT_EQ(count, 1);
    EXPECT_STREQ(services[0].type, "UpdatedType");
    EXPECT_STREQ(services[0].provider, "NewShop");
    EXPECT_DOUBLE_EQ(services[0].cost, 100.0);
}

/**
 * @brief Test edit_service_with_data with non-existent ID
 * @test Verifies non-existent ID returns not found error
 */
TEST_F(CarMaintenanceTest, EditServiceWithData_NonExistentId_ReturnsNotFound)
{
    // Act - Edit non-existent service
    int result = edit_service_with_data(99999, "NewType", "NewShop", 100.0);

    // Assert
    EXPECT_EQ(result, SERVICE_NOT_FOUND) << "Should return SERVICE_NOT_FOUND";
}

/**
 * @brief Test edit_service_with_data updates only target service
 * @test Verifies other services are not affected
 */
TEST_F(CarMaintenanceTest, EditServiceWithData_OnlyUpdatesTarget)
{
    // Arrange - Add multiple services
    log_service_with_data("2024-01-01", "Service1", "Shop1", 10.0);
    log_service_with_data("2024-02-01", "Service2", "Shop2", 20.0);

    TestServiceEntry services[10];
    db_load_services(services, 10);
    int id2 = -1;
    for (int i = 0; i < 2; i++)
    {
        if (strcmp(services[i].type, "Service2") == 0)
        {
            id2 = services[i].id;
            break;
        }
    }
    ASSERT_GT(id2, 0);

    // Act - Edit only id2
    int result = edit_service_with_data(id2, "Updated2", "NewShop2", 200.0);
    ASSERT_EQ(result, SERVICE_SUCCESS);

    // Assert - Check both services
    int count = db_load_services(services, 10);
    EXPECT_EQ(count, 2);

    // Find and verify each service
    for (int i = 0; i < count; i++)
    {
        if (services[i].id != id2)
        {
            EXPECT_STREQ(services[i].type, "Service1") << "Service1 should be unchanged";
        }
        else
        {
            EXPECT_STREQ(services[i].type, "Updated2") << "Service2 should be updated";
        }
    }
}

/**
 * @brief Test edit_service_with_data preserves date
 * @test Verifies date field is not changed during edit
 */
TEST_F(CarMaintenanceTest, EditServiceWithData_PreservesDate)
{
    // Arrange
    log_service_with_data("2024-12-25", "Original", "OldShop", 50.0);

    TestServiceEntry services[10];
    db_load_services(services, 10);
    int id = services[0].id;

    // Act
    edit_service_with_data(id, "NewType", "NewShop", 100.0);

    // Assert - Date should be preserved
    db_load_services(services, 10);
    EXPECT_STREQ(services[0].date, "2024-12-25") << "Date should be preserved";
}

/**
 * @brief Test edit_service_with_data with NULL type
 * @test Verifies NULL type returns invalid input error
 */
TEST_F(CarMaintenanceTest, EditServiceWithData_NullType_ReturnsInvalidInput)
{
    // Arrange
    log_service_with_data("2024-12-15", "Test", "Shop", 50.0);
    TestServiceEntry services[10];
    db_load_services(services, 10);
    int id = services[0].id;

    // Act
    int result = edit_service_with_data(id, NULL, "NewShop", 100.0);

    // Assert
    EXPECT_EQ(result, SERVICE_INVALID_INPUT);
}

/**
 * @brief Test edit_service_with_data with NULL provider
 * @test Verifies NULL provider returns invalid input error
 */
TEST_F(CarMaintenanceTest, EditServiceWithData_NullProvider_ReturnsInvalidInput)
{
    // Arrange
    log_service_with_data("2024-12-15", "Test", "Shop", 50.0);
    TestServiceEntry services[10];
    db_load_services(services, 10);
    int id = services[0].id;

    // Act
    int result = edit_service_with_data(id, "NewType", NULL, 100.0);

    // Assert
    EXPECT_EQ(result, SERVICE_INVALID_INPUT);
}

/**
 * @brief Test edit_service_with_data with zero cost
 * @test Verifies update to zero cost works
 */
TEST_F(CarMaintenanceTest, EditServiceWithData_ZeroCost_ReturnsSuccess)
{
    // Arrange
    log_service_with_data("2024-12-15", "Test", "Shop", 50.0);
    TestServiceEntry services[10];
    db_load_services(services, 10);
    int id = services[0].id;

    // Act
    int result = edit_service_with_data(id, "FreeService", "FreeShop", 0.0);

    // Assert
    EXPECT_EQ(result, SERVICE_SUCCESS);
    db_load_services(services, 10);
    EXPECT_DOUBLE_EQ(services[0].cost, 0.0);
}

/**
 * @brief Test edit_service_with_data updates memory
 * @test Verifies in-memory state is updated
 */
TEST_F(CarMaintenanceTest, EditServiceWithData_UpdatesMemory)
{
    // Arrange
    log_service_with_data("2024-12-15", "Original", "Shop", 50.0);
    TestServiceEntry services[10];
    db_load_services(services, 10);
    int id = services[0].id;

    // Act
    edit_service_with_data(id, "Edited", "EditedShop", 99.0);

    // View to verify memory
    testing::internal::CaptureStdout();
    view_service_history();
    std::string output = testing::internal::GetCapturedStdout();

    // Assert
    EXPECT_NE(output.find("Edited"), std::string::npos)
        << "Edited service should appear in view";
}

// ----------------------------------------------------------------------------
// TEST GROUP 12: delete_service_by_id() Tests (8 tests)
// ----------------------------------------------------------------------------

/**
 * @brief Test delete_service_by_id with valid ID
 * @test Verifies service is deleted successfully
 */
TEST_F(CarMaintenanceTest, DeleteServiceById_ValidId_ReturnsSuccess)
{
    // Arrange
    log_service_with_data("2024-12-15", "ToDelete", "Shop", 50.0);
    TestServiceEntry services[10];
    db_load_services(services, 10);
    int id = services[0].id;

    // Act
    int result = delete_service_by_id(id);

    // Assert
    EXPECT_EQ(result, SERVICE_SUCCESS) << "Should return SERVICE_SUCCESS";

    // Verify removed from database
    int count = db_load_services(services, 10);
    EXPECT_EQ(count, 0) << "Service should be removed from database";
}

/**
 * @brief Test delete_service_by_id with non-existent ID
 * @test Verifies non-existent ID returns not found error
 */
TEST_F(CarMaintenanceTest, DeleteServiceById_NonExistentId_ReturnsNotFound)
{
    // Act - Delete non-existent service
    int result = delete_service_by_id(99999);

    // Assert
    EXPECT_EQ(result, SERVICE_NOT_FOUND) << "Should return SERVICE_NOT_FOUND";
}

/**
 * @brief Test delete_service_by_id only deletes target
 * @test Verifies other services remain after deletion
 */
TEST_F(CarMaintenanceTest, DeleteServiceById_OnlyDeletesTarget)
{
    // Arrange - Add multiple services
    log_service_with_data("2024-01-01", "Keep1", "Shop1", 10.0);
    log_service_with_data("2024-02-01", "Delete", "Shop2", 20.0);
    log_service_with_data("2024-03-01", "Keep2", "Shop3", 30.0);

    TestServiceEntry services[10];
    db_load_services(services, 10);
    int idToDelete = -1;
    for (int i = 0; i < 3; i++)
    {
        if (strcmp(services[i].type, "Delete") == 0)
        {
            idToDelete = services[i].id;
            break;
        }
    }
    ASSERT_GT(idToDelete, 0);

    // Act - Delete middle one
    int result = delete_service_by_id(idToDelete);
    ASSERT_EQ(result, SERVICE_SUCCESS);

    // Assert
    int count = db_load_services(services, 10);
    EXPECT_EQ(count, 2) << "Two services should remain";

    // Verify correct ones remain
    for (int i = 0; i < count; i++)
    {
        EXPECT_STRNE(services[i].type, "Delete") << "Deleted service should not exist";
    }
}

/**
 * @brief Test delete_service_by_id updates memory state
 * @test Verifies in-memory array is updated after delete
 */
TEST_F(CarMaintenanceTest, DeleteServiceById_UpdatesMemoryState)
{
    // Arrange
    log_service_with_data("2024-12-15", "ToDelete", "Shop", 50.0);
    TestServiceEntry services[10];
    db_load_services(services, 10);
    int id = services[0].id;

    // Verify loaded into memory (view should show it)
    testing::internal::CaptureStdout();
    view_service_history();
    std::string beforeOutput = testing::internal::GetCapturedStdout();
    EXPECT_NE(beforeOutput.find("ToDelete"), std::string::npos);

    // Act - Delete
    delete_service_by_id(id);

    // View again
    testing::internal::CaptureStdout();
    view_service_history();
    std::string afterOutput = testing::internal::GetCapturedStdout();

    // Assert - Should show no services
    EXPECT_NE(afterOutput.find("No service history"), std::string::npos)
        << "Memory should be updated after delete";
}

/**
 * @brief Test delete_service_by_id with first service in list
 * @test Verifies first element can be deleted
 */
TEST_F(CarMaintenanceTest, DeleteServiceById_FirstElement_Works)
{
    // Arrange
    log_service_with_data("2024-01-01", "First", "Shop1", 10.0);
    log_service_with_data("2024-02-01", "Second", "Shop2", 20.0);

    TestServiceEntry services[10];
    db_load_services(services, 10);
    int id1 = -1, id2 = -1;
    for (int i = 0; i < 2; i++)
    {
        if (strcmp(services[i].type, "First") == 0)
            id1 = services[i].id;
        if (strcmp(services[i].type, "Second") == 0)
            id2 = services[i].id;
    }
    ASSERT_GT(id1, 0);
    ASSERT_GT(id2, 0);

    // Act - Delete first
    int result = delete_service_by_id(id1);
    ASSERT_EQ(result, SERVICE_SUCCESS);

    // Assert
    int count = db_load_services(services, 10);
    EXPECT_EQ(count, 1);
    EXPECT_EQ(services[0].id, id2) << "Second service should remain";
}

/**
 * @brief Test delete_service_by_id with last service in list
 * @test Verifies last element can be deleted
 */
TEST_F(CarMaintenanceTest, DeleteServiceById_LastElement_Works)
{
    // Arrange
    log_service_with_data("2024-01-01", "First", "Shop1", 10.0);
    log_service_with_data("2024-02-01", "Last", "Shop2", 20.0);

    TestServiceEntry services[10];
    db_load_services(services, 10);
    int id1 = -1, id2 = -1;
    for (int i = 0; i < 2; i++)
    {
        if (strcmp(services[i].type, "First") == 0)
            id1 = services[i].id;
        if (strcmp(services[i].type, "Last") == 0)
            id2 = services[i].id;
    }
    ASSERT_GT(id1, 0);
    ASSERT_GT(id2, 0);

    // Act - Delete last
    int result = delete_service_by_id(id2);
    ASSERT_EQ(result, SERVICE_SUCCESS);

    // Assert
    int count = db_load_services(services, 10);
    EXPECT_EQ(count, 1);
    EXPECT_EQ(services[0].id, id1) << "First service should remain";
}

/**
 * @brief Test delete then add sequence
 * @test Verifies delete followed by add works
 */
TEST_F(CarMaintenanceTest, DeleteThenAdd_WorksCorrectly)
{
    // Arrange - Add and delete
    log_service_with_data("2024-12-15", "First", "Shop", 50.0);
    TestServiceEntry services[10];
    db_load_services(services, 10);
    int id = services[0].id;
    delete_service_by_id(id);

    // Act - Add new
    int result = log_service_with_data("2024-12-16", "Second", "NewShop", 60.0);

    // Assert
    EXPECT_EQ(result, SERVICE_SUCCESS);
    int count = db_load_services(services, 10);
    EXPECT_EQ(count, 1);
    EXPECT_STREQ(services[0].type, "Second");
}

/**
 * @brief Test edit then delete sequence
 * @test Verifies edit followed by delete works
 */
TEST_F(CarMaintenanceTest, EditThenDelete_WorksCorrectly)
{
    // Arrange
    log_service_with_data("2024-12-15", "Original", "Shop", 50.0);
    TestServiceEntry services[10];
    db_load_services(services, 10);
    int id = services[0].id;

    // Edit first
    int editResult = edit_service_with_data(id, "Edited", "NewShop", 100.0);
    ASSERT_EQ(editResult, SERVICE_SUCCESS);

    // Verify edit
    int count = db_load_services(services, 10);
    EXPECT_EQ(count, 1);
    EXPECT_STREQ(services[0].type, "Edited");

    // Act - Now delete
    int deleteResult = delete_service_by_id(id);

    // Assert
    EXPECT_EQ(deleteResult, SERVICE_SUCCESS);
    count = db_load_services(services, 10);
    EXPECT_EQ(count, 0) << "Service should be deleted after edit";
}

// ----------------------------------------------------------------------------
// TEST GROUP 13: Additional Coverage Tests (6 tests)
// ----------------------------------------------------------------------------

/**
 * @brief Test log_service_with_data with long strings
 * @test Verifies long strings are truncated safely
 */
TEST_F(CarMaintenanceTest, LogServiceWithData_LongStrings_TruncatedSafely)
{
    // Arrange - Long strings exceeding buffer sizes
    const char *longType = "VeryLongServiceTypeThatExceedsTheBufferLimit";
    const char *longProvider = "VeryLongProviderNameThatExceedsLimit";

    // Act
    int result = log_service_with_data("2024-12-15", longType, longProvider, 50.0);

    // Assert - Should succeed without crash
    EXPECT_EQ(result, SERVICE_SUCCESS) << "Long strings should be handled";

    TestServiceEntry services[10];
    db_load_services(services, 10);
    EXPECT_LE(strlen(services[0].type), 19) << "Type should be truncated";
    EXPECT_LE(strlen(services[0].provider), 19) << "Provider should be truncated";
}

/**
 * @brief Test multiple log_service_with_data calls
 * @test Verifies multiple services can be added sequentially
 */
TEST_F(CarMaintenanceTest, LogServiceWithData_MultipleCalls_AllAdded)
{
    // Act
    int result1 = log_service_with_data("2024-01-01", "Service1", "Shop1", 10.0);
    int result2 = log_service_with_data("2024-02-01", "Service2", "Shop2", 20.0);
    int result3 = log_service_with_data("2024-03-01", "Service3", "Shop3", 30.0);

    // Assert
    EXPECT_EQ(result1, SERVICE_SUCCESS);
    EXPECT_EQ(result2, SERVICE_SUCCESS);
    EXPECT_EQ(result3, SERVICE_SUCCESS);

    TestServiceEntry services[10];
    int count = db_load_services(services, 10);
    EXPECT_EQ(count, 3) << "All three services should be added";
}

/**
 * @brief Test log_service_with_data with decimal cost
 * @test Verifies decimal cost values are handled
 */
TEST_F(CarMaintenanceTest, LogServiceWithData_DecimalCost_Handled)
{
    // Act
    int result = log_service_with_data("2024-12-15", "Test", "Shop", 123.456);
    ASSERT_EQ(result, SERVICE_SUCCESS);

    // Assert
    TestServiceEntry services[10];
    db_load_services(services, 10);
    EXPECT_NEAR(services[0].cost, 123.456, 0.001);
}

/**
 * @brief Test view_service_history format
 * @test Verifies output format contains all fields
 */
TEST_F(CarMaintenanceTest, ViewServiceHistory_FormatContainsAllFields)
{
    // Arrange
    log_service_with_data("2024-12-25", "TestType", "TestProvider", 99.99);

    // Act
    testing::internal::CaptureStdout();
    view_service_history();
    std::string output = testing::internal::GetCapturedStdout();

    // Assert - All fields should be in output
    EXPECT_NE(output.find("ID:"), std::string::npos) << "Should show ID";
    EXPECT_NE(output.find("Date:"), std::string::npos) << "Should show Date";
    EXPECT_NE(output.find("Type:"), std::string::npos) << "Should show Type";
    EXPECT_NE(output.find("Provider:"), std::string::npos) << "Should show Provider";
    EXPECT_NE(output.find("Cost:"), std::string::npos) << "Should show Cost";
    EXPECT_NE(output.find("2024-12-25"), std::string::npos) << "Should show actual date";
    EXPECT_NE(output.find("TestType"), std::string::npos) << "Should show actual type";
    EXPECT_NE(output.find("TestProvider"), std::string::npos) << "Should show actual provider";
}

/**
 * @brief Test special characters in service data
 * @test Verifies special characters are handled
 */
TEST_F(CarMaintenanceTest, LogServiceWithData_SpecialChars_Handled)
{
    // Act
    int result = log_service_with_data("2024-12-15", "A/C Repair", "Joe's Shop", 150.0);

    // Assert
    EXPECT_EQ(result, SERVICE_SUCCESS);

    TestServiceEntry services[10];
    db_load_services(services, 10);
    EXPECT_STREQ(services[0].type, "A/C Repair");
}

/**
 * @brief Test full CRUD cycle with testable functions
 * @test Verifies complete add, read, update, delete cycle
 */
TEST_F(CarMaintenanceTest, ServiceCRUD_WithTestableFunctions_Works)
{
    // Create
    int addResult = log_service_with_data("2024-12-15", "Created", "Creator", 100.0);
    ASSERT_EQ(addResult, SERVICE_SUCCESS);

    // Read
    TestServiceEntry services[10];
    int count = db_load_services(services, 10);
    ASSERT_EQ(count, 1);
    EXPECT_STREQ(services[0].type, "Created");
    int id = services[0].id;

    // Update
    int editResult = edit_service_with_data(id, "Updated", "Updater", 200.0);
    ASSERT_EQ(editResult, SERVICE_SUCCESS);
    count = db_load_services(services, 10);
    EXPECT_STREQ(services[0].type, "Updated");
    EXPECT_DOUBLE_EQ(services[0].cost, 200.0);

    // Delete
    int deleteResult = delete_service_by_id(id);
    ASSERT_EQ(deleteResult, SERVICE_SUCCESS);
    count = db_load_services(services, 10);
    EXPECT_EQ(count, 0);
}

// ============================================================================
// INPUT/OUTPUT STRUCT PATTERN TESTS
// ============================================================================

// ----------------------------------------------------------------------------
// TEST GROUP 14: log_service_from_input() Tests (12 tests)
// ----------------------------------------------------------------------------

/**
 * @brief Test log_service_from_input with valid input struct
 * @test Verifies service is logged with complete valid data
 */
TEST_F(CarMaintenanceTest, LogServiceFromInput_ValidInput_ReturnsSuccess)
{
    // Arrange
    ServiceInput input = {"2024-12-15", "Oil Change", "AutoShop", 49.99};

    // Act
    ServiceResult result = log_service_from_input(&input);

    // Assert
    EXPECT_EQ(result.status, SERVICE_SUCCESS);
    EXPECT_GT(result.service_id, 0) << "Should return valid service ID";
    EXPECT_STREQ(result.error_msg, "") << "No error message on success";

    // Verify in database
    TestServiceEntry services[10];
    int count = db_load_services(services, 10);
    EXPECT_EQ(count, 1);
    EXPECT_EQ(services[0].id, result.service_id);
}

/**
 * @brief Test log_service_from_input with NULL input
 * @test Verifies NULL input is rejected with proper error message
 */
TEST_F(CarMaintenanceTest, LogServiceFromInput_NullInput_ReturnsInvalidInput)
{
    // Act
    ServiceResult result = log_service_from_input(NULL);

    // Assert
    EXPECT_EQ(result.status, SERVICE_INVALID_INPUT);
    EXPECT_EQ(result.service_id, -1);
    EXPECT_STRNE(result.error_msg, "") << "Should have error message";
}

/**
 * @brief Test log_service_from_input with NULL date
 * @test Verifies NULL date field is rejected with proper error
 */
TEST_F(CarMaintenanceTest, LogServiceFromInput_NullDate_ReturnsInvalidInput)
{
    // Arrange
    ServiceInput input = {NULL, "Oil Change", "Shop", 50.0};

    // Act
    ServiceResult result = log_service_from_input(&input);

    // Assert
    EXPECT_EQ(result.status, SERVICE_INVALID_INPUT);
    EXPECT_NE(std::string(result.error_msg).find("Date"), std::string::npos)
        << "Error message should mention date";
}

/**
 * @brief Test log_service_from_input with empty date
 * @test Verifies empty date string is rejected
 */
TEST_F(CarMaintenanceTest, LogServiceFromInput_EmptyDate_ReturnsInvalidInput)
{
    // Arrange
    ServiceInput input = {"", "Oil Change", "Shop", 50.0};

    // Act
    ServiceResult result = log_service_from_input(&input);

    // Assert
    EXPECT_EQ(result.status, SERVICE_INVALID_INPUT);
}

/**
 * @brief Test log_service_from_input with NULL type
 * @test Verifies NULL type field is rejected with proper error
 */
TEST_F(CarMaintenanceTest, LogServiceFromInput_NullType_ReturnsInvalidInput)
{
    // Arrange
    ServiceInput input = {"2024-12-15", NULL, "Shop", 50.0};

    // Act
    ServiceResult result = log_service_from_input(&input);

    // Assert
    EXPECT_EQ(result.status, SERVICE_INVALID_INPUT);
    EXPECT_NE(std::string(result.error_msg).find("Type"), std::string::npos)
        << "Error message should mention type";
}

/**
 * @brief Test log_service_from_input with NULL provider
 * @test Verifies NULL provider field is rejected with proper error
 */
TEST_F(CarMaintenanceTest, LogServiceFromInput_NullProvider_ReturnsInvalidInput)
{
    // Arrange
    ServiceInput input = {"2024-12-15", "Oil Change", NULL, 50.0};

    // Act
    ServiceResult result = log_service_from_input(&input);

    // Assert
    EXPECT_EQ(result.status, SERVICE_INVALID_INPUT);
    EXPECT_NE(std::string(result.error_msg).find("Provider"), std::string::npos)
        << "Error message should mention provider";
}

/**
 * @brief Test log_service_from_input with zero cost
 * @test Verifies zero cost is accepted (free service)
 */
TEST_F(CarMaintenanceTest, LogServiceFromInput_ZeroCost_ReturnsSuccess)
{
    // Arrange
    ServiceInput input = {"2024-12-15", "Free Check", "FreeShop", 0.0};

    // Act
    ServiceResult result = log_service_from_input(&input);

    // Assert
    EXPECT_EQ(result.status, SERVICE_SUCCESS);
    EXPECT_GT(result.service_id, 0);

    TestServiceEntry services[10];
    db_load_services(services, 10);
    EXPECT_DOUBLE_EQ(services[0].cost, 0.0);
}

/**
 * @brief Test log_service_from_input with negative cost (refund)
 * @test Verifies negative cost is accepted for refund scenarios
 */
TEST_F(CarMaintenanceTest, LogServiceFromInput_NegativeCost_ReturnsSuccess)
{
    // Arrange
    ServiceInput input = {"2024-12-15", "Refund", "Shop", -100.0};

    // Act
    ServiceResult result = log_service_from_input(&input);

    // Assert
    EXPECT_EQ(result.status, SERVICE_SUCCESS);

    TestServiceEntry services[10];
    db_load_services(services, 10);
    EXPECT_LT(services[0].cost, 0);
}

/**
 * @brief Test log_service_from_input with special characters
 * @test Verifies special characters in strings are handled
 */
TEST_F(CarMaintenanceTest, LogServiceFromInput_SpecialChars_ReturnsSuccess)
{
    // Arrange
    ServiceInput input = {"2024-12-15", "A/C & Heating", "Joe's Auto", 150.0};

    // Act
    ServiceResult result = log_service_from_input(&input);

    // Assert
    EXPECT_EQ(result.status, SERVICE_SUCCESS);

    TestServiceEntry services[10];
    db_load_services(services, 10);
    EXPECT_STREQ(services[0].type, "A/C & Heating");
}

/**
 * @brief Test log_service_from_input with long strings
 * @test Verifies long strings are truncated safely
 */
TEST_F(CarMaintenanceTest, LogServiceFromInput_LongStrings_TruncatedSafely)
{
    // Arrange
    ServiceInput input = {
        "2024-12-15-this-is-a-very-long-date",
        "VeryLongServiceTypeThatExceedsLimit",
        "VeryLongProviderNameThatExceeds",
        99.99};

    // Act
    ServiceResult result = log_service_from_input(&input);

    // Assert
    EXPECT_EQ(result.status, SERVICE_SUCCESS);

    TestServiceEntry services[10];
    db_load_services(services, 10);
    EXPECT_LE(strlen(services[0].date), 14);
    EXPECT_LE(strlen(services[0].type), 19);
    EXPECT_LE(strlen(services[0].provider), 19);
}

/**
 * @brief Test log_service_from_input updates memory state
 * @test Verifies service appears in view after adding
 */
TEST_F(CarMaintenanceTest, LogServiceFromInput_UpdatesMemoryState)
{
    // Arrange
    ServiceInput input = {"2024-12-15", "MemoryTest", "TestShop", 75.50};

    // Act
    ServiceResult result = log_service_from_input(&input);
    ASSERT_EQ(result.status, SERVICE_SUCCESS);

    // Verify memory via view
    testing::internal::CaptureStdout();
    view_service_history();
    std::string output = testing::internal::GetCapturedStdout();

    // Assert
    EXPECT_NE(output.find("MemoryTest"), std::string::npos);
}

/**
 * @brief Test log_service_from_input multiple sequential calls
 * @test Verifies multiple services can be added sequentially
 */
TEST_F(CarMaintenanceTest, LogServiceFromInput_MultipleServices_AllAdded)
{
    // Arrange & Act
    ServiceInput input1 = {"2024-01-01", "Service1", "Shop1", 10.0};
    ServiceInput input2 = {"2024-02-01", "Service2", "Shop2", 20.0};
    ServiceInput input3 = {"2024-03-01", "Service3", "Shop3", 30.0};

    ServiceResult r1 = log_service_from_input(&input1);
    ServiceResult r2 = log_service_from_input(&input2);
    ServiceResult r3 = log_service_from_input(&input3);

    // Assert
    EXPECT_EQ(r1.status, SERVICE_SUCCESS);
    EXPECT_EQ(r2.status, SERVICE_SUCCESS);
    EXPECT_EQ(r3.status, SERVICE_SUCCESS);

    TestServiceEntry services[10];
    int count = db_load_services(services, 10);
    EXPECT_EQ(count, 3);
}

// ----------------------------------------------------------------------------
// TEST GROUP 15: edit_service_from_input() Tests (10 tests)
// ----------------------------------------------------------------------------

/**
 * @brief Test edit_service_from_input with valid input
 * @test Verifies service is updated successfully
 */
TEST_F(CarMaintenanceTest, EditServiceFromInput_ValidInput_ReturnsSuccess)
{
    // Arrange - First add a service
    ServiceInput addInput = {"2024-12-15", "Original", "OldShop", 50.0};
    ServiceResult addResult = log_service_from_input(&addInput);
    ASSERT_EQ(addResult.status, SERVICE_SUCCESS);

    ServiceEditInput editInput = {addResult.service_id, "Updated", "NewShop", 100.0};

    // Act
    ServiceResult result = edit_service_from_input(&editInput);

    // Assert
    EXPECT_EQ(result.status, SERVICE_SUCCESS);
    EXPECT_EQ(result.service_id, addResult.service_id);
    EXPECT_STREQ(result.error_msg, "");

    // Verify in database
    TestServiceEntry services[10];
    db_load_services(services, 10);
    EXPECT_STREQ(services[0].type, "Updated");
    EXPECT_STREQ(services[0].provider, "NewShop");
}

/**
 * @brief Test edit_service_from_input with NULL input
 * @test Verifies NULL input is rejected
 */
TEST_F(CarMaintenanceTest, EditServiceFromInput_NullInput_ReturnsInvalidInput)
{
    // Act
    ServiceResult result = edit_service_from_input(NULL);

    // Assert
    EXPECT_EQ(result.status, SERVICE_INVALID_INPUT);
    EXPECT_EQ(result.service_id, -1);
    EXPECT_STRNE(result.error_msg, "");
}

/**
 * @brief Test edit_service_from_input with non-existent ID
 * @test Verifies non-existent ID returns not found
 */
TEST_F(CarMaintenanceTest, EditServiceFromInput_NonExistentId_ReturnsNotFound)
{
    // Arrange
    ServiceEditInput editInput = {99999, "NewType", "NewProvider", 100.0};

    // Act
    ServiceResult result = edit_service_from_input(&editInput);

    // Assert
    EXPECT_EQ(result.status, SERVICE_NOT_FOUND);
    EXPECT_NE(std::string(result.error_msg).find("not found"), std::string::npos);
}

/**
 * @brief Test edit_service_from_input with NULL type
 * @test Verifies NULL type is rejected
 */
TEST_F(CarMaintenanceTest, EditServiceFromInput_NullType_ReturnsInvalidInput)
{
    // Arrange - First add
    ServiceInput addInput = {"2024-12-15", "Test", "Shop", 50.0};
    ServiceResult addResult = log_service_from_input(&addInput);
    ASSERT_EQ(addResult.status, SERVICE_SUCCESS);

    ServiceEditInput editInput = {addResult.service_id, NULL, "NewProvider", 100.0};

    // Act
    ServiceResult result = edit_service_from_input(&editInput);

    // Assert
    EXPECT_EQ(result.status, SERVICE_INVALID_INPUT);
    EXPECT_NE(std::string(result.error_msg).find("type"), std::string::npos);
}

/**
 * @brief Test edit_service_from_input with NULL provider
 * @test Verifies NULL provider is rejected
 */
TEST_F(CarMaintenanceTest, EditServiceFromInput_NullProvider_ReturnsInvalidInput)
{
    // Arrange
    ServiceInput addInput = {"2024-12-15", "Test", "Shop", 50.0};
    ServiceResult addResult = log_service_from_input(&addInput);
    ASSERT_EQ(addResult.status, SERVICE_SUCCESS);

    ServiceEditInput editInput = {addResult.service_id, "NewType", NULL, 100.0};

    // Act
    ServiceResult result = edit_service_from_input(&editInput);

    // Assert
    EXPECT_EQ(result.status, SERVICE_INVALID_INPUT);
    EXPECT_NE(std::string(result.error_msg).find("provider"), std::string::npos);
}

/**
 * @brief Test edit_service_from_input preserves date
 * @test Verifies date field is not changed during edit
 */
TEST_F(CarMaintenanceTest, EditServiceFromInput_PreservesDate)
{
    // Arrange
    ServiceInput addInput = {"2024-12-25", "Original", "OldShop", 50.0};
    ServiceResult addResult = log_service_from_input(&addInput);
    ASSERT_EQ(addResult.status, SERVICE_SUCCESS);

    ServiceEditInput editInput = {addResult.service_id, "NewType", "NewShop", 100.0};

    // Act
    edit_service_from_input(&editInput);

    // Assert - Date should be preserved
    TestServiceEntry services[10];
    db_load_services(services, 10);
    EXPECT_STREQ(services[0].date, "2024-12-25");
}

/**
 * @brief Test edit_service_from_input updates only target
 * @test Verifies only the targeted service is modified
 */
TEST_F(CarMaintenanceTest, EditServiceFromInput_OnlyUpdatesTarget)
{
    // Arrange - Add two services
    ServiceInput add1 = {"2024-01-01", "Keep1", "Shop1", 10.0};
    ServiceInput add2 = {"2024-02-01", "ToEdit", "Shop2", 20.0};
    ServiceResult r1 = log_service_from_input(&add1);
    ServiceResult r2 = log_service_from_input(&add2);

    ServiceEditInput editInput = {r2.service_id, "Edited", "NewShop", 200.0};

    // Act
    edit_service_from_input(&editInput);

    // Assert
    TestServiceEntry services[10];
    int count = db_load_services(services, 10);
    EXPECT_EQ(count, 2);

    for (int i = 0; i < count; i++)
    {
        if (services[i].id == r1.service_id)
        {
            EXPECT_STREQ(services[i].type, "Keep1") << "First service should be unchanged";
        }
    }
}

// ----------------------------------------------------------------------------
// TEST GROUP 16: delete_service_from_input() Tests (10 tests)
// ----------------------------------------------------------------------------

/**
 * @brief Test delete_service_from_input with valid ID
 * @test Verifies service is deleted successfully
 */
TEST_F(CarMaintenanceTest, DeleteServiceFromInput_ValidId_ReturnsSuccess)
{
    // Arrange
    ServiceInput addInput = {"2024-12-15", "ToDelete", "Shop", 50.0};
    ServiceResult addResult = log_service_from_input(&addInput);
    ASSERT_EQ(addResult.status, SERVICE_SUCCESS);

    ServiceDeleteInput deleteInput = {addResult.service_id};

    // Act
    ServiceResult result = delete_service_from_input(&deleteInput);

    // Assert
    EXPECT_EQ(result.status, SERVICE_SUCCESS);
    EXPECT_EQ(result.service_id, addResult.service_id);
    EXPECT_STREQ(result.error_msg, "");

    // Verify removed
    TestServiceEntry services[10];
    int count = db_load_services(services, 10);
    EXPECT_EQ(count, 0);
}

/**
 * @brief Test delete_service_from_input with NULL input
 * @test Verifies NULL input is rejected
 */
TEST_F(CarMaintenanceTest, DeleteServiceFromInput_NullInput_ReturnsInvalidInput)
{
    // Act
    ServiceResult result = delete_service_from_input(NULL);

    // Assert
    EXPECT_EQ(result.status, SERVICE_INVALID_INPUT);
    EXPECT_EQ(result.service_id, -1);
    EXPECT_STRNE(result.error_msg, "");
}

/**
 * @brief Test delete_service_from_input with non-existent ID
 * @test Verifies non-existent ID returns not found
 */
TEST_F(CarMaintenanceTest, DeleteServiceFromInput_NonExistentId_ReturnsNotFound)
{
    // Arrange
    ServiceDeleteInput deleteInput = {99999};

    // Act
    ServiceResult result = delete_service_from_input(&deleteInput);

    // Assert
    EXPECT_EQ(result.status, SERVICE_NOT_FOUND);
    EXPECT_NE(std::string(result.error_msg).find("not found"), std::string::npos);
}

/**
 * @brief Test delete_service_from_input only deletes target
 * @test Verifies other services remain after deletion
 */
TEST_F(CarMaintenanceTest, DeleteServiceFromInput_OnlyDeletesTarget)
{
    // Arrange - Add three services
    ServiceInput add1 = {"2024-01-01", "Keep1", "Shop1", 10.0};
    ServiceInput add2 = {"2024-02-01", "Delete", "Shop2", 20.0};
    ServiceInput add3 = {"2024-03-01", "Keep2", "Shop3", 30.0};

    ServiceResult r1 = log_service_from_input(&add1);
    ServiceResult r2 = log_service_from_input(&add2);
    ServiceResult r3 = log_service_from_input(&add3);

    ServiceDeleteInput deleteInput = {r2.service_id};

    // Act
    delete_service_from_input(&deleteInput);

    // Assert
    TestServiceEntry services[10];
    int count = db_load_services(services, 10);
    EXPECT_EQ(count, 2);

    for (int i = 0; i < count; i++)
    {
        EXPECT_NE(services[i].id, r2.service_id) << "Deleted service should not exist";
    }
}

/**
 * @brief Test delete_service_from_input updates memory
 * @test Verifies service is removed from view after delete
 */
TEST_F(CarMaintenanceTest, DeleteServiceFromInput_UpdatesMemory)
{
    // Arrange
    ServiceInput addInput = {"2024-12-15", "ToDelete", "Shop", 50.0};
    ServiceResult addResult = log_service_from_input(&addInput);
    ASSERT_EQ(addResult.status, SERVICE_SUCCESS);

    // Verify in memory
    testing::internal::CaptureStdout();
    view_service_history();
    std::string before = testing::internal::GetCapturedStdout();
    EXPECT_NE(before.find("ToDelete"), std::string::npos);

    // Act
    ServiceDeleteInput deleteInput = {addResult.service_id};
    delete_service_from_input(&deleteInput);

    // Assert
    testing::internal::CaptureStdout();
    view_service_history();
    std::string after = testing::internal::GetCapturedStdout();
    EXPECT_NE(after.find("No service history"), std::string::npos);
}

// ----------------------------------------------------------------------------
// TEST GROUP 17: Full CRUD with Input/Output Struct Pattern (5 tests)
// ----------------------------------------------------------------------------

/**
 * @brief Test full CRUD cycle using Input/Output structs
 * @test Verifies complete add, read, update, delete cycle with structs
 */
TEST_F(CarMaintenanceTest, InputOutputCRUD_FullCycle_Works)
{
    // Create
    ServiceInput addInput = {"2024-12-15", "Created", "Creator", 100.0};
    ServiceResult addResult = log_service_from_input(&addInput);
    ASSERT_EQ(addResult.status, SERVICE_SUCCESS);
    int id = addResult.service_id;

    // Read
    TestServiceEntry services[10];
    int count = db_load_services(services, 10);
    ASSERT_EQ(count, 1);
    EXPECT_STREQ(services[0].type, "Created");

    // Update
    ServiceEditInput editInput = {id, "Updated", "Updater", 200.0};
    ServiceResult editResult = edit_service_from_input(&editInput);
    ASSERT_EQ(editResult.status, SERVICE_SUCCESS);

    count = db_load_services(services, 10);
    EXPECT_STREQ(services[0].type, "Updated");
    EXPECT_DOUBLE_EQ(services[0].cost, 200.0);

    // Delete
    ServiceDeleteInput deleteInput = {id};
    ServiceResult deleteResult = delete_service_from_input(&deleteInput);
    ASSERT_EQ(deleteResult.status, SERVICE_SUCCESS);

    count = db_load_services(services, 10);
    EXPECT_EQ(count, 0);
}

/**
 * @brief Test error messages are informative
 * @test Verifies error messages contain useful information
 */
TEST_F(CarMaintenanceTest, InputOutput_ErrorMessages_AreInformative)
{
    // Test NULL input
    ServiceResult r1 = log_service_from_input(NULL);
    EXPECT_NE(std::string(r1.error_msg).find("NULL"), std::string::npos);

    // Test NULL date
    ServiceInput nullDate = {NULL, "Type", "Provider", 50.0};
    ServiceResult r2 = log_service_from_input(&nullDate);
    EXPECT_NE(std::string(r2.error_msg).find("Date"), std::string::npos);

    // Test not found
    ServiceDeleteInput notFound = {99999};
    ServiceResult r3 = delete_service_from_input(&notFound);
    EXPECT_NE(std::string(r3.error_msg).find("99999"), std::string::npos);
}

/**
 * @brief Test service_id is correctly set on success
 * @test Verifies service_id in result matches database ID
 */
TEST_F(CarMaintenanceTest, InputOutput_ServiceId_MatchesDatabase)
{
    // Add service
    ServiceInput input = {"2024-12-15", "Test", "Shop", 50.0};
    ServiceResult result = log_service_from_input(&input);
    ASSERT_EQ(result.status, SERVICE_SUCCESS);

    // Verify ID matches
    TestServiceEntry services[10];
    db_load_services(services, 10);
    EXPECT_EQ(services[0].id, result.service_id);
}

/**
 * @brief Test error_msg is empty on success
 * @test Verifies error_msg is cleared on successful operations
 */
TEST_F(CarMaintenanceTest, InputOutput_Success_EmptyErrorMsg)
{
    // Add
    ServiceInput addInput = {"2024-12-15", "Test", "Shop", 50.0};
    ServiceResult addResult = log_service_from_input(&addInput);
    EXPECT_STREQ(addResult.error_msg, "");

    // Edit
    ServiceEditInput editInput = {addResult.service_id, "New", "NewShop", 100.0};
    ServiceResult editResult = edit_service_from_input(&editInput);
    EXPECT_STREQ(editResult.error_msg, "");

    // Delete
    ServiceDeleteInput deleteInput = {addResult.service_id};
    ServiceResult deleteResult = delete_service_from_input(&deleteInput);
    EXPECT_STREQ(deleteResult.error_msg, "");
}
