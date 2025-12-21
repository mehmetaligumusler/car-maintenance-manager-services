/**
 * @file hardwareSecurity.h
 * @brief Hardware security verification and detection
 *
 * This module provides technical controls for verifying hardware security:
 * - Secure boot status detection
 * - Hardware-backed storage availability
 * - TPM/HSM presence detection
 * - Emulator/VM detection
 * - Hardware debugging interface detection
 */

#ifndef HARDWARE_SECURITY_H
#define HARDWARE_SECURITY_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

// ==================== Hardware Security Flags ====================

/// @enum HardwareSecurityLevel
/// @brief Overall hardware security level assessment
typedef enum {
  HW_SECURITY_NONE = 0,      ///< No hardware security features detected
  HW_SECURITY_BASIC = 1,     ///< Basic hardware security (standard PC)
  HW_SECURITY_MODERATE = 2,  ///< Moderate security (TPM, UEFI Secure Boot)
  HW_SECURITY_HIGH = 3,      ///< High security (HSM, verified boot)
  HW_SECURITY_MAXIMUM = 4    ///< Maximum security (certified hardware)
} HardwareSecurityLevel;

/// @enum VirtualizationType
/// @brief Type of virtualization detected
typedef enum {
  VIRT_NONE = 0,           ///< No virtualization detected
  VIRT_VMWARE = 1,         ///< VMware detected
  VIRT_VIRTUALBOX = 2,     ///< VirtualBox detected
  VIRT_HYPERV = 3,         ///< Hyper-V detected
  VIRT_KVM = 4,            ///< KVM detected
  VIRT_QEMU = 5,           ///< QEMU detected
  VIRT_XEN = 6,            ///< Xen detected
  VIRT_DOCKER = 7,         ///< Docker container detected
  VIRT_UNKNOWN = 255       ///< Unknown virtualization
} VirtualizationType;

/// @enum DebugInterface
/// @brief Hardware debug interface status
typedef enum {
  DEBUG_INTERFACE_NONE = 0,     ///< No debug interface detected
  DEBUG_INTERFACE_JTAG = 1,     ///< JTAG debugging detected
  DEBUG_INTERFACE_SWD = 2,      ///< SWD debugging detected
  DEBUG_INTERFACE_UART = 3,     ///< UART console detected
  DEBUG_INTERFACE_USB = 4       ///< USB debug interface detected
} DebugInterface;

// ==================== Hardware Security Status ====================

/// @struct HardwareSecurityStatus
/// @brief Complete hardware security status
typedef struct {
  HardwareSecurityLevel overall_level;   ///< Overall security level
  bool secure_boot_enabled;               ///< UEFI Secure Boot status
  bool tpm_present;                        ///< TPM (Trusted Platform Module) present
  uint8_t tpm_version;                     ///< TPM version (1, 2, or 0 if none)
  bool hsm_available;                      ///< Hardware Security Module available
  bool hardware_backed_keystore;           ///< Hardware-backed key storage
  VirtualizationType virtualization;       ///< Virtualization type
  bool is_emulator;                        ///< Running in emulator
  DebugInterface debug_interface;          ///< Debug interface detected
  bool memory_encryption_enabled;          ///< Memory encryption (AMD SME/SEV, Intel TME)
  bool cpu_security_features;              ///< CPU security features enabled
  uint32_t security_score;                 ///< Security score (0-100)
  uint32_t checksum;                       ///< Integrity checksum
} HardwareSecurityStatus;

/// @struct CPUSecurityFeatures
/// @brief CPU security feature status
typedef struct {
  bool nx_bit;                  ///< NX (No Execute) bit support
  bool aslr_supported;          ///< ASLR support
  bool smep;                    ///< Supervisor Mode Execution Prevention
  bool smap;                    ///< Supervisor Mode Access Prevention
  bool cet;                     ///< Control-flow Enforcement Technology
  bool ibrs;                    ///< Indirect Branch Restricted Speculation
  bool ibpb;                    ///< Indirect Branch Predictor Barrier
  bool stibp;                   ///< Single Thread Indirect Branch Predictors
  bool ssbd;                    ///< Speculative Store Bypass Disable
  bool memory_tagging;          ///< Memory Tagging Extension (ARM)
} CPUSecurityFeatures;

/// @struct SystemFileIntegrity
/// @brief System file integrity status
typedef struct {
  bool os_files_verified;       ///< OS system files verified
  bool boot_files_verified;     ///< Boot files verified
  bool driver_signatures_valid; ///< Driver signatures valid
  bool security_software_active;///< Security software running
  uint32_t last_scan_time;      ///< Last integrity scan timestamp
  uint32_t violations_detected; ///< Number of violations
} SystemFileIntegrity;

// ==================== Detection Functions ====================

/**
 * @brief Initialize hardware security module
 * @return True if successful, false on error
 */
bool hardware_security_init(void);

/**
 * @brief Shutdown hardware security module
 */
void hardware_security_shutdown(void);

/**
 * @brief Get complete hardware security status
 * @param out_status Output pointer for status
 * @return True if successful, false on error
 */
bool hardware_security_get_status(HardwareSecurityStatus* out_status);

/**
 * @brief Check if secure boot is enabled
 * @return True if secure boot is enabled
 */
bool hardware_security_is_secure_boot(void);

/**
 * @brief Check if TPM is present and version
 * @param out_version Output for TPM version (1 or 2)
 * @return True if TPM is present
 */
bool hardware_security_has_tpm(uint8_t* out_version);

/**
 * @brief Check if hardware-backed key storage is available
 * @return True if available
 */
bool hardware_security_has_keystore(void);

/**
 * @brief Detect virtualization/emulator
 * @param out_type Output for virtualization type
 * @return True if virtualization detected
 */
bool hardware_security_detect_virtualization(VirtualizationType* out_type);

/**
 * @brief Check if running in emulator
 * @return True if emulator detected
 */
bool hardware_security_is_emulator(void);

/**
 * @brief Detect hardware debug interfaces
 * @param out_interface Output for debug interface type
 * @return True if debug interface detected
 */
bool hardware_security_detect_debug_interface(DebugInterface* out_interface);

/**
 * @brief Get CPU security features
 * @param out_features Output for CPU features
 * @return True if successful
 */
bool hardware_security_get_cpu_features(CPUSecurityFeatures* out_features);

/**
 * @brief Verify system file integrity
 * @param out_integrity Output for integrity status
 * @return True if verification completed
 */
bool hardware_security_verify_system_files(SystemFileIntegrity* out_integrity);

/**
 * @brief Calculate security score based on all factors
 * @return Security score (0-100)
 */
uint32_t hardware_security_calculate_score(void);

/**
 * @brief Check if hardware security meets minimum requirements
 * @param minimum_level Minimum required security level
 * @return True if requirements met
 */
bool hardware_security_meets_requirements(HardwareSecurityLevel minimum_level);

// ==================== Response Functions ====================

/**
 * @brief Action to take when insecure hardware detected
 * @param status Current security status
 * @return True if action was taken
 */
bool hardware_security_on_violation(const HardwareSecurityStatus* status);

/**
 * @brief Log hardware security status for audit
 * @param output_path Path to log file
 * @return True if successful
 */
bool hardware_security_log_status(const char* output_path);

#ifdef __cplusplus
}

#endif

#endif // HARDWARE_SECURITY_H
