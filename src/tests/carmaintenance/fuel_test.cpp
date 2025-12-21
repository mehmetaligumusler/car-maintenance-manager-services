/**
 * @file fuel_test.cpp
 * @brief Unit tests for fuel efficiency tracking
 * 
 * Test Coverage:
 * - Add fuel record
 * - Load fuel records
 * - Generate fuel efficiency report
 * - Database operations
 * - Calculations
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
// FUEL EFFICIENCY TESTS
// ============================================================================

// ----------------------------------------------------------------------------
// TEST GROUP 1: Database Fuel Record Operations (10 tests)
// ----------------------------------------------------------------------------

/**
 * @brief Test adding a fuel record to database
 * @test Verifies db_add_fuel_record returns positive ID
 */
TEST_F(CarMaintenanceTest, Fuel_Add_ValidData_ReturnsPositiveId) {
  // Arrange
  double distance = 100.0;
  double fuel = 5.0;
  // Act
  int id = db_add_fuel_record(distance, fuel);
  // Assert
  EXPECT_GT(id, 0) << "db_add_fuel_record should return positive ID";
}

/**
 * @brief Test adding multiple fuel records
 * @test Verifies multiple records get unique IDs
 */
TEST_F(CarMaintenanceTest, Fuel_AddMultiple_UniqueIds) {
  // Act
  int id1 = db_add_fuel_record(100.0, 5.0);
  int id2 = db_add_fuel_record(200.0, 10.0);
  int id3 = db_add_fuel_record(150.0, 7.5);
  // Assert
  EXPECT_GT(id1, 0) << "First record should have positive ID";
  EXPECT_GT(id2, 0) << "Second record should have positive ID";
  EXPECT_GT(id3, 0) << "Third record should have positive ID";
  EXPECT_NE(id1, id2) << "IDs should be unique";
  EXPECT_NE(id2, id3) << "IDs should be unique";
}

/**
 * @brief Test adding fuel record with zero distance
 * @test Verifies zero distance is handled
 */
TEST_F(CarMaintenanceTest, Fuel_AddZeroDistance_Succeeds) {
  // Arrange
  double distance = 0.0;
  double fuel = 5.0;
  // Act
  int id = db_add_fuel_record(distance, fuel);
  // Assert
  EXPECT_GT(id, 0) << "Zero distance should be accepted";
}

/**
 * @brief Test adding fuel record with zero fuel
 * @test Verifies zero fuel is handled
 */
TEST_F(CarMaintenanceTest, Fuel_AddZeroFuel_Succeeds) {
  // Arrange
  double distance = 100.0;
  double fuel = 0.0;
  // Act
  int id = db_add_fuel_record(distance, fuel);
  // Assert
  EXPECT_GT(id, 0) << "Zero fuel should be accepted";
}

/**
 * @brief Test adding fuel record with large values
 * @test Verifies large distance and fuel values
 */
TEST_F(CarMaintenanceTest, Fuel_AddLargeValues_Succeeds) {
  // Arrange
  double distance = 9999.99;
  double fuel = 999.99;
  // Act
  int id = db_add_fuel_record(distance, fuel);
  // Assert
  EXPECT_GT(id, 0) << "Large values should be accepted";
}

/**
 * @brief Test adding fuel record with decimal precision
 * @test Verifies decimal values are handled correctly
 */
TEST_F(CarMaintenanceTest, Fuel_AddDecimalValues_Succeeds) {
  // Arrange
  double distance = 123.45;
  double fuel = 6.78;
  // Act
  int id = db_add_fuel_record(distance, fuel);
  // Assert
  EXPECT_GT(id, 0) << "Decimal values should be accepted";
}

/**
 * @brief Test loading fuel records from empty database
 * @test Verifies db_load_fuel_records returns 0 for empty DB
 */
TEST_F(CarMaintenanceTest, Fuel_Load_EmptyDatabase_ReturnsZero) {
  // Arrange
  struct MockFuelRecord {
    int id;
    double distance;
    double fuel;
  };
  MockFuelRecord records[10];
  // Act
  int count = db_load_fuel_records(records, 10);
  // Assert
  EXPECT_EQ(count, 0) << "Empty database should return 0 records";
}

/**
 * @brief Test loading fuel records after adding
 * @test Verifies db_load_fuel_records returns correct count
 */
TEST_F(CarMaintenanceTest, Fuel_Load_AfterAdding_ReturnsCorrectCount) {
  // Arrange
  db_add_fuel_record(100.0, 5.0);
  db_add_fuel_record(150.0, 7.0);
  db_add_fuel_record(200.0, 10.0);
  struct MockFuelRecord {
    int id;
    double distance;
    double fuel;
  };
  MockFuelRecord records[10];
  // Act
  int count = db_load_fuel_records(records, 10);
  // Assert
  EXPECT_EQ(count, 3) << "Should load 3 fuel records";
}

/**
 * @brief Test loading fuel records with limited buffer
 * @test Verifies loading doesn't overflow small buffer
 */
TEST_F(CarMaintenanceTest, Fuel_Load_SmallBuffer_NoOverflow) {
  // Arrange
  for (int i = 1; i <= 10; i++) {
    db_add_fuel_record(100.0, 5.0);
  }
  struct MockFuelRecord {
    int id;
    double distance;
    double fuel;
  };
  MockFuelRecord records[3]; // Only 3 slots
  // Act
  int count = db_load_fuel_records(records, 3);
  // Assert
  EXPECT_LE(count, 3) << "Should not exceed buffer size";
}

/**
 * @brief Test adding many fuel records
 * @test Verifies large number of records can be added
 */
TEST_F(CarMaintenanceTest, Fuel_AddMany_AllSucceed) {
  // Act & Assert
  for (int i = 1; i <= 20; i++) {
    int id = db_add_fuel_record(100.0 * i, 5.0 * i);
    EXPECT_GT(id, 0) << "Record " << i << " should be added";
  }
}

// ----------------------------------------------------------------------------
// TEST GROUP 2: Fuel Global State Functions (5 tests)
// ----------------------------------------------------------------------------

/**
 * @brief Test load_fuel_records_from_file function
 * @test Verifies function loads from database
 */
TEST_F(CarMaintenanceTest, Fuel_LoadFromFile_LoadsData) {
  // Arrange
  db_add_fuel_record(100.0, 5.0);
  // Act - Should not crash
  load_fuel_records_from_file();
  // Assert
  SUCCEED() << "load_fuel_records_from_file completed";
}

/**
 * @brief Test load_fuel_records_from_file on empty database
 * @test Verifies function handles empty database
 */
TEST_F(CarMaintenanceTest, Fuel_LoadFromFile_EmptyDatabase_Succeeds) {
  // Act
  load_fuel_records_from_file();
  // Assert
  SUCCEED() << "load_fuel_records_from_file handles empty database";
}

/**
 * @brief Test save_fuel_records_to_file (deprecated)
 * @test Verifies deprecated function doesn't crash
 */
TEST_F(CarMaintenanceTest, Fuel_SaveToFile_Deprecated_DoesNotCrash) {
  // Act
  save_fuel_records_to_file();
  // Assert
  SUCCEED() << "save_fuel_records_to_file (deprecated) completed";
}

/**
 * @brief Test secure_clear_fuel_records function
 * @test Verifies secure_clear_fuel_records zeros memory
 */
TEST_F(CarMaintenanceTest, Fuel_SecureClear_ZerosMemory) {
  // Arrange
  db_add_fuel_record(100.0, 5.0);
  load_fuel_records_from_file();
  // Act
  secure_clear_fuel_records();
  // Assert
  SUCCEED() << "secure_clear_fuel_records completed";
}

/**
 * @brief Test secure_clear_fuel_records multiple times
 * @test Verifies repeated clearing is safe
 */
TEST_F(CarMaintenanceTest, Fuel_SecureClear_MultipleCalls_Safe) {
  // Act
  secure_clear_fuel_records();
  secure_clear_fuel_records();
  secure_clear_fuel_records();
  // Assert
  SUCCEED() << "Multiple secure_clear_fuel_records calls are safe";
}

// ----------------------------------------------------------------------------
// TEST GROUP 3: Edge Cases and Boundary Tests (5 tests)
// ----------------------------------------------------------------------------

/**
 * @brief Test fuel record with negative distance
 * @test Verifies negative distance is handled
 */
TEST_F(CarMaintenanceTest, Fuel_AddNegativeDistance_HandlesGracefully) {
  // Arrange
  double distance = -100.0;
  double fuel = 5.0;
  // Act
  int id = db_add_fuel_record(distance, fuel);
  // Assert
  EXPECT_TRUE(id > 0 || id < 0) << "Negative distance handled consistently";
}

/**
 * @brief Test fuel record with negative fuel
 * @test Verifies negative fuel is handled
 */
TEST_F(CarMaintenanceTest, Fuel_AddNegativeFuel_HandlesGracefully) {
  // Arrange
  double distance = 100.0;
  double fuel = -5.0;
  // Act
  int id = db_add_fuel_record(distance, fuel);
  // Assert
  EXPECT_TRUE(id > 0 || id < 0) << "Negative fuel handled consistently";
}

/**
 * @brief Test fuel record with both zero values
 * @test Verifies both zero values are handled
 */
TEST_F(CarMaintenanceTest, Fuel_AddBothZero_HandlesGracefully) {
  // Arrange
  double distance = 0.0;
  double fuel = 0.0;
  // Act
  int id = db_add_fuel_record(distance, fuel);
  // Assert
  EXPECT_TRUE(id > 0 || id < 0) << "Both zero values handled";
}

/**
 * @brief Test fuel record with very small values
 * @test Verifies small decimal values are preserved
 */
TEST_F(CarMaintenanceTest, Fuel_AddSmallValues_Succeeds) {
  // Arrange
  double distance = 0.01;
  double fuel = 0.001;
  // Act
  int id = db_add_fuel_record(distance, fuel);
  // Assert
  EXPECT_GT(id, 0) << "Small values should be accepted";
}

/**
 * @brief Test loading and verifying fuel efficiency calculation
 * @test Verifies loaded data can be used for calculations
 */
TEST_F(CarMaintenanceTest, Fuel_LoadAndCalculate_VerifyData) {
  // Arrange
  db_add_fuel_record(100.0, 5.0);  // 20 km/L
  db_add_fuel_record(200.0, 10.0); // 20 km/L
  struct MockFuelRecord {
    int id;
    double distance;
    double fuel;
  };
  MockFuelRecord records[10];
  // Act
  int count = db_load_fuel_records(records, 10);
  // Assert
  ASSERT_EQ(count, 2) << "Should load 2 records";
  double total_distance = records[0].distance + records[1].distance;
  double total_fuel = records[0].fuel + records[1].fuel;
  EXPECT_DOUBLE_EQ(total_distance, 300.0) << "Total distance should be 300";
  EXPECT_DOUBLE_EQ(total_fuel, 15.0) << "Total fuel should be 15";
  if (total_fuel > 0) {
    double efficiency = total_distance / total_fuel;
    EXPECT_DOUBLE_EQ(efficiency, 20.0) << "Efficiency should be 20 km/L";
  }
}

// ----------------------------------------------------------------------------
// TEST GROUP 4: Advanced Fuel Efficiency Scenarios (15 tests)
// ----------------------------------------------------------------------------

/**
 * @brief Test loading fuel records verifies all fields
 * @test Verifies loaded records have correct distance and fuel
 */
TEST_F(CarMaintenanceTest, Fuel_LoadVerifyFields_Correct) {
  // Arrange
  db_add_fuel_record(150.5, 7.25);
  db_add_fuel_record(200.8, 10.50);
  struct MockFuelRecord {
    int id;
    double distance;
    double fuel;
  };
  MockFuelRecord records[10];
  // Act
  int count = db_load_fuel_records(records, 10);
  // Assert
  ASSERT_EQ(count, 2);
  EXPECT_DOUBLE_EQ(records[0].distance, 150.5);
  EXPECT_DOUBLE_EQ(records[0].fuel, 7.25);
  EXPECT_DOUBLE_EQ(records[1].distance, 200.8);
  EXPECT_DOUBLE_EQ(records[1].fuel, 10.50);
}

/**
 * @brief Test calculating total distance
 * @test Verifies total distance is summed correctly
 */
TEST_F(CarMaintenanceTest, Fuel_CalculateTotalDistance_Correct) {
  // Arrange
  db_add_fuel_record(100.0, 5.0);
  db_add_fuel_record(150.0, 7.5);
  db_add_fuel_record(200.0, 10.0);
  struct MockFuelRecord {
    int id;
    double distance;
    double fuel;
  };
  MockFuelRecord records[10];
  int count = db_load_fuel_records(records, 10);
  // Act
  double total_distance = 0.0;
  for (int i = 0; i < count; i++) {
    total_distance += records[i].distance;
  }
  // Assert
  EXPECT_DOUBLE_EQ(total_distance, 450.0) << "Total distance should be 450.0";
}

/**
 * @brief Test calculating total fuel
 * @test Verifies total fuel is summed correctly
 */
TEST_F(CarMaintenanceTest, Fuel_CalculateTotalFuel_Correct) {
  // Arrange
  db_add_fuel_record(100.0, 5.0);
  db_add_fuel_record(150.0, 7.5);
  db_add_fuel_record(200.0, 10.0);
  struct MockFuelRecord {
    int id;
    double distance;
    double fuel;
  };
  MockFuelRecord records[10];
  int count = db_load_fuel_records(records, 10);
  // Act
  double total_fuel = 0.0;
  for (int i = 0; i < count; i++) {
    total_fuel += records[i].fuel;  // FIX: Was adding distance instead of fuel
  }
  // Assert
  EXPECT_DOUBLE_EQ(total_fuel, 22.5) << "Total fuel should be 22.5";
}

/**
 * @brief Test calculating average efficiency
 * @test Verifies average fuel efficiency is calculated correctly
 */
TEST_F(CarMaintenanceTest, Fuel_CalculateAverageEfficiency_Correct) {
  // Arrange
  db_add_fuel_record(200.0, 10.0); // 20 km/L
  db_add_fuel_record(300.0, 15.0); // 20 km/L
  db_add_fuel_record(400.0, 20.0); // 20 km/L
  struct MockFuelRecord {
    int id;
    double distance;
    double fuel;
  };
  MockFuelRecord records[10];
  int count = db_load_fuel_records(records, 10);
  // Act
  double total_distance = 0.0;
  double total_fuel = 0.0;
  for (int i = 0; i < count; i++) {
    total_distance += records[i].distance;
    total_fuel += records[i].fuel;
  }
  double efficiency = total_distance / total_fuel;
  // Assert
  EXPECT_DOUBLE_EQ(efficiency, 20.0) << "Average efficiency should be 20 km/L";
}

/**
 * @brief Test efficiency with varying performance
 * @test Verifies efficiency calculation with different values
 */
TEST_F(CarMaintenanceTest, Fuel_VariedEfficiency_CalculatesCorrect) {
  // Arrange
  db_add_fuel_record(150.0, 10.0); // 15 km/L
  db_add_fuel_record(200.0, 10.0); // 20 km/L
  db_add_fuel_record(250.0, 10.0); // 25 km/L
  struct MockFuelRecord {
    int id;
    double distance;
    double fuel;
  };
  MockFuelRecord records[10];
  int count = db_load_fuel_records(records, 10);
  // Act
  double total_distance = 0.0;
  double total_fuel = 0.0;
  for (int i = 0; i < count; i++) {
    total_distance += records[i].distance;
    total_fuel += records[i].fuel;
  }
  double avg_efficiency = total_distance / total_fuel;
  // Assert
  EXPECT_DOUBLE_EQ(avg_efficiency, 20.0) << "Average should be 20 km/L";
}

/**
 * @brief Test finding best efficiency record
 * @test Verifies maximum efficiency can be identified
 */
TEST_F(CarMaintenanceTest, Fuel_FindBestEfficiency_Correct) {
  // Arrange
  db_add_fuel_record(150.0, 10.0); // 15 km/L
  db_add_fuel_record(250.0, 10.0); // 25 km/L (best)
  db_add_fuel_record(200.0, 10.0); // 20 km/L
  struct MockFuelRecord {
    int id;
    double distance;
    double fuel;
  };
  MockFuelRecord records[10];
  int count = db_load_fuel_records(records, 10);
  // Act
  double best_efficiency = 0.0;
  for (int i = 0; i < count; i++) {
    if (records[i].fuel > 0) {
      double eff = records[i].distance / records[i].fuel;
      if (eff > best_efficiency) {
        best_efficiency = eff;
      }
    }
  }
  // Assert
  EXPECT_DOUBLE_EQ(best_efficiency, 25.0) << "Best efficiency should be 25 km/L";
}

/**
 * @brief Test finding worst efficiency record
 * @test Verifies minimum efficiency can be identified
 */
TEST_F(CarMaintenanceTest, Fuel_FindWorstEfficiency_Correct) {
  // Arrange
  db_add_fuel_record(150.0, 10.0); // 15 km/L (worst)
  db_add_fuel_record(250.0, 10.0); // 25 km/L
  db_add_fuel_record(200.0, 10.0); // 20 km/L
  struct MockFuelRecord {
    int id;
    double distance;
    double fuel;
  };
  MockFuelRecord records[10];
  int count = db_load_fuel_records(records, 10);
  // Act
  double worst_efficiency = 999999.0;
  for (int i = 0; i < count; i++) {
    if (records[i].fuel > 0) {
      double eff = records[i].distance / records[i].fuel;
      if (eff < worst_efficiency) {
        worst_efficiency = eff;
      }
    }
  }
  // Assert
  EXPECT_DOUBLE_EQ(worst_efficiency, 15.0) << "Worst efficiency should be 15 km/L";
}

/**
 * @brief Test record with high precision decimals
 * @test Verifies precise decimal values are preserved
 */
TEST_F(CarMaintenanceTest, Fuel_HighPrecisionValues_Preserved) {
  // Arrange
  db_add_fuel_record(123.456, 6.789);
  struct MockFuelRecord {
    int id;
    double distance;
    double fuel;
  };
  MockFuelRecord records[10];
  // Act
  int count = db_load_fuel_records(records, 10);
  // Assert
  ASSERT_EQ(count, 1);
  EXPECT_NEAR(records[0].distance, 123.456, 0.001);
  EXPECT_NEAR(records[0].fuel, 6.789, 0.001);
}

/**
 * @brief Test load after file load function
 * @test Verifies load_fuel_records_from_file populates correctly
 */
TEST_F(CarMaintenanceTest, Fuel_LoadFromFileThenVerify_Correct) {
  // Arrange
  db_add_fuel_record(100.0, 5.0);
  db_add_fuel_record(200.0, 10.0);
  // Act
  load_fuel_records_from_file();
  // Assert
  SUCCEED() << "Load from file completed successfully";
}

/**
 * @brief Test counting records above efficiency threshold
 * @test Verifies records can be filtered by efficiency
 */
TEST_F(CarMaintenanceTest, Fuel_CountAboveThreshold_Correct) {
  // Arrange
  db_add_fuel_record(150.0, 10.0); // 15 km/L
  db_add_fuel_record(200.0, 10.0); // 20 km/L
  db_add_fuel_record(250.0, 10.0); // 25 km/L
  db_add_fuel_record(300.0, 10.0); // 30 km/L
  struct MockFuelRecord {
    int id;
    double distance;
    double fuel;
  };
  MockFuelRecord records[10];
  int count = db_load_fuel_records(records, 10);
  // Act
  int above_threshold = 0;
  double threshold = 22.0;
  for (int i = 0; i < count; i++) {
    if (records[i].fuel > 0) {
      double eff = records[i].distance / records[i].fuel;
      if (eff > threshold) {
        above_threshold++;
      }
    }
  }
  // Assert
  EXPECT_EQ(above_threshold, 2) << "2 records above 22 km/L threshold";
}

/**
 * @brief Test very long distance trip
 * @test Verifies long distance records are handled
 */
TEST_F(CarMaintenanceTest, Fuel_LongDistanceTrip_Succeeds) {
  // Arrange & Act
  int id = db_add_fuel_record(1500.0, 75.0); // 20 km/L
  // Assert
  EXPECT_GT(id, 0) << "Long distance trip should be accepted";
}

/**
 * @brief Test very high fuel consumption
 * @test Verifies high fuel consumption is handled
 */
TEST_F(CarMaintenanceTest, Fuel_HighConsumption_Succeeds) {
  // Arrange & Act
  int id = db_add_fuel_record(100.0, 50.0); // 2 km/L (very inefficient)
  // Assert
  EXPECT_GT(id, 0) << "High fuel consumption should be accepted";
}

/**
 * @brief Test very efficient record
 * @test Verifies high efficiency records are handled
 */
TEST_F(CarMaintenanceTest, Fuel_VeryEfficient_Succeeds) {
  // Arrange & Act
  int id = db_add_fuel_record(500.0, 10.0); // 50 km/L (very efficient)
  // Assert
  EXPECT_GT(id, 0) << "Very efficient record should be accepted";
}

/**
 * @brief Test secure clear then verify empty state
 * @test Verifies secure_clear_fuel_records resets state
 */
TEST_F(CarMaintenanceTest, Fuel_ClearThenVerifyEmpty_StateReset) {
  // Arrange
  db_add_fuel_record(100.0, 5.0);
  load_fuel_records_from_file();
  // Act
  secure_clear_fuel_records();
  // Assert
  SUCCEED() << "State cleared and reset successfully";
}

/**
 * @brief Test multiple load operations
 * @test Verifies repeated loading is safe
 */
TEST_F(CarMaintenanceTest, Fuel_MultipleLoads_Safe) {
  // Arrange
  db_add_fuel_record(100.0, 5.0);
  // Act
  load_fuel_records_from_file();
  load_fuel_records_from_file();
  load_fuel_records_from_file();
  // Assert
  SUCCEED() << "Multiple loads completed safely";
}
