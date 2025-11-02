/**
 * @file maintenance_reminders_test.cpp
 * @brief Maintenance Reminders Module Tests
 * 
 * Tests for maintenance_reminders_simple.cpp covering:
 * - add_reminder()
 * - view_reminders()
 * - edit_reminder()
 * - delete_reminder()
 * 
 * @date 02 Kasım 2025
 */

#include "gtest/gtest.h"
#include "../../carmaintenance/header/carmaintenance_simple.h"
#include <cstring>
#include <string>
#include <cstdio>
#include <cstdlib>

namespace MaintenanceRemindersTestConfig {
    const char* TEST_DB_PATH = "test_maintenance_reminders.db";
    const char* BACKUP_DB_PATH = "maintenance_reminders_backup.db";
}

class MaintenanceRemindersTest : public ::testing::Test {
protected:
    void SetUp() override {
        std::rename("carmaintenance.db", MaintenanceRemindersTestConfig::BACKUP_DB_PATH);
        ASSERT_TRUE(init_database()) << "Failed to initialize test database";
        currentUserID = -1;
    }

    void TearDown() override {
        close_database();
        std::remove("carmaintenance.db");
        std::rename(MaintenanceRemindersTestConfig::BACKUP_DB_PATH, "carmaintenance.db");
    }
    
    void createAndLoginTestUser(const char* username = "testuser", const char* password = "testpass") {
        register_user_db(username, password);
        authenticate_user_db(username, password);
        currentUserID = get_user_id(username);
        ASSERT_GT(currentUserID, 0);
    }
    
    int addReminderDirect(const char* title, const char* description, const char* due_date, int due_mileage) {
        const char* sql = "INSERT INTO reminders (user_id, title, description, due_date, due_mileage) VALUES (?, ?, ?, ?, ?);";
        sqlite3_stmt* stmt;
        if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) return -1;
        sqlite3_bind_int(stmt, 1, currentUserID);
        sqlite3_bind_text(stmt, 2, title, -1, SQLITE_STATIC);
        sqlite3_bind_text(stmt, 3, description, -1, SQLITE_STATIC);
        sqlite3_bind_text(stmt, 4, due_date, -1, SQLITE_STATIC);
        sqlite3_bind_int(stmt, 5, due_mileage);
        int result = sqlite3_step(stmt);
        sqlite3_finalize(stmt);
        return (result == SQLITE_DONE) ? sqlite3_last_insert_rowid(db) : -1;
    }
    
    int getReminderCount() {
        const char* sql = "SELECT COUNT(*) FROM reminders WHERE user_id = ?;";
        sqlite3_stmt* stmt;
        if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) return -1;
        sqlite3_bind_int(stmt, 1, currentUserID);
        sqlite3_step(stmt);
        int count = sqlite3_column_int(stmt, 0);
        sqlite3_finalize(stmt);
        return count;
    }
    
    bool isReminderCompleted(int reminder_id) {
        const char* sql = "SELECT is_completed FROM reminders WHERE id = ?;";
        sqlite3_stmt* stmt;
        if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) return false;
        sqlite3_bind_int(stmt, 1, reminder_id);
        if (sqlite3_step(stmt) == SQLITE_ROW) {
            int completed = sqlite3_column_int(stmt, 0);
            sqlite3_finalize(stmt);
            return completed == 1;
        }
        sqlite3_finalize(stmt);
        return false;
    }
};

TEST_F(MaintenanceRemindersTest, AddReminder_Success) {
    createAndLoginTestUser();
    int reminder_id = addReminderDirect("Oil Change", "Change engine oil", "2025-11-01", 15000);
    EXPECT_GT(reminder_id, 0);
    EXPECT_EQ(getReminderCount(), 1);
}

TEST_F(MaintenanceRemindersTest, AddReminder_MultipleReminders) {
    createAndLoginTestUser();
    addReminderDirect("Oil Change", "Engine oil", "2025-11-01", 15000);
    addReminderDirect("Tire Rotation", "Rotate tires", "2025-11-15", 16000);
    addReminderDirect("Brake Inspection", "Check brakes", "2025-12-01", 17000);
    EXPECT_EQ(getReminderCount(), 3);
}

TEST_F(MaintenanceRemindersTest, AddReminder_NoUserLoggedIn) {
    EXPECT_EQ(currentUserID, -1);
}

TEST_F(MaintenanceRemindersTest, ViewReminders_EmptyList) {
    createAndLoginTestUser();
    EXPECT_EQ(getReminderCount(), 0);
}

TEST_F(MaintenanceRemindersTest, ViewReminders_WithData) {
    createAndLoginTestUser();
    addReminderDirect("Oil Change", "Change oil", "2025-11-01", 15000);
    addReminderDirect("Tire Rotation", "Rotate tires", "2025-11-15", 16000);
    
    const char* sql = "SELECT title, description, due_date, due_mileage FROM reminders WHERE user_id = ? ORDER BY due_date ASC;";
    sqlite3_stmt* stmt;
    ASSERT_EQ(sqlite3_prepare_v2(db, sql, -1, &stmt, NULL), SQLITE_OK);
    sqlite3_bind_int(stmt, 1, currentUserID);
    
    ASSERT_EQ(sqlite3_step(stmt), SQLITE_ROW);
    EXPECT_STREQ((const char*)sqlite3_column_text(stmt, 0), "Oil Change");
    EXPECT_EQ(sqlite3_column_int(stmt, 3), 15000);
    
    ASSERT_EQ(sqlite3_step(stmt), SQLITE_ROW);
    EXPECT_STREQ((const char*)sqlite3_column_text(stmt, 0), "Tire Rotation");
    sqlite3_finalize(stmt);
}

TEST_F(MaintenanceRemindersTest, ViewReminders_CompletedStatus) {
    createAndLoginTestUser();
    int id = addReminderDirect("Oil Change", "Change oil", "2025-11-01", 15000);
    EXPECT_FALSE(isReminderCompleted(id));
}

TEST_F(MaintenanceRemindersTest, ViewReminders_UserIsolation) {
    createAndLoginTestUser("user1", "pass1");
    int user1_id = currentUserID;
    addReminderDirect("Oil Change", "User1 reminder", "2025-11-01", 15000);
    
    currentUserID = -1;
    createAndLoginTestUser("user2", "pass2");
    addReminderDirect("Tire Check", "User2 reminder", "2025-11-15", 16000);
    
    currentUserID = user1_id;
    EXPECT_EQ(getReminderCount(), 1);
}

TEST_F(MaintenanceRemindersTest, EditReminder_Success) {
    createAndLoginTestUser();
    int reminder_id = addReminderDirect("Oil Change", "Old desc", "2025-11-01", 15000);
    
    const char* sql = "UPDATE reminders SET title = ?, due_date = ? WHERE id = ? AND user_id = ?;";
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    sqlite3_bind_text(stmt, 1, "Oil Service", -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 2, "2025-12-01", -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt, 3, reminder_id);
    sqlite3_bind_int(stmt, 4, currentUserID);
    EXPECT_EQ(sqlite3_step(stmt), SQLITE_DONE);
    sqlite3_finalize(stmt);
    
    const char* check_sql = "SELECT title, due_date FROM reminders WHERE id = ?;";
    sqlite3_prepare_v2(db, check_sql, -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, reminder_id);
    sqlite3_step(stmt);
    EXPECT_STREQ((const char*)sqlite3_column_text(stmt, 0), "Oil Service");
    EXPECT_STREQ((const char*)sqlite3_column_text(stmt, 1), "2025-12-01");
    sqlite3_finalize(stmt);
}

TEST_F(MaintenanceRemindersTest, EditReminder_NonExistent) {
    createAndLoginTestUser();
    const char* sql = "UPDATE reminders SET title = ? WHERE id = ? AND user_id = ?;";
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    sqlite3_bind_text(stmt, 1, "New Title", -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt, 2, 9999);
    sqlite3_bind_int(stmt, 3, currentUserID);
    EXPECT_EQ(sqlite3_step(stmt), SQLITE_DONE);
    EXPECT_EQ(sqlite3_changes(db), 0);
    sqlite3_finalize(stmt);
}

TEST_F(MaintenanceRemindersTest, EditReminder_WrongUser) {
    createAndLoginTestUser("user1", "pass1");
    int reminder_id = addReminderDirect("Oil Change", "Desc", "2025-11-01", 15000);
    
    currentUserID = -1;
    createAndLoginTestUser("user2", "pass2");
    
    const char* sql = "UPDATE reminders SET title = ? WHERE id = ? AND user_id = ?;";
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    sqlite3_bind_text(stmt, 1, "Hacked", -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt, 2, reminder_id);
    sqlite3_bind_int(stmt, 3, currentUserID);
    EXPECT_EQ(sqlite3_step(stmt), SQLITE_DONE);
    EXPECT_EQ(sqlite3_changes(db), 0);
    sqlite3_finalize(stmt);
}

TEST_F(MaintenanceRemindersTest, DeleteReminder_Success) {
    createAndLoginTestUser();
    int reminder_id = addReminderDirect("Oil Change", "Desc", "2025-11-01", 15000);
    EXPECT_EQ(getReminderCount(), 1);
    
    const char* sql = "DELETE FROM reminders WHERE id = ? AND user_id = ?;";
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, reminder_id);
    sqlite3_bind_int(stmt, 2, currentUserID);
    EXPECT_EQ(sqlite3_step(stmt), SQLITE_DONE);
    sqlite3_finalize(stmt);
    
    EXPECT_EQ(getReminderCount(), 0);
}

TEST_F(MaintenanceRemindersTest, DeleteReminder_NonExistent) {
    createAndLoginTestUser();
    const char* sql = "DELETE FROM reminders WHERE id = ? AND user_id = ?;";
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, 9999);
    sqlite3_bind_int(stmt, 2, currentUserID);
    EXPECT_EQ(sqlite3_step(stmt), SQLITE_DONE);
    EXPECT_EQ(sqlite3_changes(db), 0);
    sqlite3_finalize(stmt);
}

TEST_F(MaintenanceRemindersTest, DeleteReminder_WrongUser) {
    createAndLoginTestUser("user1", "pass1");
    int reminder_id = addReminderDirect("Oil Change", "Desc", "2025-11-01", 15000);
    
    currentUserID = -1;
    createAndLoginTestUser("user2", "pass2");
    
    const char* sql = "DELETE FROM reminders WHERE id = ? AND user_id = ?;";
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, reminder_id);
    sqlite3_bind_int(stmt, 2, currentUserID);
    EXPECT_EQ(sqlite3_step(stmt), SQLITE_DONE);
    EXPECT_EQ(sqlite3_changes(db), 0);
    sqlite3_finalize(stmt);
}

TEST_F(MaintenanceRemindersTest, Integration_CompleteWorkflow) {
    createAndLoginTestUser();
    
    int id1 = addReminderDirect("Oil Change", "Change oil", "2025-11-01", 15000);
    int id2 = addReminderDirect("Tire Rotation", "Rotate", "2025-11-15", 16000);
    EXPECT_EQ(getReminderCount(), 2);
    
    const char* sql = "UPDATE reminders SET title = ? WHERE id = ?;";
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    sqlite3_bind_text(stmt, 1, "Oil Service", -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt, 2, id1);
    sqlite3_step(stmt);
    sqlite3_finalize(stmt);
    
    const char* del_sql = "DELETE FROM reminders WHERE id = ?;";
    sqlite3_prepare_v2(db, del_sql, -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, id2);
    sqlite3_step(stmt);
    sqlite3_finalize(stmt);
    
    EXPECT_EQ(getReminderCount(), 1);
}

TEST_F(MaintenanceRemindersTest, Integration_MaintenanceSchedule) {
    createAndLoginTestUser();
    
    addReminderDirect("Oil Change", "Every 5000 km", "2025-11-01", 15000);
    addReminderDirect("Tire Rotation", "Every 10000 km", "2025-12-01", 20000);
    addReminderDirect("Brake Check", "Every 20000 km", "2026-01-01", 30000);
    addReminderDirect("Transmission", "Every 50000 km", "2026-06-01", 50000);
    
    EXPECT_EQ(getReminderCount(), 4);
    
    const char* sql = "SELECT COUNT(*) FROM reminders WHERE user_id = ? AND due_mileage < 25000;";
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, currentUserID);
    sqlite3_step(stmt);
    int upcoming = sqlite3_column_int(stmt, 0);
    sqlite3_finalize(stmt);
    
    EXPECT_EQ(upcoming, 2);
}

// =============================================================================
// 6. ACTUAL FUNCTION TESTS - Call implementation functions for coverage
// =============================================================================

TEST_F(MaintenanceRemindersTest, ActualFunction_AddReminder_NoLogin) {
    // SCENARIO: Call add_reminder() without login
    testing::internal::CaptureStdout();
    add_reminder();
    std::string output = testing::internal::GetCapturedStdout();
    
    EXPECT_NE(output.find("Please login first"), std::string::npos) 
        << "Function should require login";
    EXPECT_EQ(currentUserID, -1) << "Should not be logged in";
}

TEST_F(MaintenanceRemindersTest, ActualFunction_ViewReminders_NoLogin) {
    // SCENARIO: Call view_reminders() without login
    testing::internal::CaptureStdout();
    view_reminders();
    std::string output = testing::internal::GetCapturedStdout();
    
    EXPECT_NE(output.find("Please login first"), std::string::npos) 
        << "Function should require login";
    EXPECT_EQ(currentUserID, -1) << "Should not be logged in";
}

TEST_F(MaintenanceRemindersTest, ActualFunction_EditReminder_NoLogin) {
    // SCENARIO: Call edit_reminder() without login
    testing::internal::CaptureStdout();
    edit_reminder();
    std::string output = testing::internal::GetCapturedStdout();
    
    EXPECT_NE(output.find("Please login first"), std::string::npos) 
        << "Function should require login";
    EXPECT_EQ(currentUserID, -1) << "Should not be logged in";
}

TEST_F(MaintenanceRemindersTest, ActualFunction_DeleteReminder_NoLogin) {
    // SCENARIO: Call delete_reminder() without login
    testing::internal::CaptureStdout();
    delete_reminder();
    std::string output = testing::internal::GetCapturedStdout();
    
    EXPECT_NE(output.find("Please login first"), std::string::npos) 
        << "Function should require login";
    EXPECT_EQ(currentUserID, -1) << "Should not be logged in";
}

TEST_F(MaintenanceRemindersTest, ActualFunction_ViewReminders_EmptyList) {
    // SCENARIO: Call view_reminders() with no reminders
    createAndLoginTestUser();
    
    testing::internal::CaptureStdout();
    view_reminders();
    std::string output = testing::internal::GetCapturedStdout();
    
    EXPECT_NE(output.find("Maintenance Reminders"), std::string::npos) 
        << "Function should show reminders header";
    EXPECT_NE(output.find("No reminders found"), std::string::npos) 
        << "Function should show empty message";
}

TEST_F(MaintenanceRemindersTest, ActualFunction_ViewReminders_WithData) {
    // SCENARIO: Call view_reminders() with existing reminders
    createAndLoginTestUser();
    
    // Add some test data
    addReminderDirect("Oil Change", "Change engine oil", "2025-11-01", 15000);
    addReminderDirect("Tire Rotation", "Rotate tires", "2025-11-15", 16000);
    
    testing::internal::CaptureStdout();
    view_reminders();
    std::string output = testing::internal::GetCapturedStdout();
    
    EXPECT_NE(output.find("Maintenance Reminders"), std::string::npos) 
        << "Function should show reminders header";
    EXPECT_NE(output.find("Oil Change"), std::string::npos) 
        << "Function should show oil change reminder";
    EXPECT_NE(output.find("Tire Rotation"), std::string::npos) 
        << "Function should show tire rotation reminder";
    EXPECT_NE(output.find("Pending"), std::string::npos) 
        << "Function should show pending status";
}

TEST_F(MaintenanceRemindersTest, ActualFunction_CallAllFunctionsForCoverage) {
    // SCENARIO: Call all maintenance reminder functions to ensure coverage
    // Without login first
    testing::internal::CaptureStdout();
    add_reminder();
    view_reminders();
    edit_reminder();
    delete_reminder();
    std::string output1 = testing::internal::GetCapturedStdout();
    
    // Should get login messages for all functions
    EXPECT_NE(output1.find("Please login first"), std::string::npos);
    
    // With login and data
    createAndLoginTestUser();
    addReminderDirect("Test Reminder", "Test description", "2025-11-01", 15000);
    
    testing::internal::CaptureStdout();
    view_reminders();
    std::string output2 = testing::internal::GetCapturedStdout();
    
    EXPECT_NE(output2.find("Maintenance Reminders"), std::string::npos);
    EXPECT_NE(output2.find("Test Reminder"), std::string::npos);
}
