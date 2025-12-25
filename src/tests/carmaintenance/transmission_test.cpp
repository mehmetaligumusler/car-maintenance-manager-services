#include <gtest/gtest.h>
#include "carmaintenance.h"
#include "transmission_test_access.h"
#include <cstring>

// Mocks
static HSM_RV MockHsmInitSuccess(HSMContext*, const char*) { return HSM_OK; }
static HSM_RV MockHsmInitFail(HSMContext*, const char*) { return HSM_GENERAL_ERROR; }
static HSM_RV MockHsmOpenSuccess(HSMContext*, HSM_SLOT_ID, HSM_FLAGS, HSM_SESSION_HANDLE* hSession) {
    if (hSession) *hSession = 1;
    return HSM_OK; 
}
static SCError MockScInitSuccess(void) { return SC_SUCCESS; }
static SCError MockScInitFail(void) { return SC_ERROR_CONNECTION; }
static SCError MockScConnCreateSuccess(SecureConnection*, const TLSConfig*) { return SC_SUCCESS; }
static bool MockRsaGenSuccess(RSAKeyPair* key, uint32_t) { 
    // Simulate key initialization without slow generation
    if (key) key->is_initialized = true;
    return true; 
}
static bool MockRsaGenFail(RSAKeyPair*, uint32_t) { return false; }
static bool MockRaspDebuggerClean(void) { return false; } // No debugger
static bool MockRaspDebuggerDetected(void) { return true; }
static RaspStatus MockRaspIntegrityOk(void) { return RASP_STATUS_OK; }
static RaspStatus MockRaspIntegrityTampered(void) { return RASP_STATUS_TAMPER_DETECTED; }
static bool MockDeviceInitSuccess(void) { return true; }
static void MockRaspRespondNoExit(RaspThreatLevel) { /* Do nothing to prevent exit() */ }
static void* MockSecureMallocSim(size_t size) { 
    void* ptr = malloc(size); 
    // printf("[DEBUG] Malloc(%zu) -> %p\n", size, ptr); // disabled logging
    if (ptr) memset(ptr, 0, size); 
    return ptr;
}
static void MockSecureFreeSim(void* ptr, size_t) { free(ptr); }



class TransmissionSecurityTest : public ::testing::Test {
protected:
    void SetUp() override {
        TransmissionTestAccess::reset_state();
        // Set default successful mocks for everything to avoid crashes
        TransmissionTestAccess::set_hsm_init_mock(MockHsmInitSuccess);
        TransmissionTestAccess::set_hsm_open_session_mock(MockHsmOpenSuccess);
        TransmissionTestAccess::set_sc_init_mock(MockScInitSuccess);
        TransmissionTestAccess::set_sc_connection_create_mock(MockScConnCreateSuccess);
        TransmissionTestAccess::set_rsa_generate_keypair_mock(MockRsaGenSuccess);
        TransmissionTestAccess::set_rasp_detect_debugger_mock(MockRaspDebuggerClean);
        TransmissionTestAccess::set_rasp_respond_to_tamper_mock(MockRaspRespondNoExit);
        TransmissionTestAccess::set_rasp_verify_code_integrity_mock(MockRaspIntegrityOk);
        TransmissionTestAccess::set_device_security_init_mock(MockDeviceInitSuccess);
        TransmissionTestAccess::set_validate_device_and_version_mock(MockDeviceInitSuccess);
        TransmissionTestAccess::set_secure_malloc_mock(MockSecureMallocSim);
        TransmissionTestAccess::set_secure_free_mock(MockSecureFreeSim);
    }

    void TearDown() override {
        TransmissionTestAccess::reset_state(); // Cleans up and restores real pointers
    }
};

/**
 * @test Verify cleanup runs without crashing (even if nothing initialized)
 */
TEST_F(TransmissionSecurityTest, Cleanup_SafeToCallMultipleTimes) {
    cleanup_device_security();
    cleanup_device_security();
    SUCCEED();
}

/**
 * @test Verify initialization success path (All mocks return success)
 */
TEST_F(TransmissionSecurityTest, Init_Success) {
    bool result = init_device_security();
    EXPECT_TRUE(result) << "Device security init should succeed when all checks pass";
}

/**
 * @test Verify initialization fails if RASP detects debugger
 */
TEST_F(TransmissionSecurityTest, Init_Fails_IfDebuggerDetected) {
    TransmissionTestAccess::set_rasp_detect_debugger_mock(MockRaspDebuggerDetected);
    
    // Capture stdout to verify error message (optional)
    testing::internal::CaptureStdout();
    bool result = init_device_security();
    std::string output = testing::internal::GetCapturedStdout();

    EXPECT_FALSE(result) << "Should fail if debugger detected";
    // Depending on logging implementation, might see "Debugger detected"
}

/**
 * @test Verify initialization fails if HSM Init fails (simulated)
 * Note: init_device_security calls init_hsm_security internally but 
 * failure of HSM is treated as WARNING (non-fatal) in current implementation code.
 * Let's verify it acts as expected (returns true but logs warning).
 */
TEST_F(TransmissionSecurityTest, Init_HsmFailure_IsNonFatal) {
    TransmissionTestAccess::set_hsm_init_mock(MockHsmInitFail);
    
    bool result = init_device_security();
    
    EXPECT_TRUE(result) << "HSM failure should be non-fatal for device init";
    // We implicitly verify it didn't crash
}

/**
 * @test Verify Session Creation Fails if Integrity Check Fails
 */
TEST_F(TransmissionSecurityTest, CreateSession_Fails_IntegrityCheck) {
    TransmissionTestAccess::set_rasp_verify_code_integrity_mock(MockRaspIntegrityTampered);

    bool result = create_transmission_session();
    EXPECT_FALSE(result) << "Should fail session creation if code integrity compromised";
}

