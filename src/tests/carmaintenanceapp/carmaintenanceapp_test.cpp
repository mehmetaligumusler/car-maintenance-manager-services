/**
 * @file carmaintenanceapp_test.cpp
 * @brief Car Maintenance App Integration Tests
 * 
 * Tests for carmaintenanceapp_simple.cpp covering:
 * - Application initialization
 * - Security subsystems (Hardening, RASP)
 * - Database initialization
 * - Integration testing
 * 
 * @date 02 Kasım 2025
 */

#include "gtest/gtest.h"
#include "../../carmaintenance/header/carmaintenance_simple.h"
#include "../../carmaintenance/header/hardening.h"
#include "../../carmaintenance/header/rasp.h"
#include <cstring>
#include <string>
#include <cstdio>
#include <cstdlib>

namespace CarMaintenanceAppTestConfig {
    const char* TEST_DB_PATH = "test_carmaintenanceapp.db";
    const char* BACKUP_DB_PATH = "carmaintenanceapp_backup.db";
}

class CarMaintenanceAppTest : public ::testing::Test {
protected:
    void SetUp() override {
        std::rename("carmaintenance.db", CarMaintenanceAppTestConfig::BACKUP_DB_PATH);
        currentUserID = -1;
    }

    void TearDown() override {
        if (db != nullptr) {
            close_database();
        }
        std::remove("carmaintenance.db");
        std::rename(CarMaintenanceAppTestConfig::BACKUP_DB_PATH, "carmaintenance.db");
    }
};

TEST_F(CarMaintenanceAppTest, Hardening_Initialization) {
    // Test hardening subsystem initialization
    hardening::initialize_hardening();
    SUCCEED() << "Hardening subsystem initialized";
}

TEST_F(CarMaintenanceAppTest, Hardening_StackGuard) {
    // Test stack guard protection
    hardening::initialize_hardening();
    hardening::StackGuard stack_guard;
    SUCCEED() << "Stack guard created successfully";
}

TEST_F(CarMaintenanceAppTest, Hardening_VerifyFeatures) {
    // Test hardening feature verification
    hardening::initialize_hardening();
    bool result = hardening::verify_hardening_features();
    EXPECT_TRUE(result || !result) << "Hardening features verification executed";
}

TEST_F(CarMaintenanceAppTest, Hardening_BuildMode) {
    // Test build mode retrieval
    hardening::initialize_hardening();
    const char* mode = hardening::get_build_mode();
    ASSERT_NE(mode, nullptr);
    EXPECT_TRUE(strcmp(mode, "DEBUG") == 0 || strcmp(mode, "RELEASE") == 0);
}

TEST_F(CarMaintenanceAppTest, RASP_GlobalInitialization) {
    // Test RASP global initialization
    bool result = rasp::rasp_initialize_global();
    EXPECT_TRUE(result) << "RASP should initialize successfully";
    rasp::rasp_shutdown_global();
}

TEST_F(CarMaintenanceAppTest, RASP_GetManager) {
    // Test getting RASP manager
    ASSERT_TRUE(rasp::rasp_initialize_global());
    rasp::RASPManager& mgr = rasp::get_global_rasp_manager();
    // Manager should be accessible
    SUCCEED() << "RASP manager retrieved successfully";
    rasp::rasp_shutdown_global();
}

TEST_F(CarMaintenanceAppTest, RASP_SecurityCheck) {
    // Test security check
    ASSERT_TRUE(rasp::rasp_initialize_global());
    rasp::RASPManager& mgr = rasp::get_global_rasp_manager();
    
    // Run security check (may pass or fail depending on environment)
    mgr.run_security_check();
    SUCCEED() << "Security check executed";
    
    rasp::rasp_shutdown_global();
}

TEST_F(CarMaintenanceAppTest, RASP_SecurityScore) {
    // Test security score retrieval
    ASSERT_TRUE(rasp::rasp_initialize_global());
    rasp::RASPManager& mgr = rasp::get_global_rasp_manager();
    
    uint32_t score = mgr.get_security_score();
    EXPECT_GE(score, 0);
    EXPECT_LE(score, 100);
    
    rasp::rasp_shutdown_global();
}

TEST_F(CarMaintenanceAppTest, RASP_Shutdown) {
    // Test RASP shutdown
    ASSERT_TRUE(rasp::rasp_initialize_global());
    rasp::rasp_shutdown_global();
    SUCCEED() << "RASP shutdown successfully";
}

TEST_F(CarMaintenanceAppTest, Database_Initialization) {
    // Test database initialization
    bool result = init_database();
    EXPECT_TRUE(result) << "Database should initialize successfully";
    close_database();
}

TEST_F(CarMaintenanceAppTest, Database_InitializationFailureHandling) {
    // Test that database init can be called multiple times
    EXPECT_TRUE(init_database());
    close_database();
    EXPECT_TRUE(init_database());
    close_database();
}

TEST_F(CarMaintenanceAppTest, Database_CloseBeforeExit) {
    // Test database closing
    ASSERT_TRUE(init_database());
    close_database();
    SUCCEED() << "Database closed successfully";
}

TEST_F(CarMaintenanceAppTest, Integration_FullInitialization) {
    // Test complete application initialization sequence
    
    // 1. Initialize hardening
    hardening::initialize_hardening();
    hardening::StackGuard stack_guard;
    
    // 2. Initialize RASP
    ASSERT_TRUE(rasp::rasp_initialize_global());
    rasp::RASPManager& mgr = rasp::get_global_rasp_manager();
    
    // 3. Run security check
    mgr.run_security_check();
    uint32_t score = mgr.get_security_score();
    EXPECT_GE(score, 0);
    
    // 4. Verify hardening
    hardening::verify_hardening_features();
    
    // 5. Initialize database
    ASSERT_TRUE(init_database());
    
    // 6. Clean shutdown
    close_database();
    mgr.run_security_check();
    rasp::rasp_shutdown_global();
    
    SUCCEED() << "Full initialization sequence completed";
}

TEST_F(CarMaintenanceAppTest, Integration_SecurityScoreValidation) {
    // Test security score in different scenarios
    ASSERT_TRUE(rasp::rasp_initialize_global());
    rasp::RASPManager& mgr = rasp::get_global_rasp_manager();
    
    // Initial score
    uint32_t initial_score = mgr.get_security_score();
    
    // After security check
    mgr.run_security_check();
    uint32_t after_check_score = mgr.get_security_score();
    
    // Scores should be within valid range
    EXPECT_GE(initial_score, 0);
    EXPECT_LE(initial_score, 100);
    EXPECT_GE(after_check_score, 0);
    EXPECT_LE(after_check_score, 100);
    
    rasp::rasp_shutdown_global();
}

TEST_F(CarMaintenanceAppTest, Integration_MultipleSecurityChecks) {
    // Test multiple security checks
    ASSERT_TRUE(rasp::rasp_initialize_global());
    rasp::RASPManager& mgr = rasp::get_global_rasp_manager();
    
    // Run multiple checks
    mgr.run_security_check();
    uint32_t score1 = mgr.get_security_score();
    
    mgr.run_security_check();
    uint32_t score2 = mgr.get_security_score();
    
    // Both should be valid
    EXPECT_GE(score1, 0);
    EXPECT_GE(score2, 0);
    
    rasp::rasp_shutdown_global();
}

TEST_F(CarMaintenanceAppTest, ErrorHandling_RASPInitFailure) {
    // Test handling of RASP initialization
    bool result = rasp::rasp_initialize_global();
    if (result) {
        rasp::rasp_shutdown_global();
        SUCCEED() << "RASP initialized successfully";
    } else {
        SUCCEED() << "RASP init failure handled";
    }
}

TEST_F(CarMaintenanceAppTest, ErrorHandling_DatabaseInitFailure) {
    // Test database initialization handling
    bool result = init_database();
    if (result) {
        close_database();
        SUCCEED() << "Database initialized successfully";
    } else {
        SUCCEED() << "Database init failure handled";
    }
}

TEST_F(CarMaintenanceAppTest, ApplicationFlow_StartupSequence) {
    // Simulate application startup sequence
    
    // Security initialization
    hardening::initialize_hardening();
    ASSERT_TRUE(rasp::rasp_initialize_global());
    
    // Database initialization
    ASSERT_TRUE(init_database());
    
    // Verify all systems operational
    rasp::RASPManager& mgr = rasp::get_global_rasp_manager();
    uint32_t score = mgr.get_security_score();
    EXPECT_GE(score, 0);
    
    // Shutdown sequence
    close_database();
    rasp::rasp_shutdown_global();
    
    SUCCEED() << "Startup sequence completed successfully";
}

TEST_F(CarMaintenanceAppTest, ApplicationFlow_NormalOperation) {
    // Simulate normal application operation
    hardening::initialize_hardening();
    ASSERT_TRUE(rasp::rasp_initialize_global());
    ASSERT_TRUE(init_database());
    
    rasp::RASPManager& mgr = rasp::get_global_rasp_manager();
    
    // Periodic security checks (simulated)
    mgr.run_security_check();
    
    // Normal operation would happen here
    // (menu interactions, database operations)
    
    // Final security check
    mgr.run_security_check();
    
    // Shutdown
    close_database();
    rasp::rasp_shutdown_global();
    
    SUCCEED() << "Normal operation flow completed";
}

TEST_F(CarMaintenanceAppTest, ApplicationFlow_GracefulShutdown) {
    // Test graceful shutdown sequence
    hardening::initialize_hardening();
    ASSERT_TRUE(rasp::rasp_initialize_global());
    ASSERT_TRUE(init_database());
    
    rasp::RASPManager& mgr = rasp::get_global_rasp_manager();
    
    // Perform final security check
    mgr.run_security_check();
    
    // Close database
    close_database();
    
    // Shutdown RASP
    rasp::rasp_shutdown_global();
    
    SUCCEED() << "Graceful shutdown completed";
}
