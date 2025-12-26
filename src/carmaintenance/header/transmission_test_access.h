/**
 * @file transmission_test_access.h
 * @brief Test access utilities for transmission security module testing
 * 
 * This header provides mock injection capabilities for unit testing
 * the transmission security functionality without requiring actual
 * hardware or network dependencies.
 */

#ifndef TRANSMISSION_TEST_ACCESS_H
#define TRANSMISSION_TEST_ACCESS_H

#include <functional>
#include "carmaintenance.h"
#include "softHsm.h"
#include "secureCommunication.h"
#include "crypto.h"
#include "rasp.h" // For RASP_STATUS_OK definition

/** @brief Mock function type for HSM initialization */
using MockHsmInit = HSM_RV (*)(HSMContext*, const char*);
/** @brief Mock function type for HSM session opening */
using MockHsmOpenSession = HSM_RV (*)(HSMContext*, HSM_SLOT_ID, HSM_FLAGS, HSM_SESSION_HANDLE*);
/** @brief Mock function type for secure communication initialization */
using MockScInit = SCError (*)(void);
/** @brief Mock function type for secure connection creation */
using MockScConnectionCreate = SCError (*)(SecureConnection*, const TLSConfig*);
/** @brief Mock function type for RSA keypair generation */
using MockRsaGenerate = bool (*)(RSAKeyPair*, uint32_t);
/** @brief Mock function type for RASP debugger detection */
using MockRaspDetect = bool (*)(void);
/** @brief Mock function type for RASP code integrity verification */
using MockRaspVerify = RaspStatus (*)(void);
/** @brief Mock function type for RASP tamper response */
using MockRaspRespond = void (*)(RaspThreatLevel);
/** @brief Mock function type for secure memory allocation */
using MockSecureMalloc = void* (*)(size_t);
/** @brief Mock function type for secure memory deallocation */
using MockSecureFree = void (*)(void*, size_t);
/** @brief Mock function type for device initialization */
using MockDeviceInit = bool (*)(void);
/** @brief Mock function type for secure session creation */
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
    /**
     * @brief Resets all internal static state and frees global pointers
     * 
     * Clears hsm_initialized, tls_initialized, session_active flags
     * and frees any allocated pointers to prevent test memory leaks.
     */
    static void reset_state();

    /**
     * @brief Sets the HSM initialization mock function
     * @param mock Function pointer to mock, or nullptr to restore original
     */
    static void set_hsm_init_mock(MockHsmInit mock);

    /**
     * @brief Sets the HSM open session mock function
     * @param mock Function pointer to mock, or nullptr to restore original
     */
    static void set_hsm_open_session_mock(MockHsmOpenSession mock);

    /**
     * @brief Sets the secure communication init mock function
     * @param mock Function pointer to mock, or nullptr to restore original
     */
    static void set_sc_init_mock(MockScInit mock);

    /**
     * @brief Sets the secure connection create mock function
     * @param mock Function pointer to mock, or nullptr to restore original
     */
    static void set_sc_connection_create_mock(MockScConnectionCreate mock);

    /**
     * @brief Sets the RSA keypair generation mock function
     * @param mock Function pointer to mock, or nullptr to restore original
     */
    static void set_rsa_generate_keypair_mock(MockRsaGenerate mock);

    /**
     * @brief Sets the RASP debugger detection mock function
     * @param mock Function pointer to mock, or nullptr to restore original
     */
    static void set_rasp_detect_debugger_mock(MockRaspDetect mock);

    /**
     * @brief Sets the RASP tamper response mock function
     * @param mock Function pointer to mock, or nullptr to restore original
     */
    static void set_rasp_respond_to_tamper_mock(MockRaspRespond mock);

    /**
     * @brief Sets the RASP code integrity verification mock function
     * @param mock Function pointer to mock, or nullptr to restore original
     */
    static void set_rasp_verify_code_integrity_mock(MockRaspVerify mock);

    /**
     * @brief Sets the device security init mock function
     * @param mock Function pointer to mock, or nullptr to restore original
     */
    static void set_device_security_init_mock(MockDeviceInit mock);

    /**
     * @brief Sets the device and version validation mock function
     * @param mock Function pointer to mock, or nullptr to restore original
     */
    static void set_validate_device_and_version_mock(MockDeviceInit mock);

    /**
     * @brief Sets the secure malloc mock function
     * @param mock Function pointer to mock, or nullptr to restore original
     */
    static void set_secure_malloc_mock(MockSecureMalloc mock);

    /**
     * @brief Sets the secure free mock function
     * @param mock Function pointer to mock, or nullptr to restore original
     */
    static void set_secure_free_mock(MockSecureFree mock);

    /**
     * @brief Sets the secure session creation mock function
     * @param mock Function pointer to mock, or nullptr to restore original
     */
    static void set_create_secure_session_mock(MockCreateSecureSession mock);
};

#endif // TRANSMISSION_TEST_ACCESS_H
