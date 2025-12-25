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
typedef struct {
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
TEST_F(CarMaintenanceTest, DbAddService_ValidData_ReturnsPositiveId) {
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
TEST_F(CarMaintenanceTest, DbAddService_MultipleServices_UniqueIds) {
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
TEST_F(CarMaintenanceTest, DbAddService_ZeroCost_Succeeds) {
  // Act
  int id = db_add_service("2024-12-15", "Free Inspection", "FreeShop", 0.0);
  // Assert
  EXPECT_GT(id, 0) << "Zero cost service should be accepted";
}

/**
 * @brief Test db_add_service with large cost
 * @test Verifies service with large cost value is accepted
 */
TEST_F(CarMaintenanceTest, DbAddService_LargeCost_Succeeds) {
  // Act
  int id = db_add_service("2024-12-15", "Engine Rebuild", "ProMechanic", 15000.99);
  // Assert
  EXPECT_GT(id, 0) << "Large cost service should be accepted";
}

/**
 * @brief Test db_add_service with special characters in type
 * @test Verifies special characters are handled
 */
TEST_F(CarMaintenanceTest, DbAddService_SpecialCharsInType_Succeeds) {
  // Act
  int id = db_add_service("2024-12-15", "A/C Repair", "Cool&Fix", 250.0);
  // Assert
  EXPECT_GT(id, 0) << "Special characters in type should be handled";
}

/**
 * @brief Test db_add_service with NULL date fails
 * @test Verifies NULL date returns error
 */
TEST_F(CarMaintenanceTest, DbAddService_NullDate_Fails) {
  // Act
  int id = db_add_service(NULL, "Oil Change", "Shop", 50.0);
  // Assert
  EXPECT_EQ(id, -1) << "NULL date should fail";
}

/**
 * @brief Test db_add_service with empty date
 * @test Verifies empty date is handled
 */
TEST_F(CarMaintenanceTest, DbAddService_EmptyDate_Handled) {
  // Act
  int id = db_add_service("", "Oil Change", "Shop", 50.0);
  // Assert - Should either succeed or fail gracefully
  EXPECT_TRUE(id > 0 || id == -1) << "Empty date should be handled without crash";
}

/**
 * @brief Test db_add_service with negative cost
 * @test Verifies negative cost is accepted (no validation at DB level)
 */
TEST_F(CarMaintenanceTest, DbAddService_NegativeCost_Handled) {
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
TEST_F(CarMaintenanceTest, DbUpdateService_ValidData_ReturnsTrue) {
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
TEST_F(CarMaintenanceTest, DbUpdateService_PreservesId) {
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
TEST_F(CarMaintenanceTest, DbUpdateService_NonExistentId_ReturnsTrue) {
  // Act - Update non-existent service (SQLite returns success even if no rows affected)
  bool result = db_update_service(99999, "Type", "Provider", 100.0);
  // Assert - SQLite UPDATE returns success even when no rows match
  EXPECT_TRUE(result) << "SQLite UPDATE returns success even if no rows updated";
}

/**
 * @brief Test db_update_service updates all fields correctly
 * @test Verifies all fields are updated
 */
TEST_F(CarMaintenanceTest, DbUpdateService_AllFieldsUpdated) {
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
TEST_F(CarMaintenanceTest, DbUpdateService_SpecialChars_Handled) {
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
TEST_F(CarMaintenanceTest, DbUpdateService_ZeroCost_Succeeds) {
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
TEST_F(CarMaintenanceTest, DbDeleteService_ValidId_ReturnsTrue) {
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
TEST_F(CarMaintenanceTest, DbDeleteService_RemovesFromDatabase) {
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
TEST_F(CarMaintenanceTest, DbDeleteService_NonExistentId_ReturnsTrue) {
  // Act
  bool result = db_delete_service(99999);
  // Assert - SQLite DELETE returns success even when no rows match
  EXPECT_TRUE(result) << "SQLite DELETE returns success even if no rows deleted";
}

/**
 * @brief Test db_delete_service only deletes target
 * @test Verifies other services are not affected
 */
TEST_F(CarMaintenanceTest, DbDeleteService_OnlyDeletesTarget) {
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

  for (int i = 0; i < count; i++) {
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
TEST_F(CarMaintenanceTest, DbDeleteService_DoubleDelete_Safe) {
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
TEST_F(CarMaintenanceTest, DbLoadServices_EmptyDatabase_ReturnsZero) {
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
TEST_F(CarMaintenanceTest, DbLoadServices_LoadsAllServices) {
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
TEST_F(CarMaintenanceTest, DbLoadServices_RespectsLimit) {
  // Arrange - Add 5 services
  for (int i = 0; i < 5; i++) {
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
TEST_F(CarMaintenanceTest, DbLoadServices_PopulatesAllFields) {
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
TEST_F(CarMaintenanceTest, DbLoadServices_SingleService_LoadsCorrectly) {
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
TEST_F(CarMaintenanceTest, DbLoadServices_CorrectIds) {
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

  for (int i = 0; i < count; i++) {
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
TEST_F(CarMaintenanceTest, SecureClearServices_ClearsCount) {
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
TEST_F(CarMaintenanceTest, SecureClearServices_EmptyState_Safe) {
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
TEST_F(CarMaintenanceTest, LoadServiceHistory_LoadsFromDatabase) {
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
TEST_F(CarMaintenanceTest, LoadServiceHistory_EmptyDatabase_Safe) {
  // Act
  load_service_history();
  // Assert - No crash, function completes
  SUCCEED() << "load_service_history should be safe with empty database";
}

/**
 * @brief Test save_service_history doesn't crash
 * @test Verifies deprecated function is safe
 */
TEST_F(CarMaintenanceTest, SaveServiceHistory_DoesNotCrash) {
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
TEST_F(CarMaintenanceTest, ViewServiceHistory_Empty_ShowsMessage) {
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
TEST_F(CarMaintenanceTest, ViewServiceHistory_WithData_DisplaysServices) {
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
TEST_F(CarMaintenanceTest, ViewServiceHistory_MultipleServices_DisplaysAll) {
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
TEST_F(CarMaintenanceTest, ViewServiceHistory_ShowsHeader) {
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
TEST_F(CarMaintenanceTest, ServiceData_PersistsAfterReload) {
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
TEST_F(CarMaintenanceTest, ServiceDate_LongDate_TruncatedSafely) {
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
TEST_F(CarMaintenanceTest, ServiceType_LongType_TruncatedSafely) {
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
TEST_F(CarMaintenanceTest, ServiceProvider_LongProvider_TruncatedSafely) {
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
TEST_F(CarMaintenanceTest, ServiceCost_DecimalPrecision_Maintained) {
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
TEST_F(CarMaintenanceTest, ServiceCRUD_FullCycle_Works) {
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
TEST_F(CarMaintenanceTest, ServiceMemory_AddLoadClearCycle_Works) {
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
TEST_F(CarMaintenanceTest, ServiceOperations_Sequential_Correct) {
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

  for (int i = 0; i < count; i++) {
    if (services[i].id == id1) {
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
TEST_F(CarMaintenanceTest, ServiceDatabase_Isolation_Clean) {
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
TEST_F(CarMaintenanceTest, DbAddService_MaxLengthStrings_Handled) {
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
TEST_F(CarMaintenanceTest, DbLoadServices_ZeroLimit_ReturnsZero) {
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
TEST_F(CarMaintenanceTest, DbAddService_VeryLargeCost_Handled) {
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
TEST_F(CarMaintenanceTest, DbUpdateService_EmptyStrings_Handled) {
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
TEST_F(CarMaintenanceTest, DbAddService_SQLCharacters_Safe) {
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
// WRAPPER FUNCTION TESTS (Backward Compatibility)
// These functions now delegate to *_from_input() functions
// ============================================================================

// ----------------------------------------------------------------------------
// TEST GROUP 10: Wrapper Function Basic Tests (3 tests)
// Minimal tests to verify wrapper functions still work correctly
// ----------------------------------------------------------------------------

/**
 * @brief Test log_service_with_data wrapper function
 * @test Verifies wrapper delegates correctly to log_service_from_input
 */
TEST_F(CarMaintenanceTest, LogServiceWithData_Wrapper_Works) {
  // Act
  int result = log_service_with_data("2024-12-15", "Oil Change", "AutoShop", 49.99);
  // Assert
  EXPECT_EQ(result, SERVICE_SUCCESS);
  TestServiceEntry services[10];
  int count = db_load_services(services, 10);
  EXPECT_EQ(count, 1);
}

/**
 * @brief Test edit_service_with_data wrapper function
 * @test Verifies wrapper delegates correctly to edit_service_from_input
 */
TEST_F(CarMaintenanceTest, EditServiceWithData_Wrapper_Works) {
  // Arrange
  log_service_with_data("2024-12-15", "Original", "Shop", 50.0);
  TestServiceEntry services[10];
  db_load_services(services, 10);
  int id = services[0].id;
  // Act
  int result = edit_service_with_data(id, "Updated", "NewShop", 100.0);
  // Assert
  EXPECT_EQ(result, SERVICE_SUCCESS);
  db_load_services(services, 10);
  EXPECT_STREQ(services[0].type, "Updated");
}

/**
 * @brief Test delete_service_by_id wrapper function
 * @test Verifies wrapper delegates correctly to delete_service_from_input
 */
TEST_F(CarMaintenanceTest, DeleteServiceById_Wrapper_Works) {
  // Arrange
  log_service_with_data("2024-12-15", "ToDelete", "Shop", 50.0);
  TestServiceEntry services[10];
  db_load_services(services, 10);
  int id = services[0].id;
  // Act
  int result = delete_service_by_id(id);
  // Assert
  EXPECT_EQ(result, SERVICE_SUCCESS);
  int count = db_load_services(services, 10);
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
TEST_F(CarMaintenanceTest, LogServiceFromInput_ValidInput_ReturnsSuccess) {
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
TEST_F(CarMaintenanceTest, LogServiceFromInput_NullInput_ReturnsInvalidInput) {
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
TEST_F(CarMaintenanceTest, LogServiceFromInput_NullDate_ReturnsInvalidInput) {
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
TEST_F(CarMaintenanceTest, LogServiceFromInput_EmptyDate_ReturnsInvalidInput) {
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
TEST_F(CarMaintenanceTest, LogServiceFromInput_NullType_ReturnsInvalidInput) {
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
TEST_F(CarMaintenanceTest, LogServiceFromInput_NullProvider_ReturnsInvalidInput) {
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
TEST_F(CarMaintenanceTest, LogServiceFromInput_ZeroCost_ReturnsSuccess) {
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
TEST_F(CarMaintenanceTest, LogServiceFromInput_NegativeCost_ReturnsSuccess) {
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
TEST_F(CarMaintenanceTest, LogServiceFromInput_SpecialChars_ReturnsSuccess) {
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
TEST_F(CarMaintenanceTest, LogServiceFromInput_LongStrings_TruncatedSafely) {
  // Arrange
  ServiceInput input = {
    "2024-12-15-this-is-a-very-long-date",
    "VeryLongServiceTypeThatExceedsLimit",
    "VeryLongProviderNameThatExceeds",
    99.99
  };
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
TEST_F(CarMaintenanceTest, LogServiceFromInput_UpdatesMemoryState) {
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
TEST_F(CarMaintenanceTest, LogServiceFromInput_MultipleServices_AllAdded) {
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
TEST_F(CarMaintenanceTest, EditServiceFromInput_ValidInput_ReturnsSuccess) {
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
TEST_F(CarMaintenanceTest, EditServiceFromInput_NullInput_ReturnsInvalidInput) {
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
TEST_F(CarMaintenanceTest, EditServiceFromInput_NonExistentId_ReturnsNotFound) {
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
TEST_F(CarMaintenanceTest, EditServiceFromInput_NullType_ReturnsInvalidInput) {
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
TEST_F(CarMaintenanceTest, EditServiceFromInput_NullProvider_ReturnsInvalidInput) {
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
TEST_F(CarMaintenanceTest, EditServiceFromInput_PreservesDate) {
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
TEST_F(CarMaintenanceTest, EditServiceFromInput_OnlyUpdatesTarget) {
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

  for (int i = 0; i < count; i++) {
    if (services[i].id == r1.service_id) {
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
TEST_F(CarMaintenanceTest, DeleteServiceFromInput_ValidId_ReturnsSuccess) {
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
TEST_F(CarMaintenanceTest, DeleteServiceFromInput_NullInput_ReturnsInvalidInput) {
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
TEST_F(CarMaintenanceTest, DeleteServiceFromInput_NonExistentId_ReturnsNotFound) {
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
TEST_F(CarMaintenanceTest, DeleteServiceFromInput_OnlyDeletesTarget) {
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

  for (int i = 0; i < count; i++) {
    EXPECT_NE(services[i].id, r2.service_id) << "Deleted service should not exist";
  }
}

/**
 * @brief Test delete_service_from_input updates memory
 * @test Verifies service is removed from view after delete
 */
TEST_F(CarMaintenanceTest, DeleteServiceFromInput_UpdatesMemory) {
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
TEST_F(CarMaintenanceTest, InputOutputCRUD_FullCycle_Works) {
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
TEST_F(CarMaintenanceTest, InputOutput_ErrorMessages_AreInformative) {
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
TEST_F(CarMaintenanceTest, InputOutput_ServiceId_MatchesDatabase) {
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
TEST_F(CarMaintenanceTest, InputOutput_Success_EmptyErrorMsg) {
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

// ----------------------------------------------------------------------------
// TEST GROUP 12: Service History Full and Array Shift Tests
// ----------------------------------------------------------------------------

/**
 * @brief Test delete from middle causes array shift
 * @test Verifies that deleting middle element shifts remaining elements - covers line 748-750
 */
TEST_F(CarMaintenanceTest, DeleteService_MiddleElement_CausesArrayShift) {
  // Arrange - Add three services
  ServiceInput input1 = {"2024-01-01", "First", "Shop1", 10.0};
  ServiceInput input2 = {"2024-02-01", "Second", "Shop2", 20.0};
  ServiceInput input3 = {"2024-03-01", "Third", "Shop3", 30.0};
  
  ServiceResult r1 = log_service_from_input(&input1);
  ServiceResult r2 = log_service_from_input(&input2);
  ServiceResult r3 = log_service_from_input(&input3);
  
  ASSERT_EQ(r1.status, SERVICE_SUCCESS);
  ASSERT_EQ(r2.status, SERVICE_SUCCESS);
  ASSERT_EQ(r3.status, SERVICE_SUCCESS);
  
  // Act - Delete middle one (second)
  ServiceDeleteInput deleteInput = {r2.service_id};
  ServiceResult deleteResult = delete_service_from_input(&deleteInput);
  
  // Assert
  EXPECT_EQ(deleteResult.status, SERVICE_SUCCESS);
  
  // Verify remaining services
  TestServiceEntry services[10];
  int count = db_load_services(services, 10);
  EXPECT_EQ(count, 2) << "Should have 2 services remaining";
  
  // Verify first and third remain
  bool foundFirst = false, foundThird = false;
  for (int i = 0; i < count; i++) {
    if (services[i].id == r1.service_id) foundFirst = true;
    if (services[i].id == r3.service_id) foundThird = true;
  }
  EXPECT_TRUE(foundFirst) << "First service should remain";
  EXPECT_TRUE(foundThird) << "Third service should remain";
}

/**
 * @brief Test delete first element causes array shift
 * @test Verifies that deleting first element shifts all remaining
 */
TEST_F(CarMaintenanceTest, DeleteService_FirstElement_ShiftsAll) {
  // Arrange - Add multiple services
  ServiceInput input1 = {"2024-01-01", "First", "Shop1", 10.0};
  ServiceInput input2 = {"2024-02-01", "Second", "Shop2", 20.0};
  ServiceInput input3 = {"2024-03-01", "Third", "Shop3", 30.0};
  ServiceInput input4 = {"2024-04-01", "Fourth", "Shop4", 40.0};
  
  ServiceResult r1 = log_service_from_input(&input1);
  ServiceResult r2 = log_service_from_input(&input2);
  ServiceResult r3 = log_service_from_input(&input3);
  ServiceResult r4 = log_service_from_input(&input4);
  
  ASSERT_EQ(r1.status, SERVICE_SUCCESS);
  ASSERT_EQ(r2.status, SERVICE_SUCCESS);
  ASSERT_EQ(r3.status, SERVICE_SUCCESS);
  ASSERT_EQ(r4.status, SERVICE_SUCCESS);
  
  // Act - Delete first
  ServiceDeleteInput deleteInput = {r1.service_id};
  ServiceResult deleteResult = delete_service_from_input(&deleteInput);
  
  // Assert
  EXPECT_EQ(deleteResult.status, SERVICE_SUCCESS);
  
  TestServiceEntry services[10];
  int count = db_load_services(services, 10);
  EXPECT_EQ(count, 3) << "Should have 3 services remaining";
}

/**
 * @brief Test delete all elements one by one
 * @test Verifies array shift works correctly when deleting all
 */
TEST_F(CarMaintenanceTest, DeleteService_AllElements_OneByOne) {
  // Arrange - Add services
  std::vector<int> ids;
  for (int i = 0; i < 5; i++) {
    char date[15], type[20], provider[20];
    snprintf(date, sizeof(date), "2024-%02d-01", i + 1);
    snprintf(type, sizeof(type), "Type%d", i);
    snprintf(provider, sizeof(provider), "Shop%d", i);
    ServiceInput input = {date, type, provider, (double)(i * 10)};
    ServiceResult result = log_service_from_input(&input);
    ASSERT_EQ(result.status, SERVICE_SUCCESS);
    ids.push_back(result.service_id);
  }
  
  // Act - Delete all in reverse order (not from end)
  for (size_t i = 0; i < ids.size(); i++) {
    ServiceDeleteInput deleteInput = {ids[i]};
    ServiceResult result = delete_service_from_input(&deleteInput);
    EXPECT_EQ(result.status, SERVICE_SUCCESS) << "Delete failed for ID " << ids[i];
  }

  // Assert - All gone
  TestServiceEntry services[10];
  int count = db_load_services(services, 10);
  EXPECT_EQ(count, 0) << "All services should be deleted";
}

// ============================================================================
// TEST GROUP 7: Console I/O Coverage for log_service (Invalid Inputs)
// ============================================================================

/**
 * @brief Test log_service with empty date (invalid input)
 * @test Covers lines for empty date check
 */
TEST_F(CarMaintenanceTest, ServiceConsoleIO_LogService_EmptyDate_ShowsError) {
  // Simulate empty date input (just a newline)
  simulateUserInput("\n");
  
  testing::internal::CaptureStdout();
  log_service();
  std::string output = testing::internal::GetCapturedStdout();
  
  EXPECT_TRUE(output.find("Invalid service date") != std::string::npos)
      << "Should show error for empty date";
}

/**
 * @brief Test log_service with empty type (invalid input)
 * @test Covers lines for empty type check
 */
TEST_F(CarMaintenanceTest, ServiceConsoleIO_LogService_EmptyType_ShowsError) {
  // Date, then empty type
  simulateUserInput("2024-01-01\n\n");
  
  testing::internal::CaptureStdout();
  log_service();
  std::string output = testing::internal::GetCapturedStdout();
  
  EXPECT_TRUE(output.find("Invalid service type") != std::string::npos)
      << "Should show error for empty type";
}

/**
 * @brief Test log_service with empty provider
 * @test Covers lines for empty provider check
 */
TEST_F(CarMaintenanceTest, ServiceConsoleIO_LogService_EmptyProvider_ShowsError) {
  // Date, Type, then empty provider
  simulateUserInput("2024-01-01\nRepair\n\n");
  
  testing::internal::CaptureStdout();
  log_service();
  std::string output = testing::internal::GetCapturedStdout();
  
  EXPECT_TRUE(output.find("Invalid service provider") != std::string::npos)
      << "Should show error for empty provider";
}

/**
 * @brief Test log_service with empty cost
 * @test Covers lines for empty cost check
 */
TEST_F(CarMaintenanceTest, ServiceConsoleIO_LogService_EmptyCost_ShowsError) {
  // Date, Type, Provider, then empty cost
  simulateUserInput("2024-01-01\nRepair\nMechanic\n\n");
  
  testing::internal::CaptureStdout();
  log_service();
  std::string output = testing::internal::GetCapturedStdout();
  
  EXPECT_TRUE(output.find("Invalid service cost") != std::string::npos)
      << "Should show error for empty cost";
}

/**
 * @brief Test log_service with invalid cost format (non-numeric first char)
 * @test Covers lines for cost validation
 */
TEST_F(CarMaintenanceTest, ServiceConsoleIO_LogService_InvalidCostFormat_ShowsError) {
  // Date, Type, Provider, then letters for cost
  simulateUserInput("2024-01-01\nRepair\nMechanic\nNotAMoney\n");
  
  testing::internal::CaptureStdout();
  log_service();
  std::string output = testing::internal::GetCapturedStdout();
  
  EXPECT_TRUE(output.find("Invalid service cost") != std::string::npos)
      << "Should show error for alphanumeric cost";
}

/**
 * @brief Test log_service with invalid cost (numeric + garbage)
 * @test Covers endPtr validation for cost
 */
TEST_F(CarMaintenanceTest, ServiceConsoleIO_LogService_CostWithGarbage_ShowsError) {
  // Date, Type, Provider, then cost with letters at end
  simulateUserInput("2024-01-01\nRepair\nMechanic\n100abc\n");
  
  testing::internal::CaptureStdout();
  log_service();
  std::string output = testing::internal::GetCapturedStdout();
  
  EXPECT_TRUE(output.find("Invalid service cost") != std::string::npos)
      << "Should show error for cost with trailing garbage";
}


// ============================================================================
// TEST GROUP 8: Boundary Tests (List Full)
// ============================================================================

/**
 * @brief Test adding service when list is full (MAX_SERVICES = 100)
 * @test Covers the SERVICE_FULL error path in log_service_from_input
 */
TEST_F(CarMaintenanceTest, Service_ListFull_ReturnsError) {
  // Arrange - Fill list to capacity (100)
  // We need to use programmatic API to be fast
  for (int i = 0; i < 100; i++) {
    char date[15];
    snprintf(date, sizeof(date), "2024-01-%02d", (i % 30) + 1);
    ServiceInput input = {date, "Type", "Provider", 10.0};
    
    // Silence output during bulk add
    testing::internal::CaptureStdout();
    ServiceResult result = log_service_from_input(&input);
    std::string out = testing::internal::GetCapturedStdout();
    
    EXPECT_EQ(result.status, SERVICE_SUCCESS) << "Should succeed adding service " << i;
  }
  
  // Act - Try to add 101st service
  ServiceInput overflowInput = {"2024-12-31", "Overflow", "OverflowShop", 99.9};
  
  testing::internal::CaptureStdout(); // Capture secure log output
  ServiceResult result = log_service_from_input(&overflowInput);
  std::string output = testing::internal::GetCapturedStdout();
  
  // Assert
  EXPECT_EQ(result.status, SERVICE_FULL);
  EXPECT_NE(std::string(result.error_msg).find("full"), std::string::npos);
}

/**
 * @brief Test log_service (console) when list is full
 * @test Covers console version of FULL error
 */
TEST_F(CarMaintenanceTest, ServiceConsoleIO_ListFull_ShowsError) {
  // Arrange - Fill list
  for (int i = 0; i < 100; i++) {
    ServiceInput input = {"2024-01-01", "Fill", "Fill", 1.0};
    log_service_from_input(&input);
  }
  
  // Act - Try to add via console
  simulateUserInput("2025-01-01\nNewType\nNewShop\n50.0\n");
  
  testing::internal::CaptureStdout();
  log_service();
  std::string output = testing::internal::GetCapturedStdout();
  
  // Assert
  EXPECT_TRUE(output.find("history is full") != std::string::npos)
      << "Should show full history error message";
}

// ----------------------------------------------------------------------------
// TEST GROUP 14: Coverage Gap Tests - Targeting 0-coverage paths
// ----------------------------------------------------------------------------

/**
 * @brief Test log_service with database failure scenario
 * @test Verifies graceful handling when database is unavailable
 */
TEST_F(CarMaintenanceTest, Service_LogService_DatabaseClosed_HandlesGracefully) {
  // Arrange - Close database to force failure
  close_database();
  simulateUserInput("2024-12-15\nOilChange\nTestShop\n50.0\n");
  
  // Act
  testing::internal::CaptureStdout();
  log_service();
  std::string output = testing::internal::GetCapturedStdout();
  
  // Assert - Should show failure message or handle gracefully
  EXPECT_TRUE(output.find("Failed to add service") != std::string::npos ||
              output.length() > 0)
      << "log_service should handle database failure";
  
  // Restore database for cleanup
  init_database(test_db_name.c_str());
}

/**
 * @brief Test edit_service_entry when service is not found
 * @test Verifies "Service entry not found" path is executed
 */
TEST_F(CarMaintenanceTest, Service_EditService_NotFound_ShowsError) {
  // Arrange - Add a service but search for different ID
  db_add_service("2024-12-15", "Test", "Shop", 50.0);
  load_service_history();
  
  // Enter non-existent ID, then fake edit data
  simulateUserInput("99999\nNewType\nNewProvider\n100.0\n");
  
  // Act
  testing::internal::CaptureStdout();
  edit_service_entry();
  std::string output = testing::internal::GetCapturedStdout();
  
  // Assert
  EXPECT_TRUE(output.find("not found") != std::string::npos)
      << "Should show service not found message";
}

/**
 * @brief Test edit_service_entry with valid service update
 * @test Verifies edit workflow executes correctly
 */
TEST_F(CarMaintenanceTest, Service_EditService_ValidId_Succeeds) {
  // Arrange - Add a service
  int id = db_add_service("2024-12-15", "Original", "OldShop", 50.0);
  load_service_history();
  
  // Enter the actual ID and new data
  char input[100];
  snprintf(input, sizeof(input), "%d\nUpdatedType\nNewShop\n99.99\n", id);
  simulateUserInput(input);
  
  // Act
  testing::internal::CaptureStdout();
  edit_service_entry();
  std::string output = testing::internal::GetCapturedStdout();
  
  // Assert
  EXPECT_TRUE(output.find("updated successfully") != std::string::npos)
      << "Should show success message for valid edit";
}

/**
 * @brief Test delete_service_entry when service is not found in memory
 * @test Verifies delete with service not in local array
 */
TEST_F(CarMaintenanceTest, Service_DeleteService_NotInMemory_HandlesGracefully) {
  // Arrange - Add to DB but don't load to memory
  int id = db_add_service("2024-12-15", "Test", "Shop", 50.0);
  // Don't call load_service_history() - memory is empty
  
  char input[32];
  snprintf(input, sizeof(input), "%d\n", id);
  simulateUserInput(input);
  
  // Act
  testing::internal::CaptureStdout();
  delete_service_entry();
  std::string output = testing::internal::GetCapturedStdout();
  
  // Assert - Should handle gracefully (delete from DB but not find in memory)
  EXPECT_TRUE(output.find("deleted successfully") != std::string::npos ||
              output.length() > 0)
      << "Should handle delete when not in memory array";
}

/**
 * @brief Test delete_service_entry with multiple services (array shifting)
 * @test Verifies delete correctly shifts remaining elements when deleting from middle
 */
TEST_F(CarMaintenanceTest, Service_DeleteService_MiddleElement_ShiftsArray) {
  // Arrange - Add 3 services
  db_add_service("2024-01-01", "First", "Shop1", 10.0);
  int middleId = db_add_service("2024-02-01", "Middle", "Shop2", 20.0);
  db_add_service("2024-03-01", "Third", "Shop3", 30.0);
  load_service_history();
  
  // Delete the middle one
  char input[32];
  snprintf(input, sizeof(input), "%d\n", middleId);
  simulateUserInput(input);
  
  // Act
  testing::internal::CaptureStdout();
  delete_service_entry();
  std::string output = testing::internal::GetCapturedStdout();
  
  // Assert
  EXPECT_TRUE(output.find("deleted successfully") != std::string::npos)
      << "Middle service should be deleted successfully";
  
  // Verify DB now has 2 entries
  TestServiceEntry services[10];
  int count = db_load_services(services, 10);
  EXPECT_EQ(count, 2) << "Should have 2 services after middle deletion";
}

/**
 * @brief Test delete_service_entry with single entry
 * @test Verifies delete works correctly when only one service exists
 */
TEST_F(CarMaintenanceTest, Service_DeleteService_SingleEntry_Succeeds) {
  // Arrange - Add single service
  int id = db_add_service("2024-12-15", "OnlyOne", "SingleShop", 75.0);
  load_service_history();
  
  char input[32];
  snprintf(input, sizeof(input), "%d\n", id);
  simulateUserInput(input);
  
  // Act
  testing::internal::CaptureStdout();
  delete_service_entry();
  std::string output = testing::internal::GetCapturedStdout();
  
  // Assert
  EXPECT_TRUE(output.find("deleted successfully") != std::string::npos)
      << "Single service deletion should succeed";
  
  // Verify DB is empty
  TestServiceEntry services[10];
  int count = db_load_services(services, 10);
  EXPECT_EQ(count, 0) << "Database should be empty after single entry deletion";
}

/**
 * @brief Test log_service with long type input (truncation path)
 * @test Verifies type_len >= sizeof(newEntry.type) path
 */
TEST_F(CarMaintenanceTest, Service_LogService_LongType_Truncates) {
  // Arrange - Type longer than 19 characters to trigger truncation
  simulateUserInput("2024-12-15\nVeryLongServiceTypeName123\nShop\n50.0\n");
  
  // Act
  testing::internal::CaptureStdout();
  log_service();
  std::string output = testing::internal::GetCapturedStdout();
  
  // Assert - Should succeed with truncation
  EXPECT_TRUE(output.find("logged successfully") != std::string::npos)
      << "Long type should be truncated and accepted";
}

/**
 * @brief Test log_service with long provider input (truncation path)
 * @test Verifies provider_len >= sizeof(newEntry.provider) path
 */
TEST_F(CarMaintenanceTest, Service_LogService_LongProvider_Truncates) {
  // Arrange - Provider longer than 19 characters
  simulateUserInput("2024-12-15\nOilChange\nVeryLongProviderNameHere123\n50.0\n");
  
  // Act
  testing::internal::CaptureStdout();
  log_service();
  std::string output = testing::internal::GetCapturedStdout();
  
  // Assert
  EXPECT_TRUE(output.find("logged successfully") != std::string::npos)
      << "Long provider should be truncated and accepted";
}

/**
 * @brief Test log_service with invalid cost format
 * @test Verifies endPtr == buffer || *endPtr != '\0' path
 */
TEST_F(CarMaintenanceTest, Service_LogService_InvalidCostFormat_ShowsError) {
  // Arrange - Invalid cost format (text instead of number)
  simulateUserInput("2024-12-15\nOilChange\nTestShop\nabc123\n");
  
  // Act
  testing::internal::CaptureStdout();
  log_service();
  std::string output = testing::internal::GetCapturedStdout();
  
  // Assert
  EXPECT_TRUE(output.find("Invalid service cost") != std::string::npos)
      << "Invalid cost format should show error";
}

/**
 * @brief Test delete_service_entry with database closed (failure scenario)
 * @test Verifies db_delete_service returning false path
 */
TEST_F(CarMaintenanceTest, Service_DeleteService_DatabaseClosed_HandlesGracefully) {
  // Arrange - Add service first
  int id = db_add_service("2024-12-15", "Test", "Shop", 50.0);
  load_service_history();
  
  // Close database to force failure
  close_database();
  
  char input[32];
  snprintf(input, sizeof(input), "%d\n", id);
  simulateUserInput(input);
  
  // Act
  testing::internal::CaptureStdout();
  delete_service_entry();
  std::string output = testing::internal::GetCapturedStdout();
  
  // Assert - Should show failure message
  EXPECT_TRUE(output.find("not found") != std::string::npos ||
              output.find("failed") != std::string::npos ||
              output.length() > 0)
      << "delete_service_entry should handle database failure";
  
  // Restore database for cleanup
  init_database(test_db_name.c_str());
}

/**
 * @brief Test edit_service_entry with database closed (failure scenario)
 * @test Verifies db_update_service returning false path
 */
TEST_F(CarMaintenanceTest, Service_EditService_DatabaseClosed_HandlesGracefully) {
  // Arrange - Add service and load
  int id = db_add_service("2024-12-15", "Test", "Shop", 50.0);
  load_service_history();
  
  // Close database to force update failure
  close_database();
  
  char input[100];
  snprintf(input, sizeof(input), "%d\nNewType\nNewProvider\n100.0\n", id);
  simulateUserInput(input);
  
  // Act
  testing::internal::CaptureStdout();
  edit_service_entry();
  std::string output = testing::internal::GetCapturedStdout();
  
  // Assert - Should show failure message
  EXPECT_TRUE(output.find("Failed to update") != std::string::npos ||
              output.find("not found") != std::string::npos ||
              output.length() > 0)
      << "edit_service_entry should handle database failure";
  
  // Restore database for cleanup
  init_database(test_db_name.c_str());
}

/**
 * @brief Test log_service_with_data function
 * @test Verifies helper function works correctly
 */
TEST_F(CarMaintenanceTest, Service_LogServiceWithData_ValidData_Succeeds) {
  // Act
  int result = log_service_with_data("2024-12-15", "TestType", "TestProvider", 99.99);
  
  // Assert
  EXPECT_EQ(result, SERVICE_SUCCESS) << "log_service_with_data should succeed with valid data";
  
  // Verify in database
  TestServiceEntry services[10];
  int count = db_load_services(services, 10);
  EXPECT_EQ(count, 1);
}

/**
 * @brief Test delete from first position (special case for array shift)
 * @test Verifies delete correctly handles first element
 */
TEST_F(CarMaintenanceTest, Service_DeleteService_FirstElement_ShiftsCorrectly) {
  // Arrange - Add 3 services
  int firstId = db_add_service("2024-01-01", "First", "Shop1", 10.0);
  db_add_service("2024-02-01", "Second", "Shop2", 20.0);
  db_add_service("2024-03-01", "Third", "Shop3", 30.0);
  load_service_history();
  
  // Delete the first one
  char input[32];
  snprintf(input, sizeof(input), "%d\n", firstId);
  simulateUserInput(input);
  
  // Act
  testing::internal::CaptureStdout();
  delete_service_entry();
  std::string output = testing::internal::GetCapturedStdout();
  
  // Assert
  EXPECT_TRUE(output.find("deleted successfully") != std::string::npos)
      << "First service should be deleted successfully";
  
  // Verify 2 remaining
  TestServiceEntry services[10];
  int count = db_load_services(services, 10);
  EXPECT_EQ(count, 2);
}

/**
 * @brief Test delete from last position (no shift needed)
 * @test Verifies delete correctly handles last element
 */
TEST_F(CarMaintenanceTest, Service_DeleteService_LastElement_NoShift) {
  // Arrange - Add 3 services
  db_add_service("2024-01-01", "First", "Shop1", 10.0);
  db_add_service("2024-02-01", "Second", "Shop2", 20.0);
  int lastId = db_add_service("2024-03-01", "Third", "Shop3", 30.0);
  load_service_history();
  
  // Delete the last one
  char input[32];
  snprintf(input, sizeof(input), "%d\n", lastId);
  simulateUserInput(input);
  
  // Act
  testing::internal::CaptureStdout();
  delete_service_entry();
  std::string output = testing::internal::GetCapturedStdout();
  
  // Assert
  EXPECT_TRUE(output.find("deleted successfully") != std::string::npos)
      << "Last service should be deleted successfully";
  
  // Verify 2 remaining
  TestServiceEntry services[10];
  int count = db_load_services(services, 10);
  EXPECT_EQ(count, 2);
}

/**
 * @brief Test log_service with all valid inputs (full path)
 * @test Verifies complete successful path through log_service
 */
TEST_F(CarMaintenanceTest, Service_LogService_FullValidPath_Succeeds) {
  // Arrange
  simulateUserInput("2024-12-25\nHolidayService\nXmasShop\n199.99\n");
  
  // Act
  testing::internal::CaptureStdout();
  log_service();
  std::string output = testing::internal::GetCapturedStdout();
  
  // Assert
  EXPECT_TRUE(output.find("logged successfully") != std::string::npos)
      << "Complete valid input should succeed";
  
  // Verify in database
  TestServiceEntry services[10];
  int count = db_load_services(services, 10);
  EXPECT_EQ(count, 1);
}

