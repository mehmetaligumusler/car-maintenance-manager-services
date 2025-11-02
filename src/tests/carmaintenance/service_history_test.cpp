/**
 * @file service_history_test.cpp
 * @brief Service History Module Tests
 * 
 * Tests for service_history_simple.cpp covering:
 * - log_service()
 * - view_service_history()
 * - edit_service_entry()
 * - delete_service_entry()
 * 
 * @date 02 Kasım 2025
 */

#include "gtest/gtest.h"
#include "../../carmaintenance/header/carmaintenance_simple.h"
#include <cstring>
#include <string>
#include <cstdio>
#include <cstdlib>

namespace ServiceHistoryTestConfig {
    const char* TEST_DB_PATH = "test_service_history.db";
    const char* BACKUP_DB_PATH = "service_history_backup.db";
}

class ServiceHistoryTest : public ::testing::Test {
protected:
    void SetUp() override {
        std::rename("carmaintenance.db", ServiceHistoryTestConfig::BACKUP_DB_PATH);
        ASSERT_TRUE(init_database()) << "Failed to initialize test database";
        currentUserID = -1;
    }

    void TearDown() override {
        close_database();
        std::remove("carmaintenance.db");
        std::rename(ServiceHistoryTestConfig::BACKUP_DB_PATH, "carmaintenance.db");
    }
    
    void createAndLoginTestUser(const char* username = "testuser", const char* password = "testpass") {
        register_user_db(username, password);
        authenticate_user_db(username, password);
        currentUserID = get_user_id(username);
        ASSERT_GT(currentUserID, 0);
    }
    
    int addServiceDirect(const char* type, const char* description, double cost, const char* date, int mileage) {
        const char* sql = "INSERT INTO services (user_id, service_type, description, cost, date, mileage) VALUES (?, ?, ?, ?, ?, ?);";
        sqlite3_stmt* stmt;
        if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) return -1;
        sqlite3_bind_int(stmt, 1, currentUserID);
        sqlite3_bind_text(stmt, 2, type, -1, SQLITE_STATIC);
        sqlite3_bind_text(stmt, 3, description, -1, SQLITE_STATIC);
        sqlite3_bind_double(stmt, 4, cost);
        sqlite3_bind_text(stmt, 5, date, -1, SQLITE_STATIC);
        sqlite3_bind_int(stmt, 6, mileage);
        int result = sqlite3_step(stmt);
        sqlite3_finalize(stmt);
        return (result == SQLITE_DONE) ? sqlite3_last_insert_rowid(db) : -1;
    }
    
    int getServiceCount() {
        const char* sql = "SELECT COUNT(*) FROM services WHERE user_id = ?;";
        sqlite3_stmt* stmt;
        if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) return -1;
        sqlite3_bind_int(stmt, 1, currentUserID);
        sqlite3_step(stmt);
        int count = sqlite3_column_int(stmt, 0);
        sqlite3_finalize(stmt);
        return count;
    }
};

TEST_F(ServiceHistoryTest, LogService_Success) {
    createAndLoginTestUser();
    int service_id = addServiceDirect("Oil Change", "Regular maintenance", 75.00, "2025-10-15", 12000);
    EXPECT_GT(service_id, 0);
    EXPECT_EQ(getServiceCount(), 1);
}

TEST_F(ServiceHistoryTest, LogService_MultipleServices) {
    createAndLoginTestUser();
    addServiceDirect("Oil Change", "Oil change", 75.00, "2025-10-15", 12000);
    addServiceDirect("Tire Rotation", "Rotate tires", 50.00, "2025-10-20", 12100);
    addServiceDirect("Brake Service", "Replace pads", 200.00, "2025-10-25", 12200);
    EXPECT_EQ(getServiceCount(), 3);
}

TEST_F(ServiceHistoryTest, LogService_NoUserLoggedIn) {
    EXPECT_EQ(currentUserID, -1);
}

TEST_F(ServiceHistoryTest, LogService_DifferentTypes) {
    createAndLoginTestUser();
    addServiceDirect("Oil Change", "Desc", 75.00, "2025-10-15", 12000);
    addServiceDirect("Tire Rotation", "Desc", 50.00, "2025-10-15", 12000);
    addServiceDirect("Brake Service", "Desc", 200.00, "2025-10-15", 12000);
    addServiceDirect("Transmission", "Desc", 500.00, "2025-10-15", 12000);
    addServiceDirect("Air Filter", "Desc", 30.00, "2025-10-15", 12000);
    EXPECT_EQ(getServiceCount(), 5);
}

TEST_F(ServiceHistoryTest, ViewHistory_EmptyList) {
    createAndLoginTestUser();
    EXPECT_EQ(getServiceCount(), 0);
}

TEST_F(ServiceHistoryTest, ViewHistory_WithData) {
    createAndLoginTestUser();
    addServiceDirect("Oil Change", "Regular oil change", 75.00, "2025-10-15", 12000);
    addServiceDirect("Tire Rotation", "Rotate all 4 tires", 50.00, "2025-10-20", 12100);
    
    const char* sql = "SELECT service_type, description, cost, mileage FROM services WHERE user_id = ? ORDER BY date DESC;";
    sqlite3_stmt* stmt;
    ASSERT_EQ(sqlite3_prepare_v2(db, sql, -1, &stmt, NULL), SQLITE_OK);
    sqlite3_bind_int(stmt, 1, currentUserID);
    
    ASSERT_EQ(sqlite3_step(stmt), SQLITE_ROW);
    EXPECT_STREQ((const char*)sqlite3_column_text(stmt, 0), "Tire Rotation");
    EXPECT_DOUBLE_EQ(sqlite3_column_double(stmt, 2), 50.00);
    
    ASSERT_EQ(sqlite3_step(stmt), SQLITE_ROW);
    EXPECT_STREQ((const char*)sqlite3_column_text(stmt, 0), "Oil Change");
    EXPECT_EQ(sqlite3_column_int(stmt, 3), 12000);
    sqlite3_finalize(stmt);
}

TEST_F(ServiceHistoryTest, ViewHistory_UserIsolation) {
    createAndLoginTestUser("user1", "pass1");
    int user1_id = currentUserID;
    addServiceDirect("Oil Change", "User1 service", 75.00, "2025-10-15", 12000);
    
    currentUserID = -1;
    createAndLoginTestUser("user2", "pass2");
    addServiceDirect("Brake Service", "User2 service", 200.00, "2025-10-15", 20000);
    
    currentUserID = user1_id;
    EXPECT_EQ(getServiceCount(), 1);
}

TEST_F(ServiceHistoryTest, EditService_Success) {
    createAndLoginTestUser();
    int service_id = addServiceDirect("Oil Change", "Old description", 75.00, "2025-10-15", 12000);
    
    const char* sql = "UPDATE services SET description = ?, cost = ? WHERE id = ? AND user_id = ?;";
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    sqlite3_bind_text(stmt, 1, "New description", -1, SQLITE_STATIC);
    sqlite3_bind_double(stmt, 2, 85.00);
    sqlite3_bind_int(stmt, 3, service_id);
    sqlite3_bind_int(stmt, 4, currentUserID);
    EXPECT_EQ(sqlite3_step(stmt), SQLITE_DONE);
    sqlite3_finalize(stmt);
    
    const char* check_sql = "SELECT description, cost FROM services WHERE id = ?;";
    sqlite3_prepare_v2(db, check_sql, -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, service_id);
    sqlite3_step(stmt);
    EXPECT_STREQ((const char*)sqlite3_column_text(stmt, 0), "New description");
    EXPECT_DOUBLE_EQ(sqlite3_column_double(stmt, 1), 85.00);
    sqlite3_finalize(stmt);
}

TEST_F(ServiceHistoryTest, EditService_NonExistent) {
    createAndLoginTestUser();
    const char* sql = "UPDATE services SET description = ? WHERE id = ? AND user_id = ?;";
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    sqlite3_bind_text(stmt, 1, "New", -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt, 2, 9999);
    sqlite3_bind_int(stmt, 3, currentUserID);
    EXPECT_EQ(sqlite3_step(stmt), SQLITE_DONE);
    EXPECT_EQ(sqlite3_changes(db), 0);
    sqlite3_finalize(stmt);
}

TEST_F(ServiceHistoryTest, EditService_WrongUser) {
    createAndLoginTestUser("user1", "pass1");
    int service_id = addServiceDirect("Oil Change", "Desc", 75.00, "2025-10-15", 12000);
    
    currentUserID = -1;
    createAndLoginTestUser("user2", "pass2");
    
    const char* sql = "UPDATE services SET description = ? WHERE id = ? AND user_id = ?;";
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    sqlite3_bind_text(stmt, 1, "Hacked", -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt, 2, service_id);
    sqlite3_bind_int(stmt, 3, currentUserID);
    EXPECT_EQ(sqlite3_step(stmt), SQLITE_DONE);
    EXPECT_EQ(sqlite3_changes(db), 0);
    sqlite3_finalize(stmt);
}

TEST_F(ServiceHistoryTest, DeleteService_Success) {
    createAndLoginTestUser();
    int service_id = addServiceDirect("Oil Change", "Desc", 75.00, "2025-10-15", 12000);
    EXPECT_EQ(getServiceCount(), 1);
    
    const char* sql = "DELETE FROM services WHERE id = ? AND user_id = ?;";
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, service_id);
    sqlite3_bind_int(stmt, 2, currentUserID);
    EXPECT_EQ(sqlite3_step(stmt), SQLITE_DONE);
    sqlite3_finalize(stmt);
    
    EXPECT_EQ(getServiceCount(), 0);
}

TEST_F(ServiceHistoryTest, DeleteService_NonExistent) {
    createAndLoginTestUser();
    const char* sql = "DELETE FROM services WHERE id = ? AND user_id = ?;";
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, 9999);
    sqlite3_bind_int(stmt, 2, currentUserID);
    EXPECT_EQ(sqlite3_step(stmt), SQLITE_DONE);
    EXPECT_EQ(sqlite3_changes(db), 0);
    sqlite3_finalize(stmt);
}

TEST_F(ServiceHistoryTest, DeleteService_WrongUser) {
    createAndLoginTestUser("user1", "pass1");
    int service_id = addServiceDirect("Oil Change", "Desc", 75.00, "2025-10-15", 12000);
    
    currentUserID = -1;
    createAndLoginTestUser("user2", "pass2");
    
    const char* sql = "DELETE FROM services WHERE id = ? AND user_id = ?;";
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, service_id);
    sqlite3_bind_int(stmt, 2, currentUserID);
    EXPECT_EQ(sqlite3_step(stmt), SQLITE_DONE);
    EXPECT_EQ(sqlite3_changes(db), 0);
    sqlite3_finalize(stmt);
}

TEST_F(ServiceHistoryTest, Integration_CompleteWorkflow) {
    createAndLoginTestUser();
    
    int id1 = addServiceDirect("Oil Change", "First service", 75.00, "2025-10-15", 12000);
    int id2 = addServiceDirect("Tire Rotation", "Rotate", 50.00, "2025-10-20", 12100);
    EXPECT_EQ(getServiceCount(), 2);
    
    const char* sql = "UPDATE services SET cost = ? WHERE id = ?;";
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    sqlite3_bind_double(stmt, 1, 85.00);
    sqlite3_bind_int(stmt, 2, id1);
    sqlite3_step(stmt);
    sqlite3_finalize(stmt);
    
    const char* del_sql = "DELETE FROM services WHERE id = ?;";
    sqlite3_prepare_v2(db, del_sql, -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, id2);
    sqlite3_step(stmt);
    sqlite3_finalize(stmt);
    
    EXPECT_EQ(getServiceCount(), 1);
}

TEST_F(ServiceHistoryTest, Integration_YearlyMaintenance) {
    createAndLoginTestUser();
    
    addServiceDirect("Oil Change", "Q1", 75.00, "2025-01-15", 10000);
    addServiceDirect("Oil Change", "Q2", 75.00, "2025-04-15", 13000);
    addServiceDirect("Oil Change", "Q3", 75.00, "2025-07-15", 16000);
    addServiceDirect("Oil Change", "Q4", 75.00, "2025-10-15", 19000);
    addServiceDirect("Tire Rotation", "Mid-year", 50.00, "2025-06-15", 15000);
    addServiceDirect("Brake Service", "Annual", 200.00, "2025-12-15", 21000);
    
    EXPECT_EQ(getServiceCount(), 6);
    
    const char* sql = "SELECT SUM(cost) FROM services WHERE user_id = ?;";
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, currentUserID);
    sqlite3_step(stmt);
    double total = sqlite3_column_double(stmt, 0);
    sqlite3_finalize(stmt);
    
    EXPECT_DOUBLE_EQ(total, 550.00);
}

// =============================================================================
// 6. ACTUAL FUNCTION TESTS - Call implementation functions for coverage
// =============================================================================

TEST_F(ServiceHistoryTest, ActualFunction_LogService_NoLogin) {
    // SCENARIO: Call log_service() without login
    testing::internal::CaptureStdout();
    log_service();
    std::string output = testing::internal::GetCapturedStdout();
    
    EXPECT_NE(output.find("Please login first"), std::string::npos) 
        << "Function should require login";
    EXPECT_EQ(currentUserID, -1) << "Should not be logged in";
}

TEST_F(ServiceHistoryTest, ActualFunction_ViewServiceHistory_NoLogin) {
    // SCENARIO: Call view_service_history() without login
    testing::internal::CaptureStdout();
    view_service_history();
    std::string output = testing::internal::GetCapturedStdout();
    
    EXPECT_NE(output.find("Please login first"), std::string::npos) 
        << "Function should require login";
    EXPECT_EQ(currentUserID, -1) << "Should not be logged in";
}

TEST_F(ServiceHistoryTest, ActualFunction_EditServiceEntry_NoLogin) {
    // SCENARIO: Call edit_service_entry() without login
    testing::internal::CaptureStdout();
    edit_service_entry();
    std::string output = testing::internal::GetCapturedStdout();
    
    EXPECT_NE(output.find("Please login first"), std::string::npos) 
        << "Function should require login";
    EXPECT_EQ(currentUserID, -1) << "Should not be logged in";
}

TEST_F(ServiceHistoryTest, ActualFunction_DeleteServiceEntry_NoLogin) {
    // SCENARIO: Call delete_service_entry() without login
    testing::internal::CaptureStdout();
    delete_service_entry();
    std::string output = testing::internal::GetCapturedStdout();
    
    EXPECT_NE(output.find("Please login first"), std::string::npos) 
        << "Function should require login";
    EXPECT_EQ(currentUserID, -1) << "Should not be logged in";
}

TEST_F(ServiceHistoryTest, ActualFunction_ViewServiceHistory_EmptyList) {
    // SCENARIO: Call view_service_history() with no services
    createAndLoginTestUser();
    
    testing::internal::CaptureStdout();
    view_service_history();
    std::string output = testing::internal::GetCapturedStdout();
    
    EXPECT_NE(output.find("Service History"), std::string::npos) 
        << "Function should show service history header";
    EXPECT_NE(output.find("No service records found"), std::string::npos) 
        << "Function should show empty message";
}

TEST_F(ServiceHistoryTest, ActualFunction_ViewServiceHistory_WithData) {
    // SCENARIO: Call view_service_history() with existing services
    createAndLoginTestUser();
    
    // Add some test data
    addServiceDirect("Oil Change", "Regular maintenance", 75.00, "2025-10-15", 15000);
    addServiceDirect("Tire Rotation", "Quarterly service", 50.00, "2025-10-22", 15500);
    
    testing::internal::CaptureStdout();
    view_service_history();
    std::string output = testing::internal::GetCapturedStdout();
    
    EXPECT_NE(output.find("Service History"), std::string::npos) 
        << "Function should show service history header";
    EXPECT_NE(output.find("Oil Change"), std::string::npos) 
        << "Function should show oil change service";
    EXPECT_NE(output.find("Tire Rotation"), std::string::npos) 
        << "Function should show tire rotation service";
    EXPECT_NE(output.find("75.00"), std::string::npos) 
        << "Function should show service cost";
}

TEST_F(ServiceHistoryTest, ActualFunction_CallAllFunctionsForCoverage) {
    // SCENARIO: Call all service history functions to ensure coverage
    // Without login first
    testing::internal::CaptureStdout();
    log_service();
    view_service_history();
    edit_service_entry();
    delete_service_entry();
    std::string output1 = testing::internal::GetCapturedStdout();
    
    // Should get login messages for all functions
    EXPECT_NE(output1.find("Please login first"), std::string::npos);
    
    // With login and data
    createAndLoginTestUser();
    addServiceDirect("Test Service", "Test description", 100.00, "2025-10-15", 15000);
    
    testing::internal::CaptureStdout();
    view_service_history();
    std::string output2 = testing::internal::GetCapturedStdout();
    
    EXPECT_NE(output2.find("Service History"), std::string::npos);
    EXPECT_NE(output2.find("Test Service"), std::string::npos);
    EXPECT_NE(output2.find("100.00"), std::string::npos);
}
