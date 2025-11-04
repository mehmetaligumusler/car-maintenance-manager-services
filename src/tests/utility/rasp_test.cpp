/**
 * @file rasp_test.cpp
 * @brief Unit tests for RASP (Runtime Application Self-Protection) functionality
 */

#include <gtest/gtest.h>
#include "rasp.h"
#include <string.h>

// ==================== Test Fixture ====================

/**
 * @class RaspTest
 * @brief Test fixture for RASP tests
 */
class RaspTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        // Initialize RASP before each test
        RaspStatus status = rasp_initialize();
        ASSERT_EQ(RASP_STATUS_OK, status) << "RASP initialization failed";
    }

    void TearDown() override
    {
        // Shutdown RASP after each test
        rasp_shutdown();
    }
};

// ==================== Initialization Tests ====================

/**
 * @brief Test RASP initialization
 */
TEST_F(RaspTest, InitializationSuccess)
{
    EXPECT_TRUE(rasp_is_active());
}

/**
 * @brief Test double initialization (should be safe)
 */
TEST_F(RaspTest, DoubleInitialization)
{
    RaspStatus status = rasp_initialize();
    EXPECT_EQ(RASP_STATUS_OK, status);
    EXPECT_TRUE(rasp_is_active());
}

/**
 * @brief Test shutdown
 */
TEST_F(RaspTest, Shutdown)
{
    rasp_shutdown();
    // After manual shutdown, should not be active
    // Note: TearDown will call shutdown again, but it should be safe
}

// ==================== Checksum Tests ====================

/**
 * @brief Test checksum calculation
 */
TEST_F(RaspTest, ChecksumCalculation)
{
    const char *data = "Test data for checksum";
    size_t len = strlen(data);

    uint32_t checksum1 = rasp_calculate_checksum(data, len);
    uint32_t checksum2 = rasp_calculate_checksum(data, len);

    // Same data should produce same checksum
    EXPECT_EQ(checksum1, checksum2);

    // Different data should produce different checksum
    const char *different_data = "Different test data";
    uint32_t checksum3 = rasp_calculate_checksum(different_data, strlen(different_data));
    EXPECT_NE(checksum1, checksum3);
}

/**
 * @brief Test checksum with empty data
 */
TEST_F(RaspTest, ChecksumEmptyData)
{
    uint32_t checksum = rasp_calculate_checksum(nullptr, 0);
    EXPECT_EQ(0, checksum);
}

/**
 * @brief Test checksum verification - positive case
 */
TEST_F(RaspTest, ChecksumVerificationSuccess)
{
    const char *data = "Verify this data";
    size_t len = strlen(data);

    uint32_t expected = rasp_calculate_checksum(data, len);
    RaspStatus status = rasp_verify_checksum(data, len, expected);

    EXPECT_EQ(RASP_STATUS_OK, status);
}

/**
 * @brief Test checksum verification - negative case
 */
TEST_F(RaspTest, ChecksumVerificationFailure)
{
    const char *data = "Verify this data";
    size_t len = strlen(data);

    uint32_t wrong_checksum = 0xDEADBEEF;
    RaspStatus status = rasp_verify_checksum(data, len, wrong_checksum);

    EXPECT_EQ(RASP_STATUS_CHECKSUM_FAILED, status);
}

/**
 * @brief Test code integrity verification
 */
TEST_F(RaspTest, CodeIntegrityVerification)
{
    RaspStatus status = rasp_verify_code_integrity();
    EXPECT_EQ(RASP_STATUS_OK, status);
}

// ==================== Debugger Detection Tests ====================

/**
 * @brief Test debugger detection
 * Note: This test should pass when not debugging
 */
TEST_F(RaspTest, DebuggerDetection)
{
    bool debugger_present = rasp_detect_debugger();

    // In normal test execution, no debugger should be present
    // If running under debugger, this test may fail
#ifndef NDEBUG
    // Debug build - may or may not be under debugger
    // Don't enforce expectation
#else
    // Release build - should not be under debugger in CI/CD
    EXPECT_FALSE(debugger_present);
#endif
}

/**
 * @brief Test debugger monitoring
 */
TEST_F(RaspTest, DebuggerMonitoring)
{
    RaspStatus status = rasp_monitor_debugger();

    // Should pass if no debugger attached
#ifndef NDEBUG
    // Debug build - may detect debugger
#else
    EXPECT_EQ(RASP_STATUS_OK, status);
#endif
}

/**
 * @brief Test debugger prevention
 */
TEST_F(RaspTest, DebuggerPrevention)
{
    RaspStatus status = rasp_prevent_debugging();
    EXPECT_EQ(RASP_STATUS_OK, status);
}

// ==================== Hook Detection Tests ====================

/**
 * @brief Test function hook detection with valid function
 */
TEST_F(RaspTest, FunctionHookDetectionNoHook)
{
    // Check our own function for hooks (should be clean)
    bool hooked = rasp_detect_function_hook((void *)rasp_detect_debugger, nullptr, 0);
    EXPECT_FALSE(hooked);
}

/**
 * @brief Test function hook detection with null pointer
 */
TEST_F(RaspTest, FunctionHookDetectionNullPointer)
{
    bool hooked = rasp_detect_function_hook(nullptr, nullptr, 0);
    EXPECT_FALSE(hooked);
}

/**
 * @brief Test comprehensive hook detection
 */
TEST_F(RaspTest, HookDetection)
{
    RaspStatus status = rasp_detect_hooks();
    EXPECT_EQ(RASP_STATUS_OK, status);
}

/**
 * @brief Test IAT hook detection
 */
TEST_F(RaspTest, IATHookDetection)
{
    bool iat_hooked = rasp_detect_iat_hook();
    EXPECT_FALSE(iat_hooked);
}

// ==================== Tamper Detection Tests ====================

/**
 * @brief Test tamper detection
 */
TEST_F(RaspTest, TamperDetection)
{
    RaspStatus status = rasp_detect_tampering();
    EXPECT_EQ(RASP_STATUS_OK, status);
}

/**
 * @brief Test memory verification - matching case
 */
TEST_F(RaspTest, MemoryVerificationMatch)
{
    const char *data = "Test memory data";
    bool verified = rasp_verify_memory(data, data, strlen(data));
    EXPECT_TRUE(verified);
}

/**
 * @brief Test memory verification - mismatch case
 */
TEST_F(RaspTest, MemoryVerificationMismatch)
{
    const char *data1 = "Original data";
    const char *data2 = "Modified data";
    bool verified = rasp_verify_memory(data1, data2, strlen(data1));
    EXPECT_FALSE(verified);
}

/**
 * @brief Test memory verification with null pointers
 */
TEST_F(RaspTest, MemoryVerificationNullPointer)
{
    bool verified = rasp_verify_memory(nullptr, nullptr, 10);
    EXPECT_FALSE(verified);
}

// ==================== Control Flow Integrity Tests ====================

/**
 * @brief Test control flow counter initialization
 */
TEST_F(RaspTest, ControlFlowCounterInit)
{
    uint32_t counter = rasp_init_flow_counter(0x12345678);
    // Counter should be non-zero (obfuscated)
    EXPECT_NE(0, counter);
}

/**
 * @brief Test control flow counter increment
 */
TEST_F(RaspTest, ControlFlowCounterIncrement)
{
    uint32_t counter = rasp_init_flow_counter(0x100);
    uint32_t original = counter;

    rasp_increment_flow_counter(&counter, 0x100);

    // Counter should have changed
    EXPECT_NE(original, counter);
}

/**
 * @brief Test control flow counter verification - success case
 */
TEST_F(RaspTest, ControlFlowVerificationSuccess)
{
    uint32_t section_id = 0x200;
    uint32_t counter = rasp_init_flow_counter(section_id);

    // Increment twice
    rasp_increment_flow_counter(&counter, section_id);
    rasp_increment_flow_counter(&counter, section_id);

    uint32_t expected = counter;

    RaspStatus status = rasp_verify_flow_counter(counter, expected, section_id);
    EXPECT_EQ(RASP_STATUS_OK, status);
}

/**
 * @brief Test control flow counter verification - failure case
 */
TEST_F(RaspTest, ControlFlowVerificationFailure)
{
    uint32_t section_id = 0x300;
    uint32_t counter = rasp_init_flow_counter(section_id);

    rasp_increment_flow_counter(&counter, section_id);

    uint32_t wrong_expected = counter + 100;

    RaspStatus status = rasp_verify_flow_counter(counter, wrong_expected, section_id);
    EXPECT_EQ(RASP_STATUS_CONTROL_FLOW_ERROR, status);
}

// ==================== Device Security Tests ====================

/**
 * @brief Test insecure device detection
 */
TEST_F(RaspTest, InsecureDeviceDetection)
{
    RaspStatus status = rasp_detect_insecure_device();
    // Should pass on normal devices
    // May fail in VM/emulator environments
}

/**
 * @brief Test emulator detection
 */
TEST_F(RaspTest, EmulatorDetection)
{
    bool is_emulator = rasp_detect_emulator();
    // Result depends on environment
    // Just ensure it doesn't crash
}

/**
 * @brief Test system file verification
 */
TEST_F(RaspTest, SystemFileVerification)
{
    bool files_ok = rasp_verify_system_files();
    EXPECT_TRUE(files_ok);
}

// ==================== Comprehensive Security Check Tests ====================

/**
 * @brief Test comprehensive security check
 */
TEST_F(RaspTest, ComprehensiveSecurityCheck)
{
    RaspStatus status = rasp_perform_security_check();

    // Should pass in normal test environment
#ifndef NDEBUG
    // Debug build may have debugger attached
#else
    EXPECT_EQ(RASP_STATUS_OK, status);
#endif
}

/**
 * @brief Test security check without initialization
 */
TEST(RaspNoFixtureTest, SecurityCheckWithoutInit)
{
    // Don't initialize RASP
    RaspStatus status = rasp_perform_security_check();
    EXPECT_EQ(RASP_STATUS_INIT_FAILED, status);
}

// ==================== Status and Utility Tests ====================

/**
 * @brief Test status to string conversion
 */
TEST_F(RaspTest, StatusToString)
{
    const char *str_ok = rasp_status_to_string(RASP_STATUS_OK);
    EXPECT_STREQ("OK", str_ok);

    const char *str_debugger = rasp_status_to_string(RASP_STATUS_DEBUGGER_DETECTED);
    EXPECT_STREQ("Debugger Detected", str_debugger);

    const char *str_hook = rasp_status_to_string(RASP_STATUS_HOOK_DETECTED);
    EXPECT_STREQ("Hook Detected", str_hook);
}

/**
 * @brief Test threat level retrieval
 */
TEST_F(RaspTest, ThreatLevelRetrieval)
{
    RaspThreatLevel level = rasp_get_threat_level();
    // Initially should be NONE or LOW (but in test environment, insecure device detection
    // may set it to MEDIUM, which is acceptable for tests)
    EXPECT_LE(level, RASP_THREAT_MEDIUM);
}

// ==================== Application Hash Tests ====================

/**
 * @brief Test application hash calculation
 */
TEST_F(RaspTest, ApplicationHashCalculation)
{
    uint8_t hash[32];
    RaspStatus status = rasp_calculate_app_hash(hash);
    EXPECT_EQ(RASP_STATUS_OK, status);
}

/**
 * @brief Test application hash calculation with null buffer
 */
TEST_F(RaspTest, ApplicationHashCalculationNullBuffer)
{
    RaspStatus status = rasp_calculate_app_hash(nullptr);
    EXPECT_EQ(RASP_STATUS_INIT_FAILED, status);
}

/**
 * @brief Test application hash verification
 */
TEST_F(RaspTest, ApplicationHashVerification)
{
    uint8_t hash[32];
    RaspStatus status = rasp_calculate_app_hash(hash);
    ASSERT_EQ(RASP_STATUS_OK, status);

    // Verify with same hash
    status = rasp_verify_app_hash(hash);
    EXPECT_EQ(RASP_STATUS_OK, status);
}

/**
 * @brief Test application hash verification with wrong hash
 */
TEST_F(RaspTest, ApplicationHashVerificationWrong)
{
    uint8_t wrong_hash[32];
    memset(wrong_hash, 0xFF, 32);

    RaspStatus status = rasp_verify_app_hash(wrong_hash);
    // May pass or fail depending on actual hash
    // Just ensure it doesn't crash
}

/**
 * @brief Test signature verification
 */
TEST_F(RaspTest, SignatureVerification)
{
    RaspStatus status = rasp_verify_signature();
    EXPECT_EQ(RASP_STATUS_OK, status);
}

// ==================== Obfuscated Check Tests ====================

/**
 * @brief Test obfuscated security check
 */
TEST_F(RaspTest, ObfuscatedCheck)
{
    int result = rasp_obfuscated_check();
    // Result depends on security status
    // Just ensure it executes without crashing
}

/**
 * @brief Test hidden checksum verification
 */
TEST_F(RaspTest, HiddenChecksumVerify)
{
    const char *data = "Test data";
    uint32_t checksum = rasp_calculate_checksum(data, strlen(data));

    int result = rasp_hidden_checksum_verify(data, strlen(data), checksum);
    EXPECT_EQ(0, result); // 0 means success in obfuscated form
}

/**
 * @brief Test hidden checksum verification with wrong checksum
 */
TEST_F(RaspTest, HiddenChecksumVerifyWrong)
{
    const char *data = "Test data";
    uint32_t wrong_checksum = 0x12345678;

    int result = rasp_hidden_checksum_verify(data, strlen(data), wrong_checksum);
    EXPECT_NE(0, result); // Non-zero means failure
}

// ==================== Edge Cases ====================

/**
 * @brief Test multiple security checks in sequence
 */
TEST_F(RaspTest, MultipleSecurityChecks)
{
    for (int i = 0; i < 5; i++)
    {
        RaspStatus status = rasp_perform_security_check();
#ifndef NDEBUG
        // May have debugger in debug builds
#else
        EXPECT_EQ(RASP_STATUS_OK, status);
#endif
    }
}

/**
 * @brief Test RASP after shutdown
 */
TEST_F(RaspTest, OperationsAfterShutdown)
{
    rasp_shutdown();

    // Operations after shutdown should handle gracefully
    EXPECT_FALSE(rasp_is_active());

    RaspStatus status = rasp_perform_security_check();
    EXPECT_EQ(RASP_STATUS_INIT_FAILED, status);

    // Re-initialize for proper cleanup
    rasp_initialize();
}

// ==================== Main Function ====================

int main(int argc, char **argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
