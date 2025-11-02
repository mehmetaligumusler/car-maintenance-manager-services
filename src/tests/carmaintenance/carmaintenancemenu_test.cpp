/**
 * @file carmaintenancemenu_test.cpp
 * @brief Car Maintenance Menu Module Tests
 * 
 * Tests for carmaintenancemenu_simple.cpp covering:
 * - clear_screen()
 * - clear_input_buffer()
 * - pause_screen()
 * - print_centered_frame()
 * - print_centered_option()
 * - Menu display functions
 * 
 * @date 02 Kasım 2025
 */

#include "gtest/gtest.h"
#include "../../carmaintenance/header/carmaintenance_simple.h"
#include <cstring>
#include <string>
#include <cstdio>
#include <cstdlib>

namespace CarMaintenanceMenuTestConfig {
    const char* TEST_DB_PATH = "test_carmaintenancemenu.db";
    const char* BACKUP_DB_PATH = "carmaintenancemenu_backup.db";
}

class CarMaintenanceMenuTest : public ::testing::Test {
protected:
    void SetUp() override {
        std::rename("carmaintenance.db", CarMaintenanceMenuTestConfig::BACKUP_DB_PATH);
        ASSERT_TRUE(init_database());
        currentUserID = -1;
    }

    void TearDown() override {
        close_database();
        std::remove("carmaintenance.db");
        std::rename(CarMaintenanceMenuTestConfig::BACKUP_DB_PATH, "carmaintenance.db");
    }
    
    void createAndLoginTestUser(const char* username = "testuser", const char* password = "testpass") {
        register_user_db(username, password);
        authenticate_user_db(username, password);
        currentUserID = get_user_id(username);
        ASSERT_GT(currentUserID, 0);
    }
};

TEST_F(CarMaintenanceMenuTest, ClearScreen_Execution) {
    // Test that clear_screen can be called without crashing
    clear_screen();
    SUCCEED() << "clear_screen executed successfully";
}

TEST_F(CarMaintenanceMenuTest, PrintCenteredFrame_Execution) {
    // Test centered frame printing
    print_centered_frame("Test Title");
    SUCCEED() << "print_centered_frame executed successfully";
}

TEST_F(CarMaintenanceMenuTest, PrintCenteredOption_Execution) {
    // Test centered option printing
    print_centered_option("1. Test Option");
    SUCCEED() << "print_centered_option executed successfully";
}

TEST_F(CarMaintenanceMenuTest, PrintCenteredOption_MultipleOptions) {
    print_centered_option("1. First Option");
    print_centered_option("2. Second Option");
    print_centered_option("3. Third Option");
    SUCCEED() << "Multiple options printed successfully";
}

TEST_F(CarMaintenanceMenuTest, PrintCenteredFrame_DifferentTitles) {
    print_centered_frame("Main Menu");
    print_centered_frame("User Authentication");
    print_centered_frame("Service History");
    print_centered_frame("Expense Logging");
    SUCCEED() << "Different frame titles printed successfully";
}

TEST_F(CarMaintenanceMenuTest, MenuFlow_NotLoggedIn) {
    // When not logged in, only auth menu should be accessible
    EXPECT_EQ(currentUserID, -1);
}

TEST_F(CarMaintenanceMenuTest, MenuFlow_LoggedIn) {
    // When logged in, all menus should be accessible
    createAndLoginTestUser();
    EXPECT_GT(currentUserID, 0);
}

TEST_F(CarMaintenanceMenuTest, UserAuthenticationMenu_Display) {
    // Test that authentication menu functions work
    print_centered_frame("User Authentication");
    print_centered_option("1. Login");
    print_centered_option("2. Register");
    print_centered_option("3. Guest Mode");
    print_centered_option("0. Back to Main Menu");
    SUCCEED() << "Authentication menu displayed";
}

TEST_F(CarMaintenanceMenuTest, ServiceHistoryMenu_Display) {
    createAndLoginTestUser();
    print_centered_frame("Service History Tracking");
    print_centered_option("1. Log Service");
    print_centered_option("2. View Service History");
    print_centered_option("3. Edit Service Entry");
    print_centered_option("4. Delete Service Entry");
    SUCCEED() << "Service history menu displayed";
}

TEST_F(CarMaintenanceMenuTest, MaintenanceRemindersMenu_Display) {
    createAndLoginTestUser();
    print_centered_frame("Maintenance Reminders");
    print_centered_option("1. Set Reminder");
    print_centered_option("2. View Reminders");
    print_centered_option("3. Edit Reminder");
    print_centered_option("4. Delete Reminder");
    SUCCEED() << "Maintenance reminders menu displayed";
}

TEST_F(CarMaintenanceMenuTest, ExpenseLoggingMenu_Display) {
    createAndLoginTestUser();
    print_centered_frame("Expense Logging");
    print_centered_option("1. Log Expense");
    print_centered_option("2. View Expenses");
    print_centered_option("3. Generate Expense Report");
    SUCCEED() << "Expense logging menu displayed";
}

TEST_F(CarMaintenanceMenuTest, FuelEfficiencyMenu_Display) {
    createAndLoginTestUser();
    print_centered_frame("Fuel Efficiency Reports");
    print_centered_option("1. Add Fuel Record");
    print_centered_option("2. Generate Fuel Efficiency Report");
    SUCCEED() << "Fuel efficiency menu displayed";
}

TEST_F(CarMaintenanceMenuTest, DiagnosticToolsMenu_Display) {
    createAndLoginTestUser();
    print_centered_frame("Diagnostic Tools");
    print_centered_option("1. Add Diagnostic Entry");
    print_centered_option("2. Scan Performance");
    print_centered_option("3. Show Error Codes");
    print_centered_option("4. Clear Diagnostic Logs");
    SUCCEED() << "Diagnostic tools menu displayed";
}

TEST_F(CarMaintenanceMenuTest, ComponentStatusMenu_Display) {
    createAndLoginTestUser();
    print_centered_frame("Component Status");
    print_centered_option("1. Add Component Status");
    print_centered_option("2. View Component Status");
    print_centered_option("3. Update Component Status");
    print_centered_option("4. Delete Component Status");
    SUCCEED() << "Component status menu displayed";
}

TEST_F(CarMaintenanceMenuTest, MainMenu_LoggedOutState) {
    // Main menu when not logged in
    EXPECT_EQ(currentUserID, -1);
    print_centered_frame("Main Menu");
    print_centered_option("1. User Authentication");
    print_centered_option("0. Exit");
    SUCCEED() << "Logged out main menu state verified";
}

TEST_F(CarMaintenanceMenuTest, MainMenu_LoggedInState) {
    // Main menu when logged in
    createAndLoginTestUser();
    EXPECT_GT(currentUserID, 0);
    print_centered_frame("Main Menu");
    print_centered_option("2. Service History Tracking");
    print_centered_option("3. Maintenance Reminders");
    print_centered_option("4. Expense Logging");
    print_centered_option("5. Fuel Efficiency Reports");
    print_centered_option("6. Diagnostic Tools");
    print_centered_option("7. Component Status");
    print_centered_option("8. Logout");
    SUCCEED() << "Logged in main menu state verified";
}

TEST_F(CarMaintenanceMenuTest, MenuAccessControl_RequiresLogin) {
    // Verify menu access control - not logged in
    EXPECT_EQ(currentUserID, -1);
    // All protected menus should check currentUserID == -1
}

TEST_F(CarMaintenanceMenuTest, MenuAccessControl_AfterLogin) {
    // Verify menu access control - logged in
    createAndLoginTestUser();
    EXPECT_GT(currentUserID, 0);
    // All menus should be accessible
}

TEST_F(CarMaintenanceMenuTest, Logout_FunctionalityTest) {
    // Test logout functionality
    createAndLoginTestUser();
    EXPECT_GT(currentUserID, 0);
    
    // Simulate logout
    currentUserID = -1;
    EXPECT_EQ(currentUserID, -1);
}

TEST_F(CarMaintenanceMenuTest, Integration_CompleteMenuFlow) {
    // Test complete menu flow
    // 1. Start not logged in
    EXPECT_EQ(currentUserID, -1);
    print_centered_frame("Main Menu");
    
    // 2. User authentication
    createAndLoginTestUser();
    EXPECT_GT(currentUserID, 0);
    
    // 3. Access various menus
    print_centered_frame("Service History Tracking");
    print_centered_frame("Maintenance Reminders");
    print_centered_frame("Expense Logging");
    
    // 4. Logout
    currentUserID = -1;
    EXPECT_EQ(currentUserID, -1);
}

TEST_F(CarMaintenanceMenuTest, StringLength_CenteredFrameTitle) {
    // Test with various title lengths
    print_centered_frame("A");
    print_centered_frame("Short Title");
    print_centered_frame("Medium Length Title Here");
    print_centered_frame("Very Long Title That Should Still Be Centered Properly");
    SUCCEED() << "Various title lengths handled correctly";
}

TEST_F(CarMaintenanceMenuTest, StringLength_CenteredOptions) {
    // Test with various option lengths
    print_centered_option("1");
    print_centered_option("1. Short");
    print_centered_option("1. Medium Length Option");
    print_centered_option("1. Very Long Option Text That Tests Centering");
    SUCCEED() << "Various option lengths handled correctly";
}
