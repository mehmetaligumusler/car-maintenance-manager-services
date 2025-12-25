#ifndef TRANSMISSION_TEST_ACCESS_H
#define TRANSMISSION_TEST_ACCESS_H

#include <functional>
#include "carmaintenance.h"
#include "softHsm.h"
#include "secureCommunication.h"
#include "crypto.h"
#include "rasp.h" // For RASP_STATUS_OK definition

// Define function pointer types for mocking
using MockHsmInit = HSM_RV (*)(HSMContext*, const char*);
using MockHsmOpenSession = HSM_RV (*)(HSMContext*, HSM_SLOT_ID, HSM_FLAGS, HSM_SESSION_HANDLE*);
using MockScInit = SCError (*)(void);
using MockScConnectionCreate = SCError (*)(SecureConnection*, const TLSConfig*);
using MockRsaGenerate = bool (*)(RSAKeyPair*, uint32_t);
using MockRaspDetect = bool (*)(void);
using MockRaspVerify = RaspStatus (*)(void);
using MockRaspRespond = void (*)(RaspThreatLevel);
using MockSecureMalloc = void* (*)(size_t);
using MockSecureFree = void (*)(void*, size_t);
using MockDeviceInit = bool (*)(void);
using MockCreateSecureSession = bool (*)(SessionInfo*);

/**
 * @brief Test Access Class for transmission_security.cpp
 * 
 * Provides static methods to inject mocks and reset internal state 
 * of the transmission security module. This class is only available
 * when ENABLE_CARMAINTENANCE_TEST is defined.
 */
class TransmissionTestAccess {
public:
    // Reset all internal static boolean flags (hsm_initialized, tls_initialized, session_active)
    // and free global pointers if they are set (to prevent leaks during test teardown)
    static void reset_state();

    // Inject mocks. Pass nullptr to restore original function.
    static void set_hsm_init_mock(MockHsmInit mock);
    static void set_hsm_open_session_mock(MockHsmOpenSession mock);
    static void set_sc_init_mock(MockScInit mock);
    static void set_sc_connection_create_mock(MockScConnectionCreate mock);
    static void set_rsa_generate_keypair_mock(MockRsaGenerate mock);
    static void set_rasp_detect_debugger_mock(MockRaspDetect mock);
    static void set_rasp_respond_to_tamper_mock(MockRaspRespond mock);
    static void set_rasp_verify_code_integrity_mock(MockRaspVerify mock);
    static void set_device_security_init_mock(MockDeviceInit mock);
    static void set_validate_device_and_version_mock(MockDeviceInit mock);
    static void set_secure_malloc_mock(MockSecureMalloc mock);
    static void set_secure_free_mock(MockSecureFree mock);
    static void set_create_secure_session_mock(MockCreateSecureSession mock);
};

#endif // TRANSMISSION_TEST_ACCESS_H
