/**
 * @file rasp.h
 * @brief Runtime Application Self-Protection (RASP) implementation
 *
 * This module provides runtime security mechanisms to protect the application
 * from tampering, debugging, hooking, and running on compromised devices:
 * - Checksum verification
 * - Application hash and signature validation
 * - Debugger detection and attachment prevention
 * - Hook attack detection
 * - Tamper detection and response
 * - Control flow integrity verification
 * - Insecure device detection
 *
 * @warning These protections should be used in production builds only.
 * @note Some features may have performance impact and should be used judiciously.
 */

#ifndef RASP_H
#define RASP_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

// ==================== Configuration ====================

/// @brief Enable RASP in release builds only
#ifndef NDEBUG
#define RASP_ENABLED 0
#else
#define RASP_ENABLED 1
#endif

/// @brief RASP security level (1-5, higher = more checks)
#ifndef RASP_LEVEL
#define RASP_LEVEL 3
#endif

/// @brief Enable tamper response actions
#define RASP_TAMPER_RESPONSE_ENABLED 1

/// @brief Enable automatic termination on tamper detection
#define RASP_AUTO_TERMINATE 1

// ==================== Status Codes ====================

/**
 * @enum RaspStatus
 * @brief RASP operation status codes
 */
typedef enum {
  RASP_STATUS_OK = 0,              ///< No threat detected
  RASP_STATUS_DEBUGGER_DETECTED,   ///< Debugger is attached
  RASP_STATUS_HOOK_DETECTED,       ///< Function hook detected
  RASP_STATUS_TAMPER_DETECTED,     ///< Code tampering detected
  RASP_STATUS_CHECKSUM_FAILED,     ///< Checksum verification failed
  RASP_STATUS_SIGNATURE_INVALID,   ///< Signature validation failed
  RASP_STATUS_INSECURE_DEVICE,     ///< Device security compromised
  RASP_STATUS_CONTROL_FLOW_ERROR,  ///< Control flow integrity violation
  RASP_STATUS_INIT_FAILED,         ///< Initialization failed
  RASP_STATUS_UNKNOWN_ERROR        ///< Unknown error occurred
} RaspStatus;

/**
 * @enum RaspThreatLevel
 * @brief Severity level of detected threats
 */
typedef enum {
  RASP_THREAT_NONE = 0,    ///< No threat
  RASP_THREAT_LOW = 1,     ///< Low severity threat
  RASP_THREAT_MEDIUM = 2,  ///< Medium severity threat
  RASP_THREAT_HIGH = 3,    ///< High severity threat
  RASP_THREAT_CRITICAL = 4 ///< Critical threat, immediate action required
} RaspThreatLevel;

// ==================== Initialization ====================

/**
 * @brief Initialize RASP protection system
 *
 * This function must be called at application startup to initialize
 * all RASP protection mechanisms. It performs initial security checks
 * and sets up monitoring systems.
 *
 * @return RASP_STATUS_OK on success, error code otherwise
 */
RaspStatus rasp_initialize(void);

/**
 * @brief Shutdown RASP system and clean up resources
 */
void rasp_shutdown(void);

/**
 * @brief Check if RASP is initialized and active
 * @return true if RASP is active, false otherwise
 */
bool rasp_is_active(void);

// ==================== Checksum Verification ====================

/**
 * @brief Calculate checksum of a memory region
 *
 * Computes a checksum for the specified memory region using
 * CRC32 algorithm. This can be used to verify code integrity.
 *
 * @param data Pointer to memory region
 * @param size Size of memory region in bytes
 * @return Calculated checksum value
 */
uint32_t rasp_calculate_checksum(const void *data, size_t size);

/**
 * @brief Verify checksum of a memory region
 *
 * Compares calculated checksum with expected value to detect
 * tampering or code modification.
 *
 * @param data Pointer to memory region
 * @param size Size of memory region in bytes
 * @param expected_checksum Expected checksum value
 * @return RASP_STATUS_OK if checksum matches, RASP_STATUS_CHECKSUM_FAILED otherwise
 */
RaspStatus rasp_verify_checksum(const void *data, size_t size, uint32_t expected_checksum);

/**
 * @brief Verify integrity of critical code sections
 *
 * Performs checksum verification on predefined critical code sections
 * to detect runtime tampering.
 *
 * @return RASP_STATUS_OK if all checks pass, error code otherwise
 */
RaspStatus rasp_verify_code_integrity(void);

// ==================== Application Hash and Signature ====================

/**
 * @brief Calculate hash of the application binary
 *
 * Computes SHA-256 hash of the running application binary file.
 * This can be used to verify the application hasn't been modified.
 *
 * @param hash_out Buffer to store hash (must be at least 32 bytes)
 * @return RASP_STATUS_OK on success, error code otherwise
 */
RaspStatus rasp_calculate_app_hash(uint8_t *hash_out);

/**
 * @brief Verify application hash against expected value
 *
 * Compares calculated application hash with expected value.
 *
 * @param expected_hash Expected hash value (32 bytes)
 * @return RASP_STATUS_OK if hash matches, error code otherwise
 */
RaspStatus rasp_verify_app_hash(const uint8_t *expected_hash);

/**
 * @brief Verify digital signature of the application
 *
 * Validates the digital signature of the application binary
 * using embedded signature information.
 *
 * @return RASP_STATUS_OK if signature is valid, RASP_STATUS_SIGNATURE_INVALID otherwise
 */
RaspStatus rasp_verify_signature(void);

// ==================== Debugger Detection ====================

/**
 * @brief Detect if a debugger is attached
 *
 * Uses platform-specific techniques to detect debugger presence:
 * - Windows: IsDebuggerPresent(), CheckRemoteDebuggerPresent()
 * - Linux: /proc/self/status, ptrace
 *
 * @return true if debugger detected, false otherwise
 */
bool rasp_detect_debugger(void);

/**
 * @brief Prevent debugger from attaching
 *
 * Implements anti-debugging techniques to prevent debuggers
 * from attaching to the process.
 *
 * @return RASP_STATUS_OK on success, error code otherwise
 */
RaspStatus rasp_prevent_debugging(void);

/**
 * @brief Continuous debugger monitoring
 *
 * Periodically checks for debugger presence and takes action
 * if detected. Should be called regularly during application runtime.
 *
 * @return RASP_STATUS_OK if no debugger, RASP_STATUS_DEBUGGER_DETECTED otherwise
 */
RaspStatus rasp_monitor_debugger(void);

// ==================== Hook Detection ====================

/**
 * @brief Detect if a function has been hooked
 *
 * Checks if the specified function's entry point has been modified,
 * which is a common hooking technique.
 *
 * @param func_ptr Pointer to the function to check
 * @param expected_bytes Expected first bytes of the function (can be NULL)
 * @param num_bytes Number of bytes to check
 * @return true if hook detected, false otherwise
 */
bool rasp_detect_function_hook(void *func_ptr, const uint8_t *expected_bytes, size_t num_bytes);

/**
 * @brief Detect inline hooks in critical functions
 *
 * Scans predefined critical functions for common hooking patterns.
 *
 * @return RASP_STATUS_OK if no hooks found, RASP_STATUS_HOOK_DETECTED otherwise
 */
RaspStatus rasp_detect_hooks(void);

/**
 * @brief Detect IAT (Import Address Table) hooking
 *
 * Checks if any imported function addresses have been modified.
 *
 * @return true if IAT hook detected, false otherwise
 */
bool rasp_detect_iat_hook(void);

// ==================== Tamper Detection ====================

/**
 * @brief Detect code tampering
 *
 * Performs comprehensive tampering checks including:
 * - Code section integrity
 * - Critical data structures
 * - Memory protections
 *
 * @return RASP_STATUS_OK if no tampering, RASP_STATUS_TAMPER_DETECTED otherwise
 */
RaspStatus rasp_detect_tampering(void);

/**
 * @brief Respond to detected tampering
 *
 * Takes appropriate action when tampering is detected:
 * - Log the event
 * - Clear sensitive data
 * - Terminate application (if configured)
 *
 * @param threat_level Severity of the detected threat
 */
void rasp_respond_to_tamper(RaspThreatLevel threat_level);

/**
 * @brief Verify memory region hasn't been modified
 *
 * Checks if a memory region maintains its expected content.
 *
 * @param addr Memory address to check
 * @param expected_data Expected data
 * @param size Size in bytes
 * @return true if memory matches, false if modified
 */
bool rasp_verify_memory(const void *addr, const void *expected_data, size_t size);

// ==================== Control Flow Integrity ====================

/**
 * @brief Initialize control flow counter
 *
 * Sets up control flow integrity checking for a code section.
 *
 * @param section_id Unique identifier for the code section
 * @return Initial counter value
 */
uint32_t rasp_init_flow_counter(uint32_t section_id);

/**
 * @brief Increment control flow counter
 *
 * Should be called at specific points in code to track execution flow.
 *
 * @param counter Pointer to counter variable
 * @param section_id Section identifier
 */
void rasp_increment_flow_counter(uint32_t *counter, uint32_t section_id);

/**
 * @brief Verify control flow counter
 *
 * Validates that control flow counter has the expected value,
 * indicating no flow manipulation occurred.
 *
 * @param counter Current counter value
 * @param expected Expected counter value
 * @param section_id Section identifier
 * @return RASP_STATUS_OK if flow is valid, RASP_STATUS_CONTROL_FLOW_ERROR otherwise
 */
RaspStatus rasp_verify_flow_counter(uint32_t counter, uint32_t expected, uint32_t section_id);

// ==================== Device Security ====================

/**
 * @brief Detect if device security is compromised
 *
 * Checks for indicators of compromised device:
 * - Root/jailbreak detection (if applicable)
 * - Suspicious system modifications
 * - Known malware presence
 * - Disabled security features
 *
 * @return RASP_STATUS_OK if device is secure, RASP_STATUS_INSECURE_DEVICE otherwise
 */
RaspStatus rasp_detect_insecure_device(void);

/**
 * @brief Check if running in emulator or VM
 *
 * Detects virtual machine or emulator environment which might
 * indicate analysis environment.
 *
 * @return true if emulator/VM detected, false otherwise
 */
bool rasp_detect_emulator(void);

/**
 * @brief Verify system file integrity
 *
 * Checks if critical system files have been modified.
 *
 * @return true if system files are intact, false if modified
 */
bool rasp_verify_system_files(void);

// ==================== Comprehensive Protection ====================

/**
 * @brief Perform all RASP security checks
 *
 * Runs a complete suite of security checks including:
 * - Debugger detection
 * - Hook detection
 * - Tamper detection
 * - Device security check
 * - Code integrity verification
 *
 * This should be called periodically during application runtime.
 *
 * @return RASP_STATUS_OK if all checks pass, error code of first failure otherwise
 */
RaspStatus rasp_perform_security_check(void);

/**
 * @brief Get string description of RASP status
 *
 * @param status RASP status code
 * @return Human-readable status description
 */
const char *rasp_status_to_string(RaspStatus status);

/**
 * @brief Get current threat level
 *
 * Returns the highest threat level detected by recent checks.
 *
 * @return Current threat level
 */
RaspThreatLevel rasp_get_threat_level(void);

// ==================== Obfuscation Integration ====================

/**
 * @brief Obfuscated RASP check (harder to detect)
 *
 * Performs security checks with additional obfuscation to make
 * them harder to locate and bypass.
 *
 * @return Obfuscated status code
 */
int rasp_obfuscated_check(void);

/**
 * @brief Hidden checksum verification
 *
 * Performs checksum verification with obfuscated implementation.
 *
 * @param data Data to verify
 * @param size Size of data
 * @param expected Expected checksum (obfuscated)
 * @return Obfuscated result (0 = pass, non-zero = fail)
 */
int rasp_hidden_checksum_verify(const void *data, size_t size, uint32_t expected);

// ==================== Self-Healing (Repair) Mechanism ====================

/**
 * @enum RepairResult
 * @brief Result of self-healing repair operation
 */
typedef enum {
  REPAIR_SUCCESS = 0,           ///< Repair completed successfully
  REPAIR_PARTIAL,               ///< Some components repaired, others failed
  REPAIR_FAILED,                ///< Repair failed
  REPAIR_NOT_NEEDED,            ///< No repair needed
  REPAIR_BACKUP_NOT_FOUND       ///< Backup data not available
} RepairResult;

/**
 * @enum BackupType
 * @brief Type of backup for self-healing
 */
typedef enum {
  BACKUP_CODE_SECTION = 0,      ///< Backup of code section
  BACKUP_DATA_SECTION,          ///< Backup of data section
  BACKUP_CONFIGURATION,         ///< Backup of configuration
  BACKUP_CRITICAL_STRUCTURES    ///< Backup of critical data structures
} BackupType;

/**
 * @struct CodeBackup
 * @brief Structure to store encrypted code backup
 */
typedef struct {
  uint32_t section_id;          ///< Section identifier
  BackupType type;              ///< Backup type
  void *backup_data;            ///< Encrypted backup data
  size_t backup_size;           ///< Size of backup
  uint32_t original_checksum;   ///< Checksum of original data
  uint8_t encryption_key[32];   ///< Key for backup encryption
  bool is_valid;                ///< Backup validity flag
} CodeBackup;

/**
 * @brief Initialize self-healing system
 * @return True if successful, false on error
 */
bool rasp_self_healing_init(void);

/**
 * @brief Shutdown self-healing system
 */
void rasp_self_healing_shutdown(void);

/**
 * @brief Create backup of critical code section
 *
 * @param section_id Unique section identifier
 * @param type Type of backup
 * @param data Pointer to data to backup
 * @param size Size of data
 * @return True if backup created successfully
 */
bool rasp_create_backup(uint32_t section_id, BackupType type,
                        const void *data, size_t size);

/**
 * @brief Attempt to repair tampered code section
 *
 * @param section_id Section identifier to repair
 * @param target_address Address where to restore data
 * @return RepairResult indicating outcome
 */
RepairResult rasp_repair_section(uint32_t section_id, void* target_address);

/**
 * @brief Attempt to repair all detected tampering
 *
 * @param repaired_count Output count of successfully repaired sections
 * @return RepairResult indicating overall outcome
 */
RepairResult rasp_repair_all(uint32_t* repaired_count);

/**
 * @brief Verify backup integrity
 *
 * @param section_id Section identifier
 * @return True if backup is valid and uncorrupted
 */
bool rasp_verify_backup(uint32_t section_id);

/**
 * @brief Get backup status for a section
 *
 * @param section_id Section identifier
 * @param backup Output pointer for backup info
 * @return True if backup exists
 */
bool rasp_get_backup_info(uint32_t section_id, CodeBackup* backup);

// ==================== Deception & Deterrence ====================

/**
 * @enum DeceptionType
 * @brief Types of deception responses
 */
typedef enum {
  DECEPTION_NONE = 0,           ///< No deception
  DECEPTION_FAKE_DATA,          ///< Return fake/honeypot data
  DECEPTION_SLOW_RESPONSE,      ///< Artificially slow down responses
  DECEPTION_RANDOM_ERRORS,      ///< Return random error codes
  DECEPTION_FAKE_SUCCESS,       ///< Pretend operation succeeded
  DECEPTION_INFINITE_LOOP,      ///< Trap attacker in infinite loop
  DECEPTION_CRASH_DELAY         ///< Delayed crash to hide detection
} DeceptionType;

/**
 * @struct DeceptionResponse
 * @brief Configured deception response
 */
typedef struct {
  RaspThreatLevel trigger_level;    ///< Threat level that triggers this response
  DeceptionType type;               ///< Type of deception to apply
  uint32_t duration_ms;             ///< Duration in milliseconds (if applicable)
  void *fake_data;                  ///< Fake data to return (if applicable)
  size_t fake_data_size;            ///< Size of fake data
  bool is_active;                   ///< Response active flag
} DeceptionResponse;

/**
 * @brief Initialize deception system
 * @return True if successful
 */
bool rasp_deception_init(void);

/**
 * @brief Shutdown deception system
 */
void rasp_deception_shutdown(void);

/**
 * @brief Configure deception response for threat level
 *
 * @param trigger_level Threat level that triggers response
 * @param type Type of deception
 * @param fake_data Fake data to return (can be NULL)
 * @param fake_data_size Size of fake data
 * @return True if configured successfully
 */
bool rasp_configure_deception(RaspThreatLevel trigger_level,
                              DeceptionType type,
                              const void *fake_data,
                              size_t fake_data_size);

/**
 * @brief Execute deception response based on current threat level
 *
 * @param threat_level Current threat level
 * @return True if deception was applied
 */
bool rasp_execute_deception(RaspThreatLevel threat_level);

/**
 * @brief Get fake/honeypot data for attackers
 *
 * @param data_type Type of data requested
 * @param buffer Output buffer for fake data
 * @param buffer_size Size of output buffer
 * @return Size of data written, 0 if not configured
 */
size_t rasp_get_honeypot_data(const char* data_type,
                              void *buffer, size_t buffer_size);

/**
 * @brief Apply deterrence delay
 *
 * Introduces artificial delay to slow down automated attacks.
 * Delay increases exponentially with consecutive failures.
 *
 * @param failure_count Number of consecutive failures
 */
void rasp_apply_deterrence_delay(uint32_t failure_count);

/**
 * @brief Enhanced tamper response with deception
 *
 * Takes action when tampering is detected, including:
 * - Self-healing attempt
 * - Deception activation
 * - Deterrence measures
 * - Optional termination
 *
 * @param threat_level Severity of detected threat
 * @param source_info Description of tamper source
 * @return True if situation was handled (app can continue)
 */
bool rasp_enhanced_tamper_response(RaspThreatLevel threat_level,
                                   const char *source_info);

#ifdef __cplusplus
}

#endif

#endif // RASP_H
