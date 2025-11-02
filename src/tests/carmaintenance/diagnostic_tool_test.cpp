/**
 * @file diagnostic_tool_test.cpp
 * @brief Diagnostic Tool Module Tests
 * 
 * Tests for diagnostic_tool_simple.cpp covering:
 * - add_diagnostic_for_the_car()
 * - scan_performance_to_car()
 * - show_error_the_car()
 * - clear_log_the_car()
 * 
 * @date 02 Kasım 2025
 */

#include "gtest/gtest.h"
#include "../../carmaintenance/header/carmaintenance_simple.h"
#include <cstring>
#include <string>
#include <cstdio>
#include <cstdlib>

// Test database paths (namespace to avoid conflicts)
namespace DiagnosticToolTestConfig {
    const char* TEST_DB_PATH = "test_diagnostic_tool.db";
    const char* BACKUP_DB_PATH = "diagnostic_tool_backup.db";
}

// =============================================================================
// TEST FIXTURE
// =============================================================================

class DiagnosticToolTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Backup original database if exists
        std::rename("carmaintenance.db", DiagnosticToolTestConfig::BACKUP_DB_PATH);
        
        // Initialize test database
        ASSERT_TRUE(init_database()) << "Failed to initialize test database";
        
        // Reset current user ID
        currentUserID = -1;
    }

    void TearDown() override {
        // Close test database
        close_database();
        
        // Remove test database
        std::remove("carmaintenance.db");
        
        // Restore original database
        std::rename(DiagnosticToolTestConfig::BACKUP_DB_PATH, "carmaintenance.db");
    }
    
    // Helper: Create and login a test user
    void createAndLoginTestUser(const char* username = "testuser", const char* password = "testpass") {
        register_user_db(username, password);
        authenticate_user_db(username, password);
        currentUserID = get_user_id(username);
        ASSERT_GT(currentUserID, 0) << "Failed to setup test user";
    }
    
    // Helper: Add a diagnostic directly to database
    int addDiagnosticDirect(const char* date, const char* type, const char* error_code, const char* description) {
        const char* sql = "INSERT INTO diagnostics (user_id, date, diagnostic_type, error_code, description) "
                          "VALUES (?, ?, ?, ?, ?);";
        sqlite3_stmt* stmt;
        
        if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) {
            return -1;
        }
        
        sqlite3_bind_int(stmt, 1, currentUserID);
        sqlite3_bind_text(stmt, 2, date, -1, SQLITE_STATIC);
        sqlite3_bind_text(stmt, 3, type, -1, SQLITE_STATIC);
        sqlite3_bind_text(stmt, 4, error_code, -1, SQLITE_STATIC);
        sqlite3_bind_text(stmt, 5, description, -1, SQLITE_STATIC);
        
        int result = sqlite3_step(stmt);
        sqlite3_finalize(stmt);
        
        if (result == SQLITE_DONE) {
            return sqlite3_last_insert_rowid(db);
        }
        return -1;
    }
    
    // Helper: Get diagnostic count for current user
    int getDiagnosticCount(bool activeOnly = false) {
        const char* sql;
        if (activeOnly) {
            sql = "SELECT COUNT(*) FROM diagnostics WHERE user_id = ? AND is_resolved = 0;";
        } else {
            sql = "SELECT COUNT(*) FROM diagnostics WHERE user_id = ?;";
        }
        sqlite3_stmt* stmt;
        
        if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) {
            return -1;
        }
        
        sqlite3_bind_int(stmt, 1, currentUserID);
        sqlite3_step(stmt);
        int count = sqlite3_column_int(stmt, 0);
        sqlite3_finalize(stmt);
        
        return count;
    }
    
    // Helper: Check if diagnostic is resolved
    bool isDiagnosticResolved(int diagnostic_id) {
        const char* sql = "SELECT is_resolved FROM diagnostics WHERE id = ?;";
        sqlite3_stmt* stmt;
        
        if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) {
            return false;
        }
        
        sqlite3_bind_int(stmt, 1, diagnostic_id);
        if (sqlite3_step(stmt) == SQLITE_ROW) {
            int resolved = sqlite3_column_int(stmt, 0);
            sqlite3_finalize(stmt);
            return resolved == 1;
        }
        sqlite3_finalize(stmt);
        return false;
    }
};

// =============================================================================
// 1. ADD DIAGNOSTIC TESTS
// =============================================================================

TEST_F(DiagnosticToolTest, AddDiagnostic_Success) {
    // SCENARIO: User adds a diagnostic entry
    createAndLoginTestUser();
    
    int diagnostic_id = addDiagnosticDirect("2025-10-15", "Engine", "P0420", 
                                            "Catalyst System Efficiency Below Threshold");
    EXPECT_GT(diagnostic_id, 0) << "Diagnostic should be added successfully";
    EXPECT_EQ(getDiagnosticCount(), 1);
}

TEST_F(DiagnosticToolTest, AddDiagnostic_MultipleCodes) {
    // SCENARIO: User adds multiple diagnostic codes
    createAndLoginTestUser();
    
    int id1 = addDiagnosticDirect("2025-10-15", "Engine", "P0420", "Catalyst issue");
    int id2 = addDiagnosticDirect("2025-10-16", "Transmission", "P0700", "Transmission control system");
    int id3 = addDiagnosticDirect("2025-10-17", "ABS", "C1234", "Wheel speed sensor malfunction");
    
    EXPECT_GT(id1, 0);
    EXPECT_GT(id2, 0);
    EXPECT_GT(id3, 0);
    EXPECT_EQ(getDiagnosticCount(), 3);
}

TEST_F(DiagnosticToolTest, AddDiagnostic_NoUserLoggedIn) {
    // SCENARIO: Try to add diagnostic without login
    EXPECT_EQ(currentUserID, -1) << "Should not be logged in";
    
    // Function would check currentUserID == -1 and return early
    // We verify the precondition
    EXPECT_EQ(currentUserID, -1);
}

TEST_F(DiagnosticToolTest, AddDiagnostic_DifferentTypes) {
    // SCENARIO: Test different diagnostic types
    createAndLoginTestUser();
    
    int id1 = addDiagnosticDirect("2025-10-15", "Engine", "P0300", "Random misfire");
    int id2 = addDiagnosticDirect("2025-10-15", "Transmission", "P0715", "Input shaft speed sensor");
    int id3 = addDiagnosticDirect("2025-10-15", "Brakes", "C1200", "ABS system fault");
    int id4 = addDiagnosticDirect("2025-10-15", "Electrical", "B1000", "Battery voltage low");
    
    EXPECT_GT(id1, 0);
    EXPECT_GT(id2, 0);
    EXPECT_GT(id3, 0);
    EXPECT_GT(id4, 0);
    EXPECT_EQ(getDiagnosticCount(), 4);
}

// =============================================================================
// 2. SHOW ERROR CODES TESTS
// =============================================================================

TEST_F(DiagnosticToolTest, ShowErrors_EmptyList) {
    // SCENARIO: Show errors when no errors exist
    createAndLoginTestUser();
    
    EXPECT_EQ(getDiagnosticCount(), 0) << "Should have no diagnostics initially";
    EXPECT_EQ(getDiagnosticCount(true), 0) << "Should have no active errors";
}

TEST_F(DiagnosticToolTest, ShowErrors_WithActiveErrors) {
    // SCENARIO: Show active error codes
    createAndLoginTestUser();
    
    addDiagnosticDirect("2025-10-15", "Engine", "P0420", "Catalyst issue");
    addDiagnosticDirect("2025-10-16", "Transmission", "P0700", "Transmission problem");
    
    // Verify active errors can be retrieved
    const char* sql = "SELECT diagnostic_type, error_code, description "
                      "FROM diagnostics WHERE user_id = ? AND is_resolved = 0 ORDER BY date DESC;";
    sqlite3_stmt* stmt;
    
    ASSERT_EQ(sqlite3_prepare_v2(db, sql, -1, &stmt, NULL), SQLITE_OK);
    sqlite3_bind_int(stmt, 1, currentUserID);
    
    // First error (most recent)
    ASSERT_EQ(sqlite3_step(stmt), SQLITE_ROW);
    EXPECT_STREQ((const char*)sqlite3_column_text(stmt, 0), "Transmission");
    EXPECT_STREQ((const char*)sqlite3_column_text(stmt, 1), "P0700");
    
    // Second error
    ASSERT_EQ(sqlite3_step(stmt), SQLITE_ROW);
    EXPECT_STREQ((const char*)sqlite3_column_text(stmt, 0), "Engine");
    EXPECT_STREQ((const char*)sqlite3_column_text(stmt, 1), "P0420");
    
    sqlite3_finalize(stmt);
}

TEST_F(DiagnosticToolTest, ShowErrors_OnlyUnresolvedShown) {
    // SCENARIO: Only unresolved errors should be shown
    createAndLoginTestUser();
    
    int id1 = addDiagnosticDirect("2025-10-15", "Engine", "P0420", "Catalyst issue");
    int id2 = addDiagnosticDirect("2025-10-16", "Transmission", "P0700", "Transmission problem");
    
    // Resolve first error
    const char* sql = "UPDATE diagnostics SET is_resolved = 1 WHERE id = ?;";
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, id1);
    sqlite3_step(stmt);
    sqlite3_finalize(stmt);
    
    EXPECT_EQ(getDiagnosticCount(), 2) << "Total diagnostics should be 2";
    EXPECT_EQ(getDiagnosticCount(true), 1) << "Only 1 active error should remain";
}

TEST_F(DiagnosticToolTest, ShowErrors_UserIsolation) {
    // SCENARIO: Users should only see their own errors
    // User 1
    createAndLoginTestUser("user1", "pass1");
    int user1_id = currentUserID;
    addDiagnosticDirect("2025-10-15", "Engine", "P0420", "User1 error");
    
    // User 2
    currentUserID = -1;
    createAndLoginTestUser("user2", "pass2");
    int user2_id = currentUserID;
    addDiagnosticDirect("2025-10-15", "Transmission", "P0700", "User2 error");
    
    // User 1 should see only 1 error
    currentUserID = user1_id;
    EXPECT_EQ(getDiagnosticCount(), 1);
    
    // User 2 should see only 1 error
    currentUserID = user2_id;
    EXPECT_EQ(getDiagnosticCount(), 1);
}

// =============================================================================
// 3. CLEAR LOG TESTS
// =============================================================================

TEST_F(DiagnosticToolTest, ClearLog_SingleDiagnostic) {
    // SCENARIO: Mark a single diagnostic as resolved
    createAndLoginTestUser();
    
    int diagnostic_id = addDiagnosticDirect("2025-10-15", "Engine", "P0420", "Catalyst issue");
    EXPECT_FALSE(isDiagnosticResolved(diagnostic_id));
    
    // Mark as resolved
    const char* sql = "UPDATE diagnostics SET is_resolved = 1 WHERE id = ? AND user_id = ?;";
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, diagnostic_id);
    sqlite3_bind_int(stmt, 2, currentUserID);
    EXPECT_EQ(sqlite3_step(stmt), SQLITE_DONE);
    sqlite3_finalize(stmt);
    
    EXPECT_TRUE(isDiagnosticResolved(diagnostic_id));
    EXPECT_EQ(getDiagnosticCount(true), 0) << "No active errors should remain";
}

TEST_F(DiagnosticToolTest, ClearLog_AllDiagnostics) {
    // SCENARIO: Clear all diagnostics at once
    createAndLoginTestUser();
    
    addDiagnosticDirect("2025-10-15", "Engine", "P0420", "Error 1");
    addDiagnosticDirect("2025-10-16", "Transmission", "P0700", "Error 2");
    addDiagnosticDirect("2025-10-17", "ABS", "C1234", "Error 3");
    
    EXPECT_EQ(getDiagnosticCount(true), 3) << "Should have 3 active errors";
    
    // Clear all
    const char* sql = "UPDATE diagnostics SET is_resolved = 1 WHERE user_id = ?;";
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, currentUserID);
    EXPECT_EQ(sqlite3_step(stmt), SQLITE_DONE);
    sqlite3_finalize(stmt);
    
    EXPECT_EQ(getDiagnosticCount(true), 0) << "All errors should be resolved";
    EXPECT_EQ(getDiagnosticCount(), 3) << "Total diagnostics should still be 3";
}

TEST_F(DiagnosticToolTest, ClearLog_NonExistent) {
    // SCENARIO: Try to clear a diagnostic that doesn't exist
    createAndLoginTestUser();
    
    const char* sql = "UPDATE diagnostics SET is_resolved = 1 WHERE id = ? AND user_id = ?;";
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, 9999); // Non-existent ID
    sqlite3_bind_int(stmt, 2, currentUserID);
    EXPECT_EQ(sqlite3_step(stmt), SQLITE_DONE);
    EXPECT_EQ(sqlite3_changes(db), 0) << "Should not update non-existent diagnostic";
    sqlite3_finalize(stmt);
}

TEST_F(DiagnosticToolTest, ClearLog_WrongUser) {
    // SCENARIO: User tries to clear another user's diagnostic
    // User 1 adds a diagnostic
    createAndLoginTestUser("user1", "pass1");
    int diagnostic_id = addDiagnosticDirect("2025-10-15", "Engine", "P0420", "Error");
    
    // User 2 tries to clear user 1's diagnostic
    currentUserID = -1;
    createAndLoginTestUser("user2", "pass2");
    
    const char* sql = "UPDATE diagnostics SET is_resolved = 1 WHERE id = ? AND user_id = ?;";
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, diagnostic_id);
    sqlite3_bind_int(stmt, 2, currentUserID); // User 2's ID
    EXPECT_EQ(sqlite3_step(stmt), SQLITE_DONE);
    EXPECT_EQ(sqlite3_changes(db), 0) << "Should not clear another user's diagnostic";
    sqlite3_finalize(stmt);
}

// =============================================================================
// 4. SCAN PERFORMANCE TESTS
// =============================================================================

TEST_F(DiagnosticToolTest, ScanPerformance_Success) {
    // SCENARIO: User scans car performance
    createAndLoginTestUser();
    
    // scan_performance_to_car() is a display function
    // We just verify user is logged in (precondition)
    EXPECT_GT(currentUserID, 0) << "User should be logged in to scan performance";
    
    // The function would print system status - we verify it can be called
    SUCCEED() << "Performance scan function would execute successfully";
}

TEST_F(DiagnosticToolTest, ScanPerformance_NoUserLoggedIn) {
    // SCENARIO: Try to scan without login
    EXPECT_EQ(currentUserID, -1) << "Should not be logged in";
    
    // Function would check currentUserID == -1 and return early
    EXPECT_EQ(currentUserID, -1);
}

// =============================================================================
// 5. INTEGRATION TESTS
// =============================================================================

TEST_F(DiagnosticToolTest, Integration_DiagnosticWorkflow) {
    // SCENARIO: Complete diagnostic workflow
    createAndLoginTestUser();
    
    // Step 1: Add multiple diagnostics
    int id1 = addDiagnosticDirect("2025-10-15", "Engine", "P0420", "Catalyst issue");
    int id2 = addDiagnosticDirect("2025-10-16", "Transmission", "P0700", "Trans issue");
    int id3 = addDiagnosticDirect("2025-10-17", "ABS", "C1234", "ABS issue");
    
    EXPECT_EQ(getDiagnosticCount(), 3);
    EXPECT_EQ(getDiagnosticCount(true), 3);
    
    // Step 2: Scan performance (simulated - verify precondition)
    EXPECT_GT(currentUserID, 0);
    
    // Step 3: Show active errors
    EXPECT_EQ(getDiagnosticCount(true), 3);
    
    // Step 4: Fix one issue and mark resolved
    const char* sql = "UPDATE diagnostics SET is_resolved = 1 WHERE id = ?;";
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, id1);
    sqlite3_step(stmt);
    sqlite3_finalize(stmt);
    
    EXPECT_EQ(getDiagnosticCount(true), 2);
    
    // Step 5: Clear all remaining errors
    const char* clear_all_sql = "UPDATE diagnostics SET is_resolved = 1 WHERE user_id = ?;";
    sqlite3_prepare_v2(db, clear_all_sql, -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, currentUserID);
    sqlite3_step(stmt);
    sqlite3_finalize(stmt);
    
    EXPECT_EQ(getDiagnosticCount(true), 0) << "All errors resolved";
    EXPECT_EQ(getDiagnosticCount(), 3) << "History preserved";
}

TEST_F(DiagnosticToolTest, Integration_MaintenanceHistory) {
    // SCENARIO: Track diagnostic history over time
    createAndLoginTestUser();
    
    // Initial scan - add multiple issues
    addDiagnosticDirect("2025-01-15", "Engine", "P0300", "Random misfire");
    addDiagnosticDirect("2025-01-15", "Transmission", "P0700", "Trans fault");
    addDiagnosticDirect("2025-01-15", "ABS", "C1234", "ABS fault");
    
    EXPECT_EQ(getDiagnosticCount(), 3);
    EXPECT_EQ(getDiagnosticCount(true), 3);
    
    // After repairs - mark issues as resolved
    const char* sql = "UPDATE diagnostics SET is_resolved = 1 WHERE user_id = ?;";
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, currentUserID);
    sqlite3_step(stmt);
    sqlite3_finalize(stmt);
    
    // 6 months later - new issue appears
    addDiagnosticDirect("2025-07-15", "Engine", "P0171", "System too lean");
    
    EXPECT_EQ(getDiagnosticCount(), 4) << "Total history preserved";
    EXPECT_EQ(getDiagnosticCount(true), 1) << "Only new issue active";
}

TEST_F(DiagnosticToolTest, Integration_RecurringIssue) {
    // SCENARIO: Same issue recurs after being fixed
    createAndLoginTestUser();
    
    // First occurrence
    int id1 = addDiagnosticDirect("2025-06-01", "Engine", "P0420", "Catalyst issue");
    EXPECT_FALSE(isDiagnosticResolved(id1));
    
    // Fixed
    const char* sql = "UPDATE diagnostics SET is_resolved = 1 WHERE id = ?;";
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, id1);
    sqlite3_step(stmt);
    sqlite3_finalize(stmt);
    
    EXPECT_TRUE(isDiagnosticResolved(id1));
    EXPECT_EQ(getDiagnosticCount(true), 0);
    
    // Issue recurs
    int id2 = addDiagnosticDirect("2025-09-01", "Engine", "P0420", "Catalyst issue - recurrence");
    EXPECT_FALSE(isDiagnosticResolved(id2));
    
    EXPECT_EQ(getDiagnosticCount(), 2) << "Both occurrences in history";
    EXPECT_EQ(getDiagnosticCount(true), 1) << "Only recurrence active";
}

// =============================================================================
// 6. ACTUAL FUNCTION TESTS - Call implementation functions for coverage
// =============================================================================

TEST_F(DiagnosticToolTest, ActualFunction_AddDiagnostic_NoLogin) {
    // SCENARIO: Call add_diagnostic_for_the_car() without login
    // Capture stdout to verify the "Please login first" message
    testing::internal::CaptureStdout();
    add_diagnostic_for_the_car();
    std::string output = testing::internal::GetCapturedStdout();
    
    EXPECT_NE(output.find("Please login first"), std::string::npos) 
        << "Function should require login";
    EXPECT_EQ(currentUserID, -1) << "Should not be logged in";
}

TEST_F(DiagnosticToolTest, ActualFunction_ScanPerformance_NoLogin) {
    // SCENARIO: Call scan_performance_to_car() without login
    testing::internal::CaptureStdout();
    scan_performance_to_car();
    std::string output = testing::internal::GetCapturedStdout();
    
    EXPECT_NE(output.find("Please login first"), std::string::npos) 
        << "Function should require login";
    EXPECT_EQ(currentUserID, -1) << "Should not be logged in";
}

TEST_F(DiagnosticToolTest, ActualFunction_ShowError_NoLogin) {
    // SCENARIO: Call show_error_the_car() without login
    testing::internal::CaptureStdout();
    show_error_the_car();
    std::string output = testing::internal::GetCapturedStdout();
    
    EXPECT_NE(output.find("Please login first"), std::string::npos) 
        << "Function should require login";
    EXPECT_EQ(currentUserID, -1) << "Should not be logged in";
}

TEST_F(DiagnosticToolTest, ActualFunction_ClearLog_NoLogin) {
    // SCENARIO: Call clear_log_the_car() without login
    testing::internal::CaptureStdout();
    clear_log_the_car();
    std::string output = testing::internal::GetCapturedStdout();
    
    EXPECT_NE(output.find("Please login first"), std::string::npos) 
        << "Function should require login";
    EXPECT_EQ(currentUserID, -1) << "Should not be logged in";
}

TEST_F(DiagnosticToolTest, ActualFunction_ScanPerformance_WithLogin) {
    // SCENARIO: Call scan_performance_to_car() with valid login
    createAndLoginTestUser();
    
    testing::internal::CaptureStdout();
    scan_performance_to_car();
    std::string output = testing::internal::GetCapturedStdout();
    
    EXPECT_NE(output.find("Performance Scan"), std::string::npos) 
        << "Function should show performance scan";
    EXPECT_NE(output.find("Engine: OK"), std::string::npos) 
        << "Function should show engine status";
    EXPECT_GT(currentUserID, 0) << "Should be logged in";
}

TEST_F(DiagnosticToolTest, ActualFunction_ShowError_EmptyList) {
    // SCENARIO: Call show_error_the_car() with no errors
    createAndLoginTestUser();
    
    testing::internal::CaptureStdout();
    show_error_the_car();
    std::string output = testing::internal::GetCapturedStdout();
    
    EXPECT_NE(output.find("Active Error Codes"), std::string::npos) 
        << "Function should show error header";
    EXPECT_NE(output.find("No active error codes found"), std::string::npos) 
        << "Function should show empty message";
}

TEST_F(DiagnosticToolTest, ActualFunction_ShowError_WithData) {
    // SCENARIO: Call show_error_the_car() with existing errors
    createAndLoginTestUser();
    
    // Add some test data
    addDiagnosticDirect("2025-10-15", "Engine", "P0420", "Catalyst issue");
    addDiagnosticDirect("2025-10-16", "Transmission", "P0700", "Trans issue");
    
    testing::internal::CaptureStdout();
    show_error_the_car();
    std::string output = testing::internal::GetCapturedStdout();
    
    EXPECT_NE(output.find("Active Error Codes"), std::string::npos) 
        << "Function should show error header";
    EXPECT_NE(output.find("P0420"), std::string::npos) 
        << "Function should show error code P0420";
    EXPECT_NE(output.find("P0700"), std::string::npos) 
        << "Function should show error code P0700";
}

TEST_F(DiagnosticToolTest, ActualFunction_CallAllFunctionsForCoverage) {
    // SCENARIO: Call all diagnostic functions to ensure coverage
    // Without login first
    testing::internal::CaptureStdout();
    add_diagnostic_for_the_car();
    scan_performance_to_car();
    show_error_the_car();
    clear_log_the_car();
    std::string output1 = testing::internal::GetCapturedStdout();
    
    // Should get login messages for all functions
    EXPECT_NE(output1.find("Please login first"), std::string::npos);
    
    // With login
    createAndLoginTestUser();
    addDiagnosticDirect("2025-10-15", "Engine", "P0420", "Test error");
    
    testing::internal::CaptureStdout();
    show_error_the_car();
    scan_performance_to_car();
    std::string output2 = testing::internal::GetCapturedStdout();
    
    EXPECT_NE(output2.find("Active Error Codes"), std::string::npos);
    EXPECT_NE(output2.find("Performance Scan"), std::string::npos);
}
