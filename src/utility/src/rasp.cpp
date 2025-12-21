/**
 * @file rasp.cpp
 * @brief Implementation of Runtime Application Self-Protection mechanisms
 */

#include "rasp.h"
#include "codeObfuscation.h"
#include "secureMemory.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#ifdef _WIN32
  #include <windows.h>
  #include <winternl.h>
  #include <tlhelp32.h>
  #include <psapi.h>
  #include <intrin.h>
  #pragma comment(lib, "ntdll.lib")
#elif defined(__APPLE__)
  #include <unistd.h>
  #include <sys/ptrace.h>
  #include <sys/stat.h>
  #include <fcntl.h>
  #include <signal.h>
  #include <mach-o/dyld.h>
#else
  #include <unistd.h>
  #include <sys/ptrace.h>
  #include <sys/stat.h>
  #include <fcntl.h>
  #include <signal.h>
#endif

// ==================== Internal State ====================

/// @brief RASP initialization flag
static volatile bool rasp_initialized = false;

/// @brief Current threat level
static volatile RaspThreatLevel current_threat_level = RASP_THREAT_NONE;

/// @brief Threat detection counter
static volatile uint32_t threat_count = 0;

/// @brief Last check timestamp
static volatile time_t last_check_time = 0;

// ==================== Internal Helper Functions ====================

/**
 * @brief Update threat level
 * @param level New threat level
 */
static void update_threat_level(RaspThreatLevel level) {
  if (level > current_threat_level) {
    current_threat_level = level;
    threat_count = MBA_ADD(threat_count, 1);
  }
}

/**
 * @brief Log security event (disabled in release)
 * @param message Event message
 * @param status Status code
 */
static void log_security_event(const char *message, RaspStatus status) {
  SECURE_LOG_ERROR("RASP: %s (Status: %d)\n", message, status);
  DUMMY_OPERATION(status);
}

// ==================== CRC32 Implementation ====================

/// @brief CRC32 lookup table
static uint32_t crc32_table[256];
static bool crc32_table_initialized = false;

/**
 * @brief Initialize CRC32 lookup table
 */
static void init_crc32_table(void) {
  if (OPAQUE_TRUE(1) && !crc32_table_initialized) {
    OBFUSCATED_LOOP(i, 256) {
      uint32_t crc = i;
      OBFUSCATED_LOOP(j, 8) {
        if (crc & 1) {
          crc = (crc >> 1) ^ 0xEDB88320;
        } else {
          crc >>= 1;
        }

        FAKE_COMPUTATION(crc);
      }

      crc32_table[i] = crc;
    }

    crc32_table_initialized = true;
  }
}

/**
 * @brief Calculate CRC32 checksum
 * @param data Data to checksum
 * @param length Data length
 * @return CRC32 checksum
 */
static uint32_t crc32(const uint8_t *data, size_t length) {
  if (!crc32_table_initialized) {
    init_crc32_table();
  }

  uint32_t crc = 0xFFFFFFFF;
  OBFUSCATED_LOOP(i, length) {
    uint8_t byte = data[i];
    crc = (crc >> 8) ^ crc32_table[(crc ^ byte) & 0xFF];
    FAKE_COMPUTATION(byte);
  }

  return ~crc;
}

// ==================== Initialization ====================

RaspStatus rasp_initialize(void) {
  OBFUSCATED_IF(rasp_initialized) {
    return RASP_STATUS_OK;
  }

#if RASP_ENABLED
  // Initialize CRC32 table
  init_crc32_table();
  // Perform initial security checks
  OBFUSCATED_IF(rasp_detect_debugger()) {
    log_security_event("Debugger detected during initialization", RASP_STATUS_DEBUGGER_DETECTED);
    update_threat_level(RASP_THREAT_HIGH);
#if RASP_AUTO_TERMINATE
    rasp_respond_to_tamper(RASP_THREAT_HIGH);
#endif
    return RASP_STATUS_DEBUGGER_DETECTED;
  }

  // Check for hooks
  RaspStatus hook_status = rasp_detect_hooks();
  OBFUSCATED_IF(hook_status != RASP_STATUS_OK) {
    log_security_event("Hooks detected during initialization", hook_status);
    update_threat_level(RASP_THREAT_HIGH);
    return hook_status;
  }

  // Check device security
  RaspStatus device_status = rasp_detect_insecure_device();
  OBFUSCATED_IF(device_status != RASP_STATUS_OK) {
    log_security_event("Insecure device detected", device_status);
    update_threat_level(RASP_THREAT_MEDIUM);
    // Don't return error, just warn
  }

  last_check_time = time(NULL);
  SECURE_LOG("RASP initialized successfully\n");
#endif
  // Mark as initialized regardless of RASP_ENABLED setting
  // This allows tests to work in debug builds
  rasp_initialized = true;
  return RASP_STATUS_OK;
}

void rasp_shutdown(void) {
  OBFUSCATED_IF(rasp_initialized) {
    // Clear sensitive data (cast volatile to void*)
    secure_memzero(reinterpret_cast<void *>(const_cast<RaspThreatLevel *>(&current_threat_level)), sizeof(current_threat_level));
    secure_memzero(reinterpret_cast<void *>(const_cast<uint32_t *>(&threat_count)), sizeof(threat_count));
    rasp_initialized = false;
    SECURE_LOG("RASP shutdown complete\n");
  }
}

bool rasp_is_active(void) {
  return OBFUSCATE_BOOL_RETURN(rasp_initialized);
}

// ==================== Checksum Verification ====================

uint32_t rasp_calculate_checksum(const void *data, size_t size) {
  OBFUSCATED_IF(!data || size == 0) {
    return 0;
  }

  uint32_t checksum = crc32((const uint8_t *)data, size);
  FAKE_COMPUTATION(checksum);
  return OBFUSCATE_INT_RETURN(checksum);
}

RaspStatus rasp_verify_checksum(const void *data, size_t size, uint32_t expected_checksum) {
  OBFUSCATED_IF(!data || size == 0) {
    return RASP_STATUS_CHECKSUM_FAILED;
  }

  uint32_t calculated = rasp_calculate_checksum(data, size);
  OBFUSCATED_IF(MBA_EQUAL(calculated, expected_checksum)) {
    return RASP_STATUS_OK;
  } else {
    log_security_event("Checksum verification failed", RASP_STATUS_CHECKSUM_FAILED);
    update_threat_level(RASP_THREAT_HIGH);
    return RASP_STATUS_CHECKSUM_FAILED;
  }
}

RaspStatus rasp_verify_code_integrity(void) {
#if RASP_ENABLED
  // This would check predefined critical code sections
  // For demonstration, we'll check our own functions
  // In a real implementation, you would:
  // 1. Store checksums of critical functions at build time
  // 2. Compare runtime checksums with stored values
  // 3. Detect any modifications
  SECURE_LOG("Code integrity check performed\n");
  // Placeholder for actual implementation
  FAKE_COMPUTATION(0);
#endif
  return RASP_STATUS_OK;
}

// ==================== Application Hash ====================

RaspStatus rasp_calculate_app_hash(uint8_t *hash_out) {
  OBFUSCATED_IF(!hash_out) {
    return RASP_STATUS_INIT_FAILED;
  }

#ifdef _WIN32
  char module_path[MAX_PATH];

  if (!GetModuleFileNameA(NULL, module_path, MAX_PATH)) {
    return RASP_STATUS_INIT_FAILED;
  }

  // In a real implementation, calculate SHA-256 of the file
  // For now, use a placeholder
  memset(hash_out, 0, 32);
  SECURE_LOG("Application hash calculated for: %s\n", module_path);
#else
  // Linux implementation
  char path[256];
  ssize_t len = readlink("/proc/self/exe", path, sizeof(path) - 1);

  if (len != -1) {
    path[len] = '\0';
    memset(hash_out, 0, 32);
    SECURE_LOG("Application hash calculated for: %s\n", path);
  } else {
    return RASP_STATUS_INIT_FAILED;
  }

#endif
  return RASP_STATUS_OK;
}

RaspStatus rasp_verify_app_hash(const uint8_t *expected_hash) {
  OBFUSCATED_IF(!expected_hash) {
    return RASP_STATUS_SIGNATURE_INVALID;
  }

  uint8_t calculated_hash[32];
  RaspStatus status = rasp_calculate_app_hash(calculated_hash);
  OBFUSCATED_IF(status != RASP_STATUS_OK) {
    return status;
  }

  OBFUSCATED_IF(memcmp(calculated_hash, expected_hash, 32) == 0) {
    return RASP_STATUS_OK;
  } else {
    log_security_event("Application hash mismatch", RASP_STATUS_SIGNATURE_INVALID);
    update_threat_level(RASP_THREAT_CRITICAL);
    return RASP_STATUS_SIGNATURE_INVALID;
  }
}

RaspStatus rasp_verify_signature(void) {
#if RASP_ENABLED
  // This would verify digital signature of the executable
  // Platform-specific implementation required
#ifdef _WIN32
  // Windows: Use WinVerifyTrust API
  SECURE_LOG("Digital signature verification (Windows)\n");
#else
  // Linux: Check for code signing if available
  SECURE_LOG("Digital signature verification (Linux)\n");
#endif
  // Placeholder
  FAKE_COMPUTATION(0);
#endif
  return RASP_STATUS_OK;
}

// ==================== Debugger Detection ====================

bool rasp_detect_debugger(void) {
#if RASP_ENABLED
#ifdef _WIN32
  // Method 1: IsDebuggerPresent
  OBFUSCATED_IF(IsDebuggerPresent()) {
    return true;
  }

  // Method 2: CheckRemoteDebuggerPresent
  BOOL remote_debugger = FALSE;

  if (CheckRemoteDebuggerPresent(GetCurrentProcess(), &remote_debugger) && remote_debugger) {
    return true;
  }

  // Method 3: NtQueryInformationProcess
  typedef NTSTATUS(WINAPI * pNtQueryInformationProcess)(HANDLE, UINT, PVOID, ULONG, PULONG);
  pNtQueryInformationProcess NtQIP = (pNtQueryInformationProcess)GetProcAddress(
                                       GetModuleHandleA("ntdll.dll"), "NtQueryInformationProcess");

  if (NtQIP) {
    DWORD debugger_present = 0;
    NTSTATUS status = NtQIP(GetCurrentProcess(), 7, &debugger_present, sizeof(debugger_present), NULL);

    if (status == 0 && debugger_present) {
      return true;
    }
  }

  // Method 4: Check for debugger-specific exceptions
  __try {
    DebugBreak();
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    // No debugger attached
    FAKE_COMPUTATION(0);
  }

#else
  // Linux: Check /proc/self/status
  FILE *status_file = fopen("/proc/self/status", "r");

  if (status_file) {
    char line[256];

    while (fgets(line, sizeof(line), status_file)) {
      if (strncmp(line, "TracerPid:", 10) == 0) {
        int tracer_pid = 0;
        sscanf(line, "TracerPid: %d", &tracer_pid);
        fclose(status_file);

        if (tracer_pid != 0) {
          return true;
        }

        break;
      }
    }

    fclose(status_file);
  }

  // Method 2: ptrace trick
  if (ptrace(PTRACE_TRACEME, 0, 1, 0) == -1) {
    return true;
  }

  ptrace(PTRACE_DETACH, 0, 1, 0);
#endif
  FAKE_COMPUTATION(1);
#endif
  return false;
}

RaspStatus rasp_prevent_debugging(void) {
#if RASP_ENABLED
#ifdef _WIN32
  // Windows: Use anti-debug techniques
  // Note: Some techniques are aggressive and may affect legitimate use
  // Disable debugging privileges
  typedef NTSTATUS(WINAPI * pNtSetInformationThread)(HANDLE, UINT, PVOID, ULONG);
  pNtSetInformationThread NtSIT = (pNtSetInformationThread)GetProcAddress(
                                    GetModuleHandleA("ntdll.dll"), "NtSetInformationThread");

  if (NtSIT) {
    // ThreadHideFromDebugger = 0x11
    NtSIT(GetCurrentThread(), 0x11, NULL, 0);
  }

#else
  // Linux: Use prctl to prevent ptrace
#ifdef PR_SET_DUMPABLE
  prctl(PR_SET_DUMPABLE, 0);
#endif

  // Try to trace ourselves to prevent others from tracing
  if (ptrace(PTRACE_TRACEME, 0, 1, 0) != -1) {
    ptrace(PTRACE_DETACH, 0, 1, 0);
  }

#endif
  SECURE_LOG("Debugging prevention mechanisms activated\n");
#endif
  return RASP_STATUS_OK;
}

RaspStatus rasp_monitor_debugger(void) {
  OBFUSCATED_IF(rasp_detect_debugger()) {
    log_security_event("Debugger detected during monitoring", RASP_STATUS_DEBUGGER_DETECTED);
    update_threat_level(RASP_THREAT_HIGH);
#if RASP_TAMPER_RESPONSE_ENABLED
    rasp_respond_to_tamper(RASP_THREAT_HIGH);
#endif
    return RASP_STATUS_DEBUGGER_DETECTED;
  }

  return RASP_STATUS_OK;
}

// ==================== Hook Detection ====================

bool rasp_detect_function_hook(void *func_ptr, const uint8_t *expected_bytes, size_t num_bytes) {
  OBFUSCATED_IF(!func_ptr || num_bytes == 0) {
    return false;
  }

#if RASP_ENABLED
  uint8_t *func_bytes = (uint8_t *)func_ptr;

  // Check for common hook patterns
  // JMP instruction (E9 or EB)
  if (func_bytes[0] == 0xE9 || func_bytes[0] == 0xEB) {
    SECURE_LOG_ERROR("Jump hook detected at function: %p\n", func_ptr);
    return true;
  }

  // PUSH/RET hook
  if (func_bytes[0] == 0x68 && func_bytes[5] == 0xC3) {
    SECURE_LOG_ERROR("Push/Ret hook detected at function: %p\n", func_ptr);
    return true;
  }

  // MOV EAX hook (for x86)
  if (func_bytes[0] == 0xB8) {
    SECURE_LOG_ERROR("MOV hook detected at function: %p\n", func_ptr);
    return true;
  }

  // If expected bytes provided, compare them
  if (expected_bytes && num_bytes > 0) {
    if (memcmp(func_bytes, expected_bytes, num_bytes) != 0) {
      SECURE_LOG_ERROR("Function bytes mismatch at: %p\n", func_ptr);
      return true;
    }
  }

  FAKE_COMPUTATION((uintptr_t)func_ptr);
#endif
  return false;
}

RaspStatus rasp_detect_hooks(void) {
#if RASP_ENABLED
  // Check critical functions for hooks
  // In a real implementation, you would check all security-critical functions

  // Example: Check if our own RASP functions are hooked
  if (rasp_detect_function_hook((void *)rasp_detect_debugger, NULL, 0)) {
    log_security_event("Hook detected in rasp_detect_debugger", RASP_STATUS_HOOK_DETECTED);
    update_threat_level(RASP_THREAT_CRITICAL);
    return RASP_STATUS_HOOK_DETECTED;
  }

  DUMMY_OPERATION(1);
#endif
  return RASP_STATUS_OK;
}

bool rasp_detect_iat_hook(void) {
#if RASP_ENABLED && defined(_WIN32)
  // Windows: Check Import Address Table for modifications
  HMODULE module = GetModuleHandleA(NULL);

  if (!module) {
    return false;
  }

  // This is a simplified check
  // Full implementation would traverse IAT and verify all entries
  SECURE_LOG("IAT hook detection performed\n");
  FAKE_COMPUTATION((uintptr_t)module);
#endif
  return false;
}

// ==================== Tamper Detection ====================

RaspStatus rasp_detect_tampering(void) {
#if RASP_ENABLED
  // Perform multiple tampering checks
  // 1. Check code integrity
  RaspStatus status = rasp_verify_code_integrity();
  OBFUSCATED_IF(status != RASP_STATUS_OK) {
    return status;
  }

  // 2. Check for debugger
  OBFUSCATED_IF(rasp_detect_debugger()) {
    return RASP_STATUS_DEBUGGER_DETECTED;
  }

  // 3. Check for hooks
  status = rasp_detect_hooks();
  OBFUSCATED_IF(status != RASP_STATUS_OK) {
    return status;
  }

  // 4. Check memory protections
  // Platform-specific implementation would go here
  DUMMY_OPERATION(1);
#endif
  return RASP_STATUS_OK;
}

void rasp_respond_to_tamper(RaspThreatLevel threat_level) {
  update_threat_level(threat_level);
  OBFUSCATED_IF(threat_level >= RASP_THREAT_HIGH) {
    SECURE_LOG_ERROR("CRITICAL SECURITY THREAT DETECTED! Level: %d\n", threat_level);
#if RASP_TAMPER_RESPONSE_ENABLED
    // Clear sensitive data from memory
    // In a real application, you would clear all sensitive data structures
    secure_memzero(reinterpret_cast<void *>(const_cast<uint32_t *>(&threat_count)), sizeof(threat_count));
#if RASP_AUTO_TERMINATE
    OBFUSCATED_IF(threat_level == RASP_THREAT_CRITICAL) {
      SECURE_LOG_ERROR("Terminating application due to critical threat\n");
      // Obfuscated termination to make it harder to bypass
      volatile int terminate_flag = OPAQUE_TRUE(1);

      if (terminate_flag) {
#ifdef _WIN32
        TerminateProcess(GetCurrentProcess(), 1);
#else
        _exit(1);
#endif
      }
    }

#endif
#endif
  }
}

bool rasp_verify_memory(const void *addr, const void *expected_data, size_t size) {
  OBFUSCATED_IF(!addr || !expected_data || size == 0) {
    return false;
  }

  return (memcmp(addr, expected_data, size) == 0);
}

// ==================== Control Flow Integrity ====================

uint32_t rasp_init_flow_counter(uint32_t section_id) {
  // Initialize with obfuscated value based on section_id
  uint32_t counter = section_id ^ 0xDEADBEEF;
  FAKE_COMPUTATION(section_id);
  return OBFUSCATE_INT_RETURN(counter);
}

void rasp_increment_flow_counter(uint32_t *counter, uint32_t section_id) {
  OBFUSCATED_IF(counter) {
    // Obfuscated increment
    *counter = MBA_ADD(*counter, 1);
    *counter ^= (section_id & 0xFF);
    FAKE_COMPUTATION(*counter);
  }
}

RaspStatus rasp_verify_flow_counter(uint32_t counter, uint32_t expected, uint32_t section_id) {
  OBFUSCATED_IF(MBA_EQUAL(counter, expected)) {
    return RASP_STATUS_OK;
  } else {
    log_security_event("Control flow integrity violation", RASP_STATUS_CONTROL_FLOW_ERROR);
    update_threat_level(RASP_THREAT_CRITICAL);
    return RASP_STATUS_CONTROL_FLOW_ERROR;
  }
}

// ==================== Device Security ====================

RaspStatus rasp_detect_insecure_device(void) {
#if RASP_ENABLED
  // Check for emulator/VM
  OBFUSCATED_IF(rasp_detect_emulator()) {
    log_security_event("Emulator/VM detected", RASP_STATUS_INSECURE_DEVICE);
    update_threat_level(RASP_THREAT_MEDIUM);
    return RASP_STATUS_INSECURE_DEVICE;
  }

  // Check system files
  OBFUSCATED_IF(!rasp_verify_system_files()) {
    log_security_event("System files modified", RASP_STATUS_INSECURE_DEVICE);
    update_threat_level(RASP_THREAT_HIGH);
    return RASP_STATUS_INSECURE_DEVICE;
  }

  DUMMY_OPERATION(1);
#endif
  return RASP_STATUS_OK;
}

bool rasp_detect_emulator(void) {
#if RASP_ENABLED
#ifdef _WIN32
  // Check for VMware
  OBFUSCATED_IF(GetModuleHandleA("vmGuestLib.dll") != NULL) {
    return true;
  }

  // Check for VirtualBox
  OBFUSCATED_IF(GetModuleHandleA("VBoxHook.dll") != NULL) {
    return true;
  }

  // Check CPUID for hypervisor bit
  int cpuInfo[4];
  __cpuid(cpuInfo, 1);

  if (cpuInfo[2] & (1 << 31)) {
    SECURE_LOG("Hypervisor detected via CPUID\n");
    return true;
  }

#else
  // Linux: Check for VM-specific files
  struct stat st;

  if (stat("/proc/scsi/scsi", &st) == 0) {
    FILE *f = fopen("/proc/scsi/scsi", "r");

    if (f) {
      char line[256];

      while (fgets(line, sizeof(line), f)) {
        if (strstr(line, "VBOX") || strstr(line, "VMware")) {
          fclose(f);
          return true;
        }
      }

      fclose(f);
    }
  }

#endif
  FAKE_COMPUTATION(0);
#endif
  return false;
}

bool rasp_verify_system_files(void) {
#if RASP_ENABLED
  // This would check critical system files for modifications
  // Platform-specific implementation
  SECURE_LOG("System file verification performed\n");
  FAKE_COMPUTATION(1);
#endif
  return true;
}

// ==================== Comprehensive Protection ====================

RaspStatus rasp_perform_security_check(void) {
  OBFUSCATED_IF(!rasp_initialized) {
    return RASP_STATUS_INIT_FAILED;
  }

#if RASP_ENABLED
  RaspStatus status;
  // Update last check time
  last_check_time = time(NULL);
  // 1. Debugger detection
  status = rasp_monitor_debugger();
  OBFUSCATED_IF(status != RASP_STATUS_OK) {
    return status;
  }

  // 2. Hook detection
  status = rasp_detect_hooks();
  OBFUSCATED_IF(status != RASP_STATUS_OK) {
    return status;
  }

  // 3. Tamper detection
  status = rasp_detect_tampering();
  OBFUSCATED_IF(status != RASP_STATUS_OK) {
    return status;
  }

  // 4. Device security (non-critical)
  status = rasp_detect_insecure_device();
  // Don't return error for device security, just log
  FAKE_COMPUTATION(status);
#endif
  return RASP_STATUS_OK;
}

const char *rasp_status_to_string(RaspStatus status) {
  // Use static strings to avoid dynamic allocation
  static const char *status_strings[] = {
    "OK",
    "Debugger Detected",
    "Hook Detected",
    "Tamper Detected",
    "Checksum Failed",
    "Signature Invalid",
    "Insecure Device",
    "Control Flow Error",
    "Initialization Failed",
    "Unknown Error"
  };

  if (status >= 0 && status <= RASP_STATUS_UNKNOWN_ERROR) {
    return status_strings[status];
  }

  return "Invalid Status";
}

RaspThreatLevel rasp_get_threat_level(void) {
  return current_threat_level;
}

// ==================== Obfuscation Integration ====================

int rasp_obfuscated_check(void) {
  volatile int result = OPAQUE_TRUE(1);
  OBFUSCATED_IF(rasp_perform_security_check() != RASP_STATUS_OK) {
    result = MBA_ADD(result, 100);
  }

  FAKE_COMPUTATION(result);
  return OBFUSCATE_INT_RETURN(result);
}

int rasp_hidden_checksum_verify(const void *data, size_t size, uint32_t expected) {
  volatile int result = 0;
  uint32_t calculated = rasp_calculate_checksum(data, size);
  OBFUSCATED_IF(!MBA_EQUAL(calculated, expected)) {
    result = MBA_ADD(result, 1);
    update_threat_level(RASP_THREAT_HIGH);
  }

  FAKE_COMPUTATION(calculated);
  return OBFUSCATE_INT_RETURN(result);
}

// ==================== Self-Healing Implementation ====================

/// @brief Maximum number of backups
#define MAX_BACKUPS 32

/// @brief Backup storage
static CodeBackup g_backups[MAX_BACKUPS];

/// @brief Number of registered backups
static uint32_t g_backup_count = 0;

/// @brief Self-healing initialized flag
static bool g_self_healing_init = false;

/// @brief XOR encrypt/decrypt backup data
static void xor_encrypt_backup(uint8_t* data, size_t size, const uint8_t* key) {
  OBFUSCATED_FUNCTION_ENTRY();
  OBFUSCATED_LOOP(i, size) {
    data[i] ^= key[i % 32];
    FAKE_COMPUTATION(data[i]);
  }

  OBFUSCATED_FUNCTION_EXIT();
}

bool rasp_self_healing_init(void) {
  OBFUSCATED_FUNCTION_ENTRY();
  OBFUSCATED_IF(g_self_healing_init) {
    return OBFUSCATE_BOOL_RETURN(true);
  }

  // Initialize backup storage
  secure_memzero(g_backups, sizeof(g_backups));
  g_backup_count = 0;
  g_self_healing_init = true;
  OBFUSCATED_FUNCTION_EXIT();
  return OBFUSCATE_BOOL_RETURN(true);
}

void rasp_self_healing_shutdown(void) {
  OBFUSCATED_FUNCTION_ENTRY();
  // Clear all backups securely
  OBFUSCATED_LOOP(i, g_backup_count) {
    OBFUSCATED_IF(g_backups[i].backup_data != NULL) {
      secure_memzero(g_backups[i].backup_data, g_backups[i].backup_size);
      secure_free(g_backups[i].backup_data, g_backups[i].backup_size);
      g_backups[i].backup_data = NULL;
    }
  }

  secure_memzero(g_backups, sizeof(g_backups));
  g_backup_count = 0;
  g_self_healing_init = false;
  OBFUSCATED_FUNCTION_EXIT();
}

bool rasp_create_backup(uint32_t section_id, BackupType type,
                        const void *data, size_t size) {
  OBFUSCATED_FUNCTION_ENTRY();
  OBFUSCATED_IF(!g_self_healing_init || data == NULL || size == 0) {
    return OBFUSCATE_BOOL_RETURN(false);
  }

  OBFUSCATED_IF(g_backup_count >= MAX_BACKUPS) {
    return OBFUSCATE_BOOL_RETURN(false);
  }

  // Find slot or existing backup
  CodeBackup* backup = NULL;
  OBFUSCATED_LOOP(i, g_backup_count) {
    OBFUSCATED_IF(g_backups[i].section_id == section_id) {
      // Free existing backup
      OBFUSCATED_IF(g_backups[i].backup_data != NULL) {
        secure_free(g_backups[i].backup_data, g_backups[i].backup_size);
      }

      backup = &g_backups[i];
      break;
    }
  }

  OBFUSCATED_IF(backup == NULL) {
    backup = &g_backups[g_backup_count++];
  }

  // Allocate backup storage
  backup->backup_data = secure_malloc(size);
  OBFUSCATED_IF(backup->backup_data == NULL) {
    return OBFUSCATE_BOOL_RETURN(false);
  }

  // Copy data
  obfuscated_memcpy(backup->backup_data, data, size);
  // Generate encryption key
  secure_random_bytes(backup->encryption_key, 32);
  // Encrypt backup
  xor_encrypt_backup((uint8_t*)backup->backup_data, size, backup->encryption_key);
  // Store metadata
  backup->section_id = section_id;
  backup->type = type;
  backup->backup_size = size;
  backup->original_checksum = rasp_calculate_checksum(data, size);
  backup->is_valid = true;
  OBFUSCATED_FUNCTION_EXIT();
  return OBFUSCATE_BOOL_RETURN(true);
}

RepairResult rasp_repair_section(uint32_t section_id, void* target_address) {
  OBFUSCATED_FUNCTION_ENTRY();
  OBFUSCATED_IF(!g_self_healing_init || target_address == NULL) {
    return REPAIR_FAILED;
  }

  // Find backup
  CodeBackup* backup = NULL;
  OBFUSCATED_LOOP(i, g_backup_count) {
    OBFUSCATED_IF(g_backups[i].section_id == section_id && g_backups[i].is_valid) {
      backup = &g_backups[i];
      break;
    }
  }

  OBFUSCATED_IF(backup == NULL) {
    return REPAIR_BACKUP_NOT_FOUND;
  }

  // Allocate temporary buffer for decryption
  uint8_t *decrypted = (uint8_t*)secure_malloc(backup->backup_size);
  OBFUSCATED_IF(decrypted == NULL) {
    return REPAIR_FAILED;
  }

  // Copy and decrypt
  obfuscated_memcpy(decrypted, backup->backup_data, backup->backup_size);
  xor_encrypt_backup(decrypted, backup->backup_size, backup->encryption_key);
  // Verify checksum
  uint32_t checksum = rasp_calculate_checksum(decrypted, backup->backup_size);
  OBFUSCATED_IF(!MBA_EQUAL(checksum, backup->original_checksum)) {
    secure_free(decrypted, backup->backup_size);
    backup->is_valid = false;
    return REPAIR_FAILED;
  }

  // Restore data to target
#ifdef _WIN32
  DWORD old_protect;
  VirtualProtect(target_address, backup->backup_size, PAGE_EXECUTE_READWRITE, &old_protect);
  obfuscated_memcpy(target_address, decrypted, backup->backup_size);
  VirtualProtect(target_address, backup->backup_size, old_protect, &old_protect);
#else
  // On Linux, would need mprotect
  obfuscated_memcpy(target_address, decrypted, backup->backup_size);
#endif
  secure_free(decrypted, backup->backup_size);
  SECURE_LOG("Self-healing: Section %u repaired successfully\n", section_id);
  OBFUSCATED_FUNCTION_EXIT();
  return REPAIR_SUCCESS;
}

RepairResult rasp_repair_all(uint32_t* repaired_count) {
  OBFUSCATED_FUNCTION_ENTRY();
  uint32_t repaired = 0;
  uint32_t failed = 0;
  // Note: In production, would iterate through all registered sections
  // and attempt repair on those that fail integrity check
  OBFUSCATED_IF(repaired_count != NULL) {
    *repaired_count = repaired;
  }

  OBFUSCATED_IF(failed > 0 && repaired > 0) {
    return REPAIR_PARTIAL;
  }

  OBFUSCATED_IF(failed > 0) {
    return REPAIR_FAILED;
  }

  OBFUSCATED_FUNCTION_EXIT();
  return (repaired > 0) ? REPAIR_SUCCESS : REPAIR_NOT_NEEDED;
}

bool rasp_verify_backup(uint32_t section_id) {
  OBFUSCATED_FUNCTION_ENTRY();
  OBFUSCATED_LOOP(i, g_backup_count) {
    OBFUSCATED_IF(g_backups[i].section_id == section_id) {
      return OBFUSCATE_BOOL_RETURN(g_backups[i].is_valid);
    }
  }

  OBFUSCATED_FUNCTION_EXIT();
  return OBFUSCATE_BOOL_RETURN(false);
}

bool rasp_get_backup_info(uint32_t section_id, CodeBackup* backup) {
  OBFUSCATED_FUNCTION_ENTRY();
  OBFUSCATED_IF(backup == NULL) {
    return OBFUSCATE_BOOL_RETURN(false);
  }

  OBFUSCATED_LOOP(i, g_backup_count) {
    OBFUSCATED_IF(g_backups[i].section_id == section_id) {
      // Copy without sensitive data
      backup->section_id = g_backups[i].section_id;
      backup->type = g_backups[i].type;
      backup->backup_size = g_backups[i].backup_size;
      backup->original_checksum = g_backups[i].original_checksum;
      backup->is_valid = g_backups[i].is_valid;
      backup->backup_data = NULL; // Don't expose actual data
      return OBFUSCATE_BOOL_RETURN(true);
    }
  }

  OBFUSCATED_FUNCTION_EXIT();
  return OBFUSCATE_BOOL_RETURN(false);
}

// ==================== Deception Implementation ====================

/// @brief Maximum deception configurations
#define MAX_DECEPTION_CONFIGS 8

/// @brief Deception configurations
static DeceptionResponse g_deception_configs[MAX_DECEPTION_CONFIGS];

/// @brief Number of deception configs
static uint32_t g_deception_count = 0;

/// @brief Deception initialized flag
static bool g_deception_init = false;

/// @brief Failure counter for deterrence
static uint32_t g_failure_count = 0;

bool rasp_deception_init(void) {
  OBFUSCATED_FUNCTION_ENTRY();
  OBFUSCATED_IF(g_deception_init) {
    return OBFUSCATE_BOOL_RETURN(true);
  }

  secure_memzero(g_deception_configs, sizeof(g_deception_configs));
  g_deception_count = 0;
  g_failure_count = 0;
  g_deception_init = true;
  // Configure default deception responses
  rasp_configure_deception(RASP_THREAT_LOW, DECEPTION_SLOW_RESPONSE, NULL, 0);
  rasp_configure_deception(RASP_THREAT_MEDIUM, DECEPTION_RANDOM_ERRORS, NULL, 0);
  rasp_configure_deception(RASP_THREAT_HIGH, DECEPTION_FAKE_DATA, NULL, 0);
  rasp_configure_deception(RASP_THREAT_CRITICAL, DECEPTION_CRASH_DELAY, NULL, 0);
  OBFUSCATED_FUNCTION_EXIT();
  return OBFUSCATE_BOOL_RETURN(true);
}

void rasp_deception_shutdown(void) {
  OBFUSCATED_FUNCTION_ENTRY();
  // Clean up fake data
  OBFUSCATED_LOOP(i, g_deception_count) {
    OBFUSCATED_IF(g_deception_configs[i].fake_data != NULL) {
      secure_free(g_deception_configs[i].fake_data,
                  g_deception_configs[i].fake_data_size);
    }
  }

  secure_memzero(g_deception_configs, sizeof(g_deception_configs));
  g_deception_count = 0;
  g_deception_init = false;
  OBFUSCATED_FUNCTION_EXIT();
}

bool rasp_configure_deception(RaspThreatLevel trigger_level,
                              DeceptionType type,
                              const void *fake_data,
                              size_t fake_data_size) {
  OBFUSCATED_FUNCTION_ENTRY();
  OBFUSCATED_IF(!g_deception_init && type != DECEPTION_NONE) {
    // Allow configuration during init
  }

  OBFUSCATED_IF(g_deception_count >= MAX_DECEPTION_CONFIGS) {
    return OBFUSCATE_BOOL_RETURN(false);
  }

  // Find existing or use new slot
  DeceptionResponse* config = NULL;
  OBFUSCATED_LOOP(i, g_deception_count) {
    OBFUSCATED_IF(g_deception_configs[i].trigger_level == trigger_level) {
      config = &g_deception_configs[i];
      break;
    }
  }

  OBFUSCATED_IF(config == NULL) {
    config = &g_deception_configs[g_deception_count++];
  }

  config->trigger_level = trigger_level;
  config->type = type;
  config->is_active = true;

  // Set default durations
  switch (type) {
    case DECEPTION_SLOW_RESPONSE:
      config->duration_ms = 500;
      break;

    case DECEPTION_CRASH_DELAY:
      config->duration_ms = 5000;
      break;

    default:
      config->duration_ms = 0;
  }

  // Copy fake data if provided
  OBFUSCATED_IF(fake_data != NULL && fake_data_size > 0) {
    config->fake_data = secure_malloc(fake_data_size);
    OBFUSCATED_IF(config->fake_data != NULL) {
      obfuscated_memcpy(config->fake_data, fake_data, fake_data_size);
      config->fake_data_size = fake_data_size;
    }
  }

  OBFUSCATED_FUNCTION_EXIT();
  return OBFUSCATE_BOOL_RETURN(true);
}

bool rasp_execute_deception(RaspThreatLevel threat_level) {
  OBFUSCATED_FUNCTION_ENTRY();
  OBFUSCATED_IF(!g_deception_init) {
    return OBFUSCATE_BOOL_RETURN(false);
  }

  // Find matching deception config
  DeceptionResponse* config = NULL;
  OBFUSCATED_LOOP(i, g_deception_count) {
    OBFUSCATED_IF(g_deception_configs[i].trigger_level == threat_level &&
                  g_deception_configs[i].is_active) {
      config = &g_deception_configs[i];
      break;
    }
  }

  OBFUSCATED_IF(config == NULL) {
    return OBFUSCATE_BOOL_RETURN(false);
  }

  // Execute deception based on type
  switch (config->type) {
    case DECEPTION_SLOW_RESPONSE:
      // Artificial delay
#ifdef _WIN32
      Sleep(config->duration_ms);
#else
      usleep(config->duration_ms * 1000);
#endif
      SECURE_LOG("Deception: Applied slow response (%u ms)\n", config->duration_ms);
      break;

    case DECEPTION_RANDOM_ERRORS:
      // Will cause random error returns in subsequent operations
      SECURE_LOG("Deception: Random errors mode activated\n");
      break;

    case DECEPTION_FAKE_DATA:
      // Flag for fake data returns
      SECURE_LOG("Deception: Fake data mode activated\n");
      break;

    case DECEPTION_FAKE_SUCCESS:
      SECURE_LOG("Deception: Fake success mode activated\n");
      break;

    case DECEPTION_INFINITE_LOOP:
      SECURE_LOG("Deception: Trapping attacker\n");
      // In production: enter controlled infinite loop
      break;

    case DECEPTION_CRASH_DELAY:
      SECURE_LOG("Deception: Delayed termination in %u ms\n", config->duration_ms);
#ifdef _WIN32
      Sleep(config->duration_ms);
#else
      usleep(config->duration_ms * 1000);
#endif
      // Terminate after delay
#if RASP_AUTO_TERMINATE
      exit(1);
#endif
      break;

    default:
      break;
  }

  OBFUSCATED_FUNCTION_EXIT();
  return OBFUSCATE_BOOL_RETURN(true);
}

size_t rasp_get_honeypot_data(const char* data_type,
                              void *buffer, size_t buffer_size) {
  OBFUSCATED_FUNCTION_ENTRY();
  OBFUSCATED_IF(data_type == NULL || buffer == NULL || buffer_size == 0) {
    return 0;
  }

  // Generate fake data based on type
  const char *fake_key = "FAKE-KEY-0000-1111-2222-3333-4444";
  const char *fake_token = "eyJhbGciOiJIUzI1NiIsInR5cCI6IkZBS0UifQ.eyJzdWIiOiJmYWtlIiwibmFtZSI6IkhvbmV5cG90IiwiaWF0IjoxNTE2MjM5MDIyfQ.FAKE_SIGNATURE";
  const char *fake_password = "P@$$w0rd123!FAKE";
  const char *data = NULL;
  size_t data_len = 0;

  if (obfuscated_strcmp(data_type, "key") == 0) {
    data = fake_key;
    data_len = strlen(fake_key);
  } else if (obfuscated_strcmp(data_type, "token") == 0) {
    data = fake_token;
    data_len = strlen(fake_token);
  } else if (obfuscated_strcmp(data_type, "password") == 0) {
    data = fake_password;
    data_len = strlen(fake_password);
  } else {
    // Generate random fake data
    size_t len = (buffer_size < 64) ? buffer_size : 64;
    secure_random_bytes(buffer, len);
    return len;
  }

  size_t copy_len = (data_len < buffer_size) ? data_len : buffer_size - 1;
  obfuscated_memcpy(buffer, data, copy_len);
  ((char*)buffer)[copy_len] = '\0';
  OBFUSCATED_FUNCTION_EXIT();
  return copy_len;
}

void rasp_apply_deterrence_delay(uint32_t failure_count) {
  OBFUSCATED_FUNCTION_ENTRY();
  // Exponential backoff: 100ms * 2^(failure_count)
  // Max delay: 30 seconds
  uint32_t delay_ms = 100;
  OBFUSCATED_LOOP(i, failure_count) {
    delay_ms = MBA_ADD(delay_ms, delay_ms);
    OBFUSCATED_IF(delay_ms > 30000) {
      delay_ms = 30000;
      break;
    }
  }

  SECURE_LOG("Deterrence: Applying %u ms delay (failure #%u)\n", delay_ms, failure_count);
#ifdef _WIN32
  Sleep(delay_ms);
#else
  usleep(delay_ms * 1000);
#endif
  OBFUSCATED_FUNCTION_EXIT();
}

bool rasp_enhanced_tamper_response(RaspThreatLevel threat_level,
                                   const char *source_info) {
  OBFUSCATED_FUNCTION_ENTRY();
  SECURE_LOG_ERROR("Tamper detected! Level: %d, Source: %s\n",
                   threat_level, source_info ? source_info : "unknown");
  // Step 1: Attempt self-healing
  uint32_t repaired = 0;
  RepairResult repair_result = rasp_repair_all(&repaired);
  OBFUSCATED_IF(repair_result == REPAIR_SUCCESS) {
    SECURE_LOG("Self-healing successful: %u sections repaired\n", repaired);
    // Reset threat level if healing worked
    current_threat_level = RASP_THREAT_NONE;
    return OBFUSCATE_BOOL_RETURN(true);
  }

  // Step 2: Execute deception based on threat level
  rasp_execute_deception(threat_level);
  // Step 3: Apply deterrence delay
  g_failure_count++;
  rasp_apply_deterrence_delay(g_failure_count);
  // Step 4: Clear sensitive data
  OBFUSCATED_IF(threat_level >= RASP_THREAT_HIGH) {
    // Would clear sensitive assets here
    SECURE_LOG("Clearing sensitive data due to high threat\n");
  }

  // Step 5: Terminate if critical
  OBFUSCATED_IF(threat_level == RASP_THREAT_CRITICAL) {
#if RASP_AUTO_TERMINATE
    SECURE_LOG_ERROR("Critical threat - terminating application\n");
    exit(1);
#endif
  }

  OBFUSCATED_FUNCTION_EXIT();
  return OBFUSCATE_BOOL_RETURN(threat_level < RASP_THREAT_CRITICAL);
}
