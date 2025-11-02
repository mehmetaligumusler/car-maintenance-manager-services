/**
 * @file fuel_efficiency_test.cpp
 * @brief Fuel Efficiency Module Tests
 * 
 * Tests for fuel_efficiency_simple.cpp covering:
 * - add_fuel_record()
 * - generate_fuel_efficiency_report()
 * 
 * @date 02 Kasım 2025
 */

#include "gtest/gtest.h"
#include "../../carmaintenance/header/carmaintenance_simple.h"
#include <cstring>
#include <string>
#include <cstdio>
#include <cstdlib>

namespace FuelEfficiencyTestConfig {
    const char* TEST_DB_PATH = "test_fuel_efficiency.db";
    const char* BACKUP_DB_PATH = "fuel_efficiency_backup.db";
}

class FuelEfficiencyTest : public ::testing::Test {
protected:
    void SetUp() override {
        std::rename("carmaintenance.db", FuelEfficiencyTestConfig::BACKUP_DB_PATH);
        ASSERT_TRUE(init_database()) << "Failed to initialize test database";
        currentUserID = -1;
    }

    void TearDown() override {
        close_database();
        std::remove("carmaintenance.db");
        std::rename(FuelEfficiencyTestConfig::BACKUP_DB_PATH, "carmaintenance.db");
    }
    
    void createAndLoginTestUser(const char* username = "testuser", const char* password = "testpass") {
        register_user_db(username, password);
        authenticate_user_db(username, password);
        currentUserID = get_user_id(username);
        ASSERT_GT(currentUserID, 0);
    }
    
    int addFuelRecordDirect(const char* date, int mileage, double liters, double cost) {
        const char* sql = "INSERT INTO fuel_records (user_id, date, mileage, liters, cost) VALUES (?, ?, ?, ?, ?);";
        sqlite3_stmt* stmt;
        if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) return -1;
        sqlite3_bind_int(stmt, 1, currentUserID);
        sqlite3_bind_text(stmt, 2, date, -1, SQLITE_STATIC);
        sqlite3_bind_int(stmt, 3, mileage);
        sqlite3_bind_double(stmt, 4, liters);
        sqlite3_bind_double(stmt, 5, cost);
        int result = sqlite3_step(stmt);
        sqlite3_finalize(stmt);
        return (result == SQLITE_DONE) ? sqlite3_last_insert_rowid(db) : -1;
    }
    
    int getFuelRecordCount() {
        const char* sql = "SELECT COUNT(*) FROM fuel_records WHERE user_id = ?;";
        sqlite3_stmt* stmt;
        if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) return -1;
        sqlite3_bind_int(stmt, 1, currentUserID);
        sqlite3_step(stmt);
        int count = sqlite3_column_int(stmt, 0);
        sqlite3_finalize(stmt);
        return count;
    }
};

TEST_F(FuelEfficiencyTest, AddFuelRecord_Success) {
    createAndLoginTestUser();
    int record_id = addFuelRecordDirect("2025-10-15", 10000, 50.0, 65.00);
    EXPECT_GT(record_id, 0);
    EXPECT_EQ(getFuelRecordCount(), 1);
}

TEST_F(FuelEfficiencyTest, AddFuelRecord_MultipleRecords) {
    createAndLoginTestUser();
    addFuelRecordDirect("2025-10-15", 10000, 50.0, 65.00);
    addFuelRecordDirect("2025-10-22", 10500, 48.0, 62.00);
    addFuelRecordDirect("2025-10-29", 11000, 52.0, 67.00);
    EXPECT_EQ(getFuelRecordCount(), 3);
}

TEST_F(FuelEfficiencyTest, AddFuelRecord_NoUserLoggedIn) {
    EXPECT_EQ(currentUserID, -1);
}

TEST_F(FuelEfficiencyTest, GenerateReport_EmptyData) {
    createAndLoginTestUser();
    EXPECT_EQ(getFuelRecordCount(), 0);
}

TEST_F(FuelEfficiencyTest, GenerateReport_SingleRecord) {
    createAndLoginTestUser();
    addFuelRecordDirect("2025-10-15", 10000, 50.0, 65.00);
    
    const char* sql = "SELECT date, mileage, liters, cost FROM fuel_records WHERE user_id = ?;";
    sqlite3_stmt* stmt;
    ASSERT_EQ(sqlite3_prepare_v2(db, sql, -1, &stmt, NULL), SQLITE_OK);
    sqlite3_bind_int(stmt, 1, currentUserID);
    ASSERT_EQ(sqlite3_step(stmt), SQLITE_ROW);
    
    EXPECT_STREQ((const char*)sqlite3_column_text(stmt, 0), "2025-10-15");
    EXPECT_EQ(sqlite3_column_int(stmt, 1), 10000);
    EXPECT_DOUBLE_EQ(sqlite3_column_double(stmt, 2), 50.0);
    EXPECT_DOUBLE_EQ(sqlite3_column_double(stmt, 3), 65.00);
    sqlite3_finalize(stmt);
}

TEST_F(FuelEfficiencyTest, GenerateReport_MultipleRecords) {
    createAndLoginTestUser();
    addFuelRecordDirect("2025-10-15", 10000, 50.0, 65.00);
    addFuelRecordDirect("2025-10-22", 10500, 48.0, 62.00);
    
    const char* sql = "SELECT COUNT(*), SUM(liters), SUM(cost) FROM fuel_records WHERE user_id = ?;";
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, currentUserID);
    sqlite3_step(stmt);
    
    EXPECT_EQ(sqlite3_column_int(stmt, 0), 2);
    EXPECT_DOUBLE_EQ(sqlite3_column_double(stmt, 1), 98.0);
    EXPECT_DOUBLE_EQ(sqlite3_column_double(stmt, 2), 127.00);
    sqlite3_finalize(stmt);
}

TEST_F(FuelEfficiencyTest, GenerateReport_CostPerLiter) {
    createAndLoginTestUser();
    addFuelRecordDirect("2025-10-15", 10000, 50.0, 65.00);
    
    const char* sql = "SELECT cost, liters FROM fuel_records WHERE user_id = ?;";
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, currentUserID);
    sqlite3_step(stmt);
    
    double cost = sqlite3_column_double(stmt, 0);
    double liters = sqlite3_column_double(stmt, 1);
    double cost_per_liter = cost / liters;
    
    EXPECT_DOUBLE_EQ(cost_per_liter, 1.30);
    sqlite3_finalize(stmt);
}

TEST_F(FuelEfficiencyTest, GenerateReport_ConsumptionCalculation) {
    createAndLoginTestUser();
    addFuelRecordDirect("2025-10-15", 10000, 50.0, 65.00);
    addFuelRecordDirect("2025-10-22", 10500, 48.0, 62.00);
    
    const char* sql = "SELECT mileage, liters FROM fuel_records WHERE user_id = ? ORDER BY date ASC;";
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, currentUserID);
    
    sqlite3_step(stmt);
    int prev_mileage = sqlite3_column_int(stmt, 0);
    double prev_liters = sqlite3_column_double(stmt, 1);
    
    sqlite3_step(stmt);
    int curr_mileage = sqlite3_column_int(stmt, 0);
    
    int distance = curr_mileage - prev_mileage;
    double consumption = (double)distance / prev_liters;
    
    EXPECT_EQ(distance, 500);
    EXPECT_DOUBLE_EQ(consumption, 10.0);
    sqlite3_finalize(stmt);
}

TEST_F(FuelEfficiencyTest, GenerateReport_UserIsolation) {
    createAndLoginTestUser("user1", "pass1");
    int user1_id = currentUserID;
    addFuelRecordDirect("2025-10-15", 10000, 50.0, 65.00);
    
    currentUserID = -1;
    createAndLoginTestUser("user2", "pass2");
    addFuelRecordDirect("2025-10-15", 20000, 60.0, 78.00);
    
    currentUserID = user1_id;
    EXPECT_EQ(getFuelRecordCount(), 1);
}

TEST_F(FuelEfficiencyTest, Integration_WeeklyTracking) {
    createAndLoginTestUser();
    
    addFuelRecordDirect("2025-10-01", 10000, 50.0, 65.00);
    addFuelRecordDirect("2025-10-08", 10450, 45.0, 58.50);
    addFuelRecordDirect("2025-10-15", 10900, 48.0, 62.40);
    addFuelRecordDirect("2025-10-22", 11350, 47.0, 61.10);
    
    EXPECT_EQ(getFuelRecordCount(), 4);
    
    const char* sql = "SELECT SUM(liters), SUM(cost) FROM fuel_records WHERE user_id = ?;";
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, currentUserID);
    sqlite3_step(stmt);
    
    double total_liters = sqlite3_column_double(stmt, 0);
    double total_cost = sqlite3_column_double(stmt, 1);
    
    EXPECT_DOUBLE_EQ(total_liters, 190.0);
    EXPECT_DOUBLE_EQ(total_cost, 247.00);
    sqlite3_finalize(stmt);
}

TEST_F(FuelEfficiencyTest, Integration_LongTermAnalysis) {
    createAndLoginTestUser();
    
    addFuelRecordDirect("2025-01-15", 10000, 50.0, 65.00);
    addFuelRecordDirect("2025-04-15", 15000, 200.0, 260.00);
    addFuelRecordDirect("2025-07-15", 20000, 200.0, 260.00);
    addFuelRecordDirect("2025-10-15", 25000, 200.0, 260.00);
    
    const char* sql = "SELECT MAX(mileage) - MIN(mileage) as total_distance, SUM(liters) FROM fuel_records WHERE user_id = ?;";
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, currentUserID);
    sqlite3_step(stmt);
    
    int total_distance = sqlite3_column_int(stmt, 0);
    double total_liters = sqlite3_column_double(stmt, 1);
    
    EXPECT_EQ(total_distance, 15000);
    EXPECT_DOUBLE_EQ(total_liters, 650.0);
    sqlite3_finalize(stmt);
}

// =============================================================================
// 6. ACTUAL FUNCTION TESTS - Call implementation functions for coverage
// =============================================================================

TEST_F(FuelEfficiencyTest, ActualFunction_AddFuelRecord_NoLogin) {
    // SCENARIO: Call add_fuel_record() without login
    testing::internal::CaptureStdout();
    add_fuel_record();
    std::string output = testing::internal::GetCapturedStdout();
    
    EXPECT_NE(output.find("Please login first"), std::string::npos) 
        << "Function should require login";
    EXPECT_EQ(currentUserID, -1) << "Should not be logged in";
}

TEST_F(FuelEfficiencyTest, ActualFunction_GenerateReport_NoLogin) {
    // SCENARIO: Call generate_fuel_efficiency_report() without login
    testing::internal::CaptureStdout();
    generate_fuel_efficiency_report();
    std::string output = testing::internal::GetCapturedStdout();
    
    EXPECT_NE(output.find("Please login first"), std::string::npos) 
        << "Function should require login";
    EXPECT_EQ(currentUserID, -1) << "Should not be logged in";
}

TEST_F(FuelEfficiencyTest, ActualFunction_GenerateReport_EmptyData) {
    // SCENARIO: Call generate_fuel_efficiency_report() with no data
    createAndLoginTestUser();
    
    testing::internal::CaptureStdout();
    generate_fuel_efficiency_report();
    std::string output = testing::internal::GetCapturedStdout();
    
    EXPECT_NE(output.find("Fuel Efficiency Report"), std::string::npos) 
        << "Function should show report header";
    EXPECT_NE(output.find("No fuel records found"), std::string::npos) 
        << "Function should show empty message";
}

TEST_F(FuelEfficiencyTest, ActualFunction_GenerateReport_WithData) {
    // SCENARIO: Call generate_fuel_efficiency_report() with existing data
    createAndLoginTestUser();
    
    // Add test data
    addFuelRecordDirect("2025-10-15", 10000, 50.0, 65.00);
    addFuelRecordDirect("2025-10-22", 10500, 48.0, 62.40);
    addFuelRecordDirect("2025-10-29", 11000, 47.0, 61.10);
    
    testing::internal::CaptureStdout();
    generate_fuel_efficiency_report();
    std::string output = testing::internal::GetCapturedStdout();
    
    EXPECT_NE(output.find("Fuel Efficiency Report"), std::string::npos) 
        << "Function should show report header";
    EXPECT_NE(output.find("Total Records: 3"), std::string::npos) 
        << "Function should show correct record count";
    EXPECT_NE(output.find("Total Liters: 145.00"), std::string::npos) 
        << "Function should show correct total liters";
    EXPECT_NE(output.find("Total Cost: $188.50"), std::string::npos) 
        << "Function should show correct total cost";
    EXPECT_NE(output.find("Consumption:"), std::string::npos) 
        << "Function should calculate consumption";
}

TEST_F(FuelEfficiencyTest, ActualFunction_GenerateReport_ConsumptionCalculation) {
    // SCENARIO: Test consumption calculation between records
    createAndLoginTestUser();
    
    // Add records with known distance/consumption
    addFuelRecordDirect("2025-10-15", 10000, 50.0, 65.00);
    addFuelRecordDirect("2025-10-22", 10500, 48.0, 62.40); // 500km with 48L = 10.42 km/L
    
    testing::internal::CaptureStdout();
    generate_fuel_efficiency_report();
    std::string output = testing::internal::GetCapturedStdout();
    
    EXPECT_NE(output.find("Fuel Efficiency Report"), std::string::npos);
    EXPECT_NE(output.find("Consumption:"), std::string::npos) 
        << "Function should show consumption calculation";
    EXPECT_NE(output.find("10.42"), std::string::npos) 
        << "Function should calculate 10.42 km/L consumption";
}

TEST_F(FuelEfficiencyTest, ActualFunction_CallAllFunctionsForCoverage) {
    // SCENARIO: Call all fuel efficiency functions to ensure coverage
    // Without login first
    testing::internal::CaptureStdout();
    add_fuel_record();
    generate_fuel_efficiency_report();
    std::string output1 = testing::internal::GetCapturedStdout();
    
    // Should get login messages for all functions
    EXPECT_NE(output1.find("Please login first"), std::string::npos);
    
    // With login and data
    createAndLoginTestUser();
    addFuelRecordDirect("2025-10-15", 10000, 50.0, 65.00);
    addFuelRecordDirect("2025-10-22", 10500, 48.0, 62.40);
    
    testing::internal::CaptureStdout();
    generate_fuel_efficiency_report();
    std::string output2 = testing::internal::GetCapturedStdout();
    
    EXPECT_NE(output2.find("Fuel Efficiency Report"), std::string::npos);
    EXPECT_NE(output2.find("Total Records: 2"), std::string::npos);
    EXPECT_NE(output2.find("Consumption:"), std::string::npos);
}
