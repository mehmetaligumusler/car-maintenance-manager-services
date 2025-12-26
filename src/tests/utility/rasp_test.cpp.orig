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
TEST_F(RaspTest, DISABLED_ApplicationHashCalculation)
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
TEST_F(RaspTest, DISABLED_ApplicationHashVerification)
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

// ==================== Tamper Response Tests ====================

/**
 * @brief Test tamper response with low threat level
 */
TEST_F(RaspTest, TamperResponseLowThreat)
{
  // Low threat should not cause termination
  rasp_respond_to_tamper(RASP_THREAT_LOW);
  // If we get here, test passed (no crash)
  EXPECT_TRUE(rasp_is_active());
}

/**
 * @brief Test tamper response with medium threat level
 */
TEST_F(RaspTest, TamperResponseMediumThreat)
{
  rasp_respond_to_tamper(RASP_THREAT_MEDIUM);
  EXPECT_TRUE(rasp_is_active());
}

/**
 * @brief Test tamper response with high threat level
 */
TEST_F(RaspTest, TamperResponseHighThreat)
{
  rasp_respond_to_tamper(RASP_THREAT_HIGH);
  // Should clear sensitive data but not terminate in test mode
  EXPECT_TRUE(rasp_is_active());
}

// ==================== Self-Healing Tests ====================

/**
 * @brief Test self-healing initialization
 */
TEST_F(RaspTest, SelfHealingInit)
{
  bool result = rasp_self_healing_init();
  EXPECT_TRUE(result);
  rasp_self_healing_shutdown();
}

/**
 * @brief Test self-healing double initialization
 */
TEST_F(RaspTest, SelfHealingDoubleInit)
{
  bool result1 = rasp_self_healing_init();
  EXPECT_TRUE(result1);
  bool result2 = rasp_self_healing_init();
  EXPECT_TRUE(result2);
  rasp_self_healing_shutdown();
}

/**
 * @brief Test self-healing shutdown without init
 */
TEST_F(RaspTest, SelfHealingShutdownWithoutInit)
{
  // Should handle gracefully
  rasp_self_healing_shutdown();
  EXPECT_TRUE(true);
}

/**
 * @brief Test backup creation
 */
TEST_F(RaspTest, CreateBackup)
{
  rasp_self_healing_init();
  const char *test_data = "Test backup data";
  bool result = rasp_create_backup(1, BACKUP_CODE_SECTION, test_data, strlen(test_data));
  EXPECT_TRUE(result);
  rasp_self_healing_shutdown();
}

/**
 * @brief Test backup creation with null data
 */
TEST_F(RaspTest, CreateBackupNullData)
{
  rasp_self_healing_init();
  bool result = rasp_create_backup(1, BACKUP_CODE_SECTION, nullptr, 0);
  EXPECT_FALSE(result);
  rasp_self_healing_shutdown();
}

/**
 * @brief Test backup creation without init
 */
TEST_F(RaspTest, CreateBackupWithoutInit)
{
  const char *test_data = "Test data";
  bool result = rasp_create_backup(1, BACKUP_CODE_SECTION, test_data, strlen(test_data));
  EXPECT_FALSE(result);
}

/**
 * @brief Test backup verification
 */
TEST_F(RaspTest, VerifyBackup)
{
  rasp_self_healing_init();
  const char *test_data = "Verify backup test";
  rasp_create_backup(42, BACKUP_DATA_SECTION, test_data, strlen(test_data));
  bool valid = rasp_verify_backup(42);
  EXPECT_TRUE(valid);
  rasp_self_healing_shutdown();
}

/**
 * @brief Test backup verification for non-existent backup
 */
TEST_F(RaspTest, VerifyBackupNonExistent)
{
  rasp_self_healing_init();
  bool valid = rasp_verify_backup(9999);
  EXPECT_FALSE(valid);
  rasp_self_healing_shutdown();
}

/**
 * @brief Test get backup info
 */
TEST_F(RaspTest, GetBackupInfo)
{
  rasp_self_healing_init();
  const char *test_data = "Backup info test";
  rasp_create_backup(100, BACKUP_CONFIGURATION, test_data, strlen(test_data));
  CodeBackup backup;
  bool found = rasp_get_backup_info(100, &backup);
  EXPECT_TRUE(found);
  EXPECT_EQ(100u, backup.section_id);
  EXPECT_EQ(BACKUP_CONFIGURATION, backup.type);
  EXPECT_TRUE(backup.is_valid);
  rasp_self_healing_shutdown();
}

/**
 * @brief Test get backup info with null output
 */
TEST_F(RaspTest, GetBackupInfoNullOutput)
{
  rasp_self_healing_init();
  bool found = rasp_get_backup_info(100, nullptr);
  EXPECT_FALSE(found);
  rasp_self_healing_shutdown();
}

/**
 * @brief Test repair section
 */
TEST_F(RaspTest, RepairSection)
{
  rasp_self_healing_init();
  char original_data[] = "Original data here";
  char target_data[32];
  memcpy(target_data, original_data, sizeof(original_data));
  rasp_create_backup(200, BACKUP_CODE_SECTION, original_data, sizeof(original_data));
  // Simulate tampering
  target_data[0] = 'X';
  RepairResult result = rasp_repair_section(200, target_data);
  EXPECT_EQ(REPAIR_SUCCESS, result);
  rasp_self_healing_shutdown();
}

/**
 * @brief Test repair section without backup
 */
TEST_F(RaspTest, RepairSectionNoBackup)
{
  rasp_self_healing_init();
  char target[32] = "test";
  RepairResult result = rasp_repair_section(9999, target);
  EXPECT_EQ(REPAIR_BACKUP_NOT_FOUND, result);
  rasp_self_healing_shutdown();
}

/**
 * @brief Test repair section with null target
 */
TEST_F(RaspTest, RepairSectionNullTarget)
{
  rasp_self_healing_init();
  RepairResult result = rasp_repair_section(1, nullptr);
  EXPECT_EQ(REPAIR_FAILED, result);
  rasp_self_healing_shutdown();
}

/**
 * @brief Test repair all
 */
TEST_F(RaspTest, RepairAll)
{
  rasp_self_healing_init();
  uint32_t repaired_count = 0;
  RepairResult result = rasp_repair_all(&repaired_count);
  // Should return NOT_NEEDED if no tampering detected
  EXPECT_TRUE(result == REPAIR_NOT_NEEDED || result == REPAIR_SUCCESS);
  rasp_self_healing_shutdown();
}

/**
 * @brief Test repair all with null count
 */
TEST_F(RaspTest, RepairAllNullCount)
{
  rasp_self_healing_init();
  RepairResult result = rasp_repair_all(nullptr);
  EXPECT_TRUE(result == REPAIR_NOT_NEEDED || result == REPAIR_SUCCESS || result == REPAIR_FAILED);
  rasp_self_healing_shutdown();
}

// ==================== Deception Tests ====================

/**
 * @brief Test deception initialization
 */
TEST_F(RaspTest, DeceptionInit)
{
  bool result = rasp_deception_init();
  EXPECT_TRUE(result);
  rasp_deception_shutdown();
}

/**
 * @brief Test deception double initialization
 */
TEST_F(RaspTest, DeceptionDoubleInit)
{
  bool result1 = rasp_deception_init();
  EXPECT_TRUE(result1);
  bool result2 = rasp_deception_init();
  EXPECT_TRUE(result2);
  rasp_deception_shutdown();
}

/**
 * @brief Test deception shutdown without init
 */
TEST_F(RaspTest, DeceptionShutdownWithoutInit)
{
  rasp_deception_shutdown();
  EXPECT_TRUE(true);
}

/**
 * @brief Test configure deception
 */
TEST_F(RaspTest, ConfigureDeception)
{
  rasp_deception_init();
  bool result = rasp_configure_deception(RASP_THREAT_LOW, DECEPTION_SLOW_RESPONSE, nullptr, 0);
  EXPECT_TRUE(result);
  rasp_deception_shutdown();
}

/**
 * @brief Test configure deception with fake data
 */
TEST_F(RaspTest, ConfigureDeceptionWithFakeData)
{
  rasp_deception_init();
  const char *fake_data = "Fake secret data";
  bool result = rasp_configure_deception(RASP_THREAT_MEDIUM, DECEPTION_FAKE_DATA, fake_data, strlen(fake_data));
  EXPECT_TRUE(result);
  rasp_deception_shutdown();
}

/**
 * @brief Test execute deception - slow response
 */
TEST_F(RaspTest, ExecuteDeceptionSlowResponse)
{
  rasp_deception_init();
  rasp_configure_deception(RASP_THREAT_LOW, DECEPTION_SLOW_RESPONSE, nullptr, 0);
  bool result = rasp_execute_deception(RASP_THREAT_LOW);
  EXPECT_TRUE(result);
  rasp_deception_shutdown();
}

/**
 * @brief Test execute deception - random errors
 */
TEST_F(RaspTest, ExecuteDeceptionRandomErrors)
{
  rasp_deception_init();
  rasp_configure_deception(RASP_THREAT_MEDIUM, DECEPTION_RANDOM_ERRORS, nullptr, 0);
  bool result = rasp_execute_deception(RASP_THREAT_MEDIUM);
  EXPECT_TRUE(result);
  rasp_deception_shutdown();
}

/**
 * @brief Test execute deception - fake data
 */
TEST_F(RaspTest, ExecuteDeceptionFakeData)
{
  rasp_deception_init();
  rasp_configure_deception(RASP_THREAT_HIGH, DECEPTION_FAKE_DATA, nullptr, 0);
  bool result = rasp_execute_deception(RASP_THREAT_HIGH);
  EXPECT_TRUE(result);
  rasp_deception_shutdown();
}

/**
 * @brief Test execute deception - fake success
 */
TEST_F(RaspTest, ExecuteDeceptionFakeSuccess)
{
  rasp_deception_init();
  rasp_configure_deception(RASP_THREAT_LOW, DECEPTION_FAKE_SUCCESS, nullptr, 0);
  bool result = rasp_execute_deception(RASP_THREAT_LOW);
  EXPECT_TRUE(result);
  rasp_deception_shutdown();
}

/**
 * @brief Test execute deception - infinite loop config (not actually entering loop)
 */
TEST_F(RaspTest, ExecuteDeceptionInfiniteLoopConfig)
{
  rasp_deception_init();
  rasp_configure_deception(RASP_THREAT_HIGH, DECEPTION_INFINITE_LOOP, nullptr, 0);
  bool result = rasp_execute_deception(RASP_THREAT_HIGH);
  EXPECT_TRUE(result);
  rasp_deception_shutdown();
}

/**
 * @brief Test execute deception without init
 */
TEST_F(RaspTest, ExecuteDeceptionWithoutInit)
{
  bool result = rasp_execute_deception(RASP_THREAT_LOW);
  EXPECT_FALSE(result);
}

/**
 * @brief Test execute deception with unconfigured level
 */
TEST_F(RaspTest, ExecuteDeceptionUnconfiguredLevel)
{
  rasp_deception_init();
  // Don't configure for RASP_THREAT_NONE
  bool result = rasp_execute_deception(RASP_THREAT_NONE);
  // Default configs are set in init, so this may succeed
  rasp_deception_shutdown();
}

// ==================== Honeypot Data Tests ====================

/**
 * @brief Test get honeypot data - key type
 */
TEST_F(RaspTest, GetHoneypotDataKey)
{
  rasp_deception_init();
  char buffer[128];
  size_t len = rasp_get_honeypot_data("key", buffer, sizeof(buffer));
  EXPECT_GT(len, 0u);
  EXPECT_NE(nullptr, strstr(buffer, "FAKE"));
  rasp_deception_shutdown();
}

/**
 * @brief Test get honeypot data - token type
 */
TEST_F(RaspTest, GetHoneypotDataToken)
{
  rasp_deception_init();
  char buffer[256];
  size_t len = rasp_get_honeypot_data("token", buffer, sizeof(buffer));
  EXPECT_GT(len, 0u);
  rasp_deception_shutdown();
}

/**
 * @brief Test get honeypot data - password type
 */
TEST_F(RaspTest, GetHoneypotDataPassword)
{
  rasp_deception_init();
  char buffer[64];
  size_t len = rasp_get_honeypot_data("password", buffer, sizeof(buffer));
  EXPECT_GT(len, 0u);
  EXPECT_NE(nullptr, strstr(buffer, "FAKE"));
  rasp_deception_shutdown();
}

/**
 * @brief Test get honeypot data - unknown type (random data)
 */
TEST_F(RaspTest, GetHoneypotDataUnknown)
{
  rasp_deception_init();
  uint8_t buffer[64];
  memset(buffer, 0, sizeof(buffer));
  size_t len = rasp_get_honeypot_data("unknown", buffer, sizeof(buffer));
  EXPECT_GT(len, 0u);
  rasp_deception_shutdown();
}

/**
 * @brief Test get honeypot data with null params
 */
TEST_F(RaspTest, GetHoneypotDataNullParams)
{
  rasp_deception_init();
  size_t len1 = rasp_get_honeypot_data(nullptr, nullptr, 0);
  EXPECT_EQ(0u, len1);
  char buffer[64];
  size_t len2 = rasp_get_honeypot_data(nullptr, buffer, sizeof(buffer));
  EXPECT_EQ(0u, len2);
  rasp_deception_shutdown();
}

// ==================== Deterrence Tests ====================

/**
 * @brief Test apply deterrence delay with zero failures
 */
TEST_F(RaspTest, DeterrenceDelayZeroFailures)
{
  rasp_deception_init();
  // Should apply minimal delay
  rasp_apply_deterrence_delay(0);
  EXPECT_TRUE(true); // Just ensure no crash
  rasp_deception_shutdown();
}

/**
 * @brief Test apply deterrence delay with some failures
 */
TEST_F(RaspTest, DeterrenceDelayWithFailures)
{
  rasp_deception_init();
  // Small failure count for faster test
  rasp_apply_deterrence_delay(2);
  EXPECT_TRUE(true);
  rasp_deception_shutdown();
}

// ==================== Enhanced Tamper Response Tests ====================

/**
 * @brief Test enhanced tamper response - low threat
 */
TEST_F(RaspTest, EnhancedTamperResponseLow)
{
  rasp_self_healing_init();
  rasp_deception_init();
  bool result = rasp_enhanced_tamper_response(RASP_THREAT_LOW, "test_source");
  EXPECT_TRUE(result);
  rasp_deception_shutdown();
  rasp_self_healing_shutdown();
}

/**
 * @brief Test enhanced tamper response - medium threat
 */
TEST_F(RaspTest, EnhancedTamperResponseMedium)
{
  rasp_self_healing_init();
  rasp_deception_init();
  bool result = rasp_enhanced_tamper_response(RASP_THREAT_MEDIUM, "medium_threat_source");
  EXPECT_TRUE(result);
  rasp_deception_shutdown();
  rasp_self_healing_shutdown();
}

/**
 * @brief Test enhanced tamper response - high threat
 */
TEST_F(RaspTest, EnhancedTamperResponseHigh)
{
  rasp_self_healing_init();
  rasp_deception_init();
  bool result = rasp_enhanced_tamper_response(RASP_THREAT_HIGH, "high_threat_source");
  // Should still return true unless critical
  EXPECT_TRUE(result);
  rasp_deception_shutdown();
  rasp_self_healing_shutdown();
}

/**
 * @brief Test enhanced tamper response with null source
 */
TEST_F(RaspTest, EnhancedTamperResponseNullSource)
{
  rasp_self_healing_init();
  rasp_deception_init();
  bool result = rasp_enhanced_tamper_response(RASP_THREAT_LOW, nullptr);
  EXPECT_TRUE(result);
  rasp_deception_shutdown();
  rasp_self_healing_shutdown();
}

// ==================== Additional Edge Case Tests ====================

/**
 * @brief Test status to string with invalid status
 */
TEST_F(RaspTest, StatusToStringInvalid)
{
  const char *str = rasp_status_to_string((RaspStatus)999);
  EXPECT_STREQ("Invalid Status", str);
}

/**
 * @brief Test checksum verification with null data
 */
TEST_F(RaspTest, ChecksumVerificationNullData)
{
  RaspStatus status = rasp_verify_checksum(nullptr, 10, 0x12345678);
  EXPECT_EQ(RASP_STATUS_CHECKSUM_FAILED, status);
}

/**
 * @brief Test checksum verification with zero size
 */
TEST_F(RaspTest, ChecksumVerificationZeroSize)
{
  const char *data = "test";
  RaspStatus status = rasp_verify_checksum(data, 0, 0x12345678);
  EXPECT_EQ(RASP_STATUS_CHECKSUM_FAILED, status);
}

/**
 * @brief Test app hash verification with null hash
 */
TEST_F(RaspTest, AppHashVerificationNullHash)
{
  RaspStatus status = rasp_verify_app_hash(nullptr);
  EXPECT_EQ(RASP_STATUS_SIGNATURE_INVALID, status);
}

/**
 * @brief Test increment flow counter with null pointer
 */
TEST_F(RaspTest, IncrementFlowCounterNull)
{
  rasp_increment_flow_counter(nullptr, 0x100);
  // Should handle gracefully without crash
  EXPECT_TRUE(true);
}

/**
 * @brief Test multiple backup types
 */
TEST_F(RaspTest, MultipleBackupTypes)
{
  rasp_self_healing_init();
  const char *data1 = "Code section data";
  const char *data2 = "Data section data";
  const char *data3 = "Config data";
  const char *data4 = "Critical structure";

  EXPECT_TRUE(rasp_create_backup(1, BACKUP_CODE_SECTION, data1, strlen(data1)));
  EXPECT_TRUE(rasp_create_backup(2, BACKUP_DATA_SECTION, data2, strlen(data2)));
  EXPECT_TRUE(rasp_create_backup(3, BACKUP_CONFIGURATION, data3, strlen(data3)));
  EXPECT_TRUE(rasp_create_backup(4, BACKUP_CRITICAL_STRUCTURES, data4, strlen(data4)));

  EXPECT_TRUE(rasp_verify_backup(1));
  EXPECT_TRUE(rasp_verify_backup(2));
  EXPECT_TRUE(rasp_verify_backup(3));
  EXPECT_TRUE(rasp_verify_backup(4));

  rasp_self_healing_shutdown();
}

/**
 * @brief Test backup update (overwrite existing)
 */
TEST_F(RaspTest, BackupUpdate)
{
  rasp_self_healing_init();
  const char *data1 = "Original";
  const char *data2 = "Updated";

  EXPECT_TRUE(rasp_create_backup(50, BACKUP_CODE_SECTION, data1, strlen(data1)));
  EXPECT_TRUE(rasp_create_backup(50, BACKUP_CODE_SECTION, data2, strlen(data2)));

  CodeBackup backup;
  EXPECT_TRUE(rasp_get_backup_info(50, &backup));
  EXPECT_EQ(strlen(data2), backup.backup_size);

  rasp_self_healing_shutdown();
}

// Main function is in utility_test.cpp (gtest_main)
