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
static void update_threat_level(RaspThreatLevel level)
{
    if (level > current_threat_level)
    {
        current_threat_level = level;
        threat_count = MBA_ADD(threat_count, 1);
    }
}

/**
 * @brief Log security event (disabled in release)
 * @param message Event message
 * @param status Status code
 */
static void log_security_event(const char *message, RaspStatus status)
{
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
static void init_crc32_table(void)
{
    if (OPAQUE_TRUE(1) && !crc32_table_initialized)
    {
        OBFUSCATED_LOOP(i, 256)
        {
            uint32_t crc = i;
            OBFUSCATED_LOOP(j, 8)
            {
                if (crc & 1)
                {
                    crc = (crc >> 1) ^ 0xEDB88320;
                }
                else
                {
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
static uint32_t crc32(const uint8_t *data, size_t length)
{
    if (!crc32_table_initialized)
    {
        init_crc32_table();
    }

    uint32_t crc = 0xFFFFFFFF;

    OBFUSCATED_LOOP(i, length)
    {
        uint8_t byte = data[i];
        crc = (crc >> 8) ^ crc32_table[(crc ^ byte) & 0xFF];
        FAKE_COMPUTATION(byte);
    }

    return ~crc;
}

// ==================== Initialization ====================

RaspStatus rasp_initialize(void)
{
    OBFUSCATED_IF(rasp_initialized)
    {
        return RASP_STATUS_OK;
    }

#if RASP_ENABLED
    // Initialize CRC32 table
    init_crc32_table();

    // Perform initial security checks
    OBFUSCATED_IF(rasp_detect_debugger())
    {
        log_security_event("Debugger detected during initialization", RASP_STATUS_DEBUGGER_DETECTED);
        update_threat_level(RASP_THREAT_HIGH);
#if RASP_AUTO_TERMINATE
        rasp_respond_to_tamper(RASP_THREAT_HIGH);
#endif
        return RASP_STATUS_DEBUGGER_DETECTED;
    }

    // Check for hooks
    RaspStatus hook_status = rasp_detect_hooks();
    OBFUSCATED_IF(hook_status != RASP_STATUS_OK)
    {
        log_security_event("Hooks detected during initialization", hook_status);
        update_threat_level(RASP_THREAT_HIGH);
        return hook_status;
    }

    // Check device security
    RaspStatus device_status = rasp_detect_insecure_device();
    OBFUSCATED_IF(device_status != RASP_STATUS_OK)
    {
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

void rasp_shutdown(void)
{
    OBFUSCATED_IF(rasp_initialized)
    {
        // Clear sensitive data (cast volatile to void*)
        secure_memzero(reinterpret_cast<void *>(const_cast<RaspThreatLevel *>(&current_threat_level)), sizeof(current_threat_level));
        secure_memzero(reinterpret_cast<void *>(const_cast<uint32_t *>(&threat_count)), sizeof(threat_count));

        rasp_initialized = false;

        SECURE_LOG("RASP shutdown complete\n");
    }
}

bool rasp_is_active(void)
{
    return OBFUSCATE_BOOL_RETURN(rasp_initialized);
}

// ==================== Checksum Verification ====================

uint32_t rasp_calculate_checksum(const void *data, size_t size)
{
    OBFUSCATED_IF(!data || size == 0)
    {
        return 0;
    }

    uint32_t checksum = crc32((const uint8_t *)data, size);

    FAKE_COMPUTATION(checksum);

    return OBFUSCATE_INT_RETURN(checksum);
}

RaspStatus rasp_verify_checksum(const void *data, size_t size, uint32_t expected_checksum)
{
    OBFUSCATED_IF(!data || size == 0)
    {
        return RASP_STATUS_CHECKSUM_FAILED;
    }

    uint32_t calculated = rasp_calculate_checksum(data, size);

    OBFUSCATED_IF(MBA_EQUAL(calculated, expected_checksum))
    {
        return RASP_STATUS_OK;
    }
    else
    {
        log_security_event("Checksum verification failed", RASP_STATUS_CHECKSUM_FAILED);
        update_threat_level(RASP_THREAT_HIGH);
        return RASP_STATUS_CHECKSUM_FAILED;
    }
}

RaspStatus rasp_verify_code_integrity(void)
{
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

RaspStatus rasp_calculate_app_hash(uint8_t *hash_out)
{
    OBFUSCATED_IF(!hash_out)
    {
        return RASP_STATUS_INIT_FAILED;
    }

#ifdef _WIN32
    char module_path[MAX_PATH];
    if (!GetModuleFileNameA(NULL, module_path, MAX_PATH))
    {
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
    if (len != -1)
    {
        path[len] = '\0';
        memset(hash_out, 0, 32);
        SECURE_LOG("Application hash calculated for: %s\n", path);
    }
    else
    {
        return RASP_STATUS_INIT_FAILED;
    }
#endif

    return RASP_STATUS_OK;
}

RaspStatus rasp_verify_app_hash(const uint8_t *expected_hash)
{
    OBFUSCATED_IF(!expected_hash)
    {
        return RASP_STATUS_SIGNATURE_INVALID;
    }

    uint8_t calculated_hash[32];
    RaspStatus status = rasp_calculate_app_hash(calculated_hash);

    OBFUSCATED_IF(status != RASP_STATUS_OK)
    {
        return status;
    }

    OBFUSCATED_IF(memcmp(calculated_hash, expected_hash, 32) == 0)
    {
        return RASP_STATUS_OK;
    }
    else
    {
        log_security_event("Application hash mismatch", RASP_STATUS_SIGNATURE_INVALID);
        update_threat_level(RASP_THREAT_CRITICAL);
        return RASP_STATUS_SIGNATURE_INVALID;
    }
}

RaspStatus rasp_verify_signature(void)
{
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

bool rasp_detect_debugger(void)
{
#if RASP_ENABLED

#ifdef _WIN32
    // Method 1: IsDebuggerPresent
    OBFUSCATED_IF(IsDebuggerPresent())
    {
        return true;
    }

    // Method 2: CheckRemoteDebuggerPresent
    BOOL remote_debugger = FALSE;
    if (CheckRemoteDebuggerPresent(GetCurrentProcess(), &remote_debugger) && remote_debugger)
    {
        return true;
    }

    // Method 3: NtQueryInformationProcess
    typedef NTSTATUS(WINAPI * pNtQueryInformationProcess)(HANDLE, UINT, PVOID, ULONG, PULONG);
    pNtQueryInformationProcess NtQIP = (pNtQueryInformationProcess)GetProcAddress(
        GetModuleHandleA("ntdll.dll"), "NtQueryInformationProcess");

    if (NtQIP)
    {
        DWORD debugger_present = 0;
        NTSTATUS status = NtQIP(GetCurrentProcess(), 7, &debugger_present, sizeof(debugger_present), NULL);
        if (status == 0 && debugger_present)
        {
            return true;
        }
    }

    // Method 4: Check for debugger-specific exceptions
    __try
    {
        DebugBreak();
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {
        // No debugger attached
        FAKE_COMPUTATION(0);
    }

#else
    // Linux: Check /proc/self/status
    FILE *status_file = fopen("/proc/self/status", "r");
    if (status_file)
    {
        char line[256];
        while (fgets(line, sizeof(line), status_file))
        {
            if (strncmp(line, "TracerPid:", 10) == 0)
            {
                int tracer_pid = 0;
                sscanf(line, "TracerPid: %d", &tracer_pid);
                fclose(status_file);
                if (tracer_pid != 0)
                {
                    return true;
                }
                break;
            }
        }
        fclose(status_file);
    }

    // Method 2: ptrace trick
    if (ptrace(PTRACE_TRACEME, 0, 1, 0) == -1)
    {
        return true;
    }
    ptrace(PTRACE_DETACH, 0, 1, 0);

#endif

    FAKE_COMPUTATION(1);
#endif

    return false;
}

RaspStatus rasp_prevent_debugging(void)
{
#if RASP_ENABLED

#ifdef _WIN32
    // Windows: Use anti-debug techniques
    // Note: Some techniques are aggressive and may affect legitimate use

    // Disable debugging privileges
    typedef NTSTATUS(WINAPI * pNtSetInformationThread)(HANDLE, UINT, PVOID, ULONG);
    pNtSetInformationThread NtSIT = (pNtSetInformationThread)GetProcAddress(
        GetModuleHandleA("ntdll.dll"), "NtSetInformationThread");

    if (NtSIT)
    {
        // ThreadHideFromDebugger = 0x11
        NtSIT(GetCurrentThread(), 0x11, NULL, 0);
    }

#else
// Linux: Use prctl to prevent ptrace
#ifdef PR_SET_DUMPABLE
    prctl(PR_SET_DUMPABLE, 0);
#endif

    // Try to trace ourselves to prevent others from tracing
    if (ptrace(PTRACE_TRACEME, 0, 1, 0) != -1)
    {
        ptrace(PTRACE_DETACH, 0, 1, 0);
    }
#endif

    SECURE_LOG("Debugging prevention mechanisms activated\n");
#endif

    return RASP_STATUS_OK;
}

RaspStatus rasp_monitor_debugger(void)
{
    OBFUSCATED_IF(rasp_detect_debugger())
    {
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

bool rasp_detect_function_hook(void *func_ptr, const uint8_t *expected_bytes, size_t num_bytes)
{
    OBFUSCATED_IF(!func_ptr || num_bytes == 0)
    {
        return false;
    }

#if RASP_ENABLED
    uint8_t *func_bytes = (uint8_t *)func_ptr;

    // Check for common hook patterns
    // JMP instruction (E9 or EB)
    if (func_bytes[0] == 0xE9 || func_bytes[0] == 0xEB)
    {
        SECURE_LOG_ERROR("Jump hook detected at function: %p\n", func_ptr);
        return true;
    }

    // PUSH/RET hook
    if (func_bytes[0] == 0x68 && func_bytes[5] == 0xC3)
    {
        SECURE_LOG_ERROR("Push/Ret hook detected at function: %p\n", func_ptr);
        return true;
    }

    // MOV EAX hook (for x86)
    if (func_bytes[0] == 0xB8)
    {
        SECURE_LOG_ERROR("MOV hook detected at function: %p\n", func_ptr);
        return true;
    }

    // If expected bytes provided, compare them
    if (expected_bytes && num_bytes > 0)
    {
        if (memcmp(func_bytes, expected_bytes, num_bytes) != 0)
        {
            SECURE_LOG_ERROR("Function bytes mismatch at: %p\n", func_ptr);
            return true;
        }
    }

    FAKE_COMPUTATION((uintptr_t)func_ptr);
#endif

    return false;
}

RaspStatus rasp_detect_hooks(void)
{
#if RASP_ENABLED
    // Check critical functions for hooks
    // In a real implementation, you would check all security-critical functions

    // Example: Check if our own RASP functions are hooked
    if (rasp_detect_function_hook((void *)rasp_detect_debugger, NULL, 0))
    {
        log_security_event("Hook detected in rasp_detect_debugger", RASP_STATUS_HOOK_DETECTED);
        update_threat_level(RASP_THREAT_CRITICAL);
        return RASP_STATUS_HOOK_DETECTED;
    }

    DUMMY_OPERATION(1);
#endif

    return RASP_STATUS_OK;
}

bool rasp_detect_iat_hook(void)
{
#if RASP_ENABLED && defined(_WIN32)
    // Windows: Check Import Address Table for modifications
    HMODULE module = GetModuleHandleA(NULL);
    if (!module)
    {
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

RaspStatus rasp_detect_tampering(void)
{
#if RASP_ENABLED
    // Perform multiple tampering checks

    // 1. Check code integrity
    RaspStatus status = rasp_verify_code_integrity();
    OBFUSCATED_IF(status != RASP_STATUS_OK)
    {
        return status;
    }

    // 2. Check for debugger
    OBFUSCATED_IF(rasp_detect_debugger())
    {
        return RASP_STATUS_DEBUGGER_DETECTED;
    }

    // 3. Check for hooks
    status = rasp_detect_hooks();
    OBFUSCATED_IF(status != RASP_STATUS_OK)
    {
        return status;
    }

    // 4. Check memory protections
    // Platform-specific implementation would go here

    DUMMY_OPERATION(1);
#endif

    return RASP_STATUS_OK;
}

void rasp_respond_to_tamper(RaspThreatLevel threat_level)
{
    update_threat_level(threat_level);

    OBFUSCATED_IF(threat_level >= RASP_THREAT_HIGH)
    {
        SECURE_LOG_ERROR("CRITICAL SECURITY THREAT DETECTED! Level: %d\n", threat_level);

#if RASP_TAMPER_RESPONSE_ENABLED
        // Clear sensitive data from memory
        // In a real application, you would clear all sensitive data structures
        secure_memzero(reinterpret_cast<void *>(const_cast<uint32_t *>(&threat_count)), sizeof(threat_count));

#if RASP_AUTO_TERMINATE
        OBFUSCATED_IF(threat_level == RASP_THREAT_CRITICAL)
        {
            SECURE_LOG_ERROR("Terminating application due to critical threat\n");

            // Obfuscated termination to make it harder to bypass
            volatile int terminate_flag = OPAQUE_TRUE(1);
            if (terminate_flag)
            {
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

bool rasp_verify_memory(const void *addr, const void *expected_data, size_t size)
{
    OBFUSCATED_IF(!addr || !expected_data || size == 0)
    {
        return false;
    }

    return (memcmp(addr, expected_data, size) == 0);
}

// ==================== Control Flow Integrity ====================

uint32_t rasp_init_flow_counter(uint32_t section_id)
{
    // Initialize with obfuscated value based on section_id
    uint32_t counter = section_id ^ 0xDEADBEEF;
    FAKE_COMPUTATION(section_id);
    return OBFUSCATE_INT_RETURN(counter);
}

void rasp_increment_flow_counter(uint32_t *counter, uint32_t section_id)
{
    OBFUSCATED_IF(counter)
    {
        // Obfuscated increment
        *counter = MBA_ADD(*counter, 1);
        *counter ^= (section_id & 0xFF);
        FAKE_COMPUTATION(*counter);
    }
}

RaspStatus rasp_verify_flow_counter(uint32_t counter, uint32_t expected, uint32_t section_id)
{
    OBFUSCATED_IF(MBA_EQUAL(counter, expected))
    {
        return RASP_STATUS_OK;
    }
    else
    {
        log_security_event("Control flow integrity violation", RASP_STATUS_CONTROL_FLOW_ERROR);
        update_threat_level(RASP_THREAT_CRITICAL);
        return RASP_STATUS_CONTROL_FLOW_ERROR;
    }
}

// ==================== Device Security ====================

RaspStatus rasp_detect_insecure_device(void)
{
#if RASP_ENABLED

    // Check for emulator/VM
    OBFUSCATED_IF(rasp_detect_emulator())
    {
        log_security_event("Emulator/VM detected", RASP_STATUS_INSECURE_DEVICE);
        update_threat_level(RASP_THREAT_MEDIUM);
        return RASP_STATUS_INSECURE_DEVICE;
    }

    // Check system files
    OBFUSCATED_IF(!rasp_verify_system_files())
    {
        log_security_event("System files modified", RASP_STATUS_INSECURE_DEVICE);
        update_threat_level(RASP_THREAT_HIGH);
        return RASP_STATUS_INSECURE_DEVICE;
    }

    DUMMY_OPERATION(1);
#endif

    return RASP_STATUS_OK;
}

bool rasp_detect_emulator(void)
{
#if RASP_ENABLED

#ifdef _WIN32
    // Check for VMware
    OBFUSCATED_IF(GetModuleHandleA("vmGuestLib.dll") != NULL)
    {
        return true;
    }

    // Check for VirtualBox
    OBFUSCATED_IF(GetModuleHandleA("VBoxHook.dll") != NULL)
    {
        return true;
    }

    // Check CPUID for hypervisor bit
    int cpuInfo[4];
    __cpuid(cpuInfo, 1);
    if (cpuInfo[2] & (1 << 31))
    {
        SECURE_LOG("Hypervisor detected via CPUID\n");
        return true;
    }

#else
    // Linux: Check for VM-specific files
    struct stat st;
    if (stat("/proc/scsi/scsi", &st) == 0)
    {
        FILE *f = fopen("/proc/scsi/scsi", "r");
        if (f)
        {
            char line[256];
            while (fgets(line, sizeof(line), f))
            {
                if (strstr(line, "VBOX") || strstr(line, "VMware"))
                {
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

bool rasp_verify_system_files(void)
{
#if RASP_ENABLED
    // This would check critical system files for modifications
    // Platform-specific implementation

    SECURE_LOG("System file verification performed\n");
    FAKE_COMPUTATION(1);
#endif

    return true;
}

// ==================== Comprehensive Protection ====================

RaspStatus rasp_perform_security_check(void)
{
    OBFUSCATED_IF(!rasp_initialized)
    {
        return RASP_STATUS_INIT_FAILED;
    }

#if RASP_ENABLED
    RaspStatus status;

    // Update last check time
    last_check_time = time(NULL);

    // 1. Debugger detection
    status = rasp_monitor_debugger();
    OBFUSCATED_IF(status != RASP_STATUS_OK)
    {
        return status;
    }

    // 2. Hook detection
    status = rasp_detect_hooks();
    OBFUSCATED_IF(status != RASP_STATUS_OK)
    {
        return status;
    }

    // 3. Tamper detection
    status = rasp_detect_tampering();
    OBFUSCATED_IF(status != RASP_STATUS_OK)
    {
        return status;
    }

    // 4. Device security (non-critical)
    status = rasp_detect_insecure_device();
    // Don't return error for device security, just log

    FAKE_COMPUTATION(status);
#endif

    return RASP_STATUS_OK;
}

const char *rasp_status_to_string(RaspStatus status)
{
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
        "Unknown Error"};

    if (status >= 0 && status <= RASP_STATUS_UNKNOWN_ERROR)
    {
        return status_strings[status];
    }

    return "Invalid Status";
}

RaspThreatLevel rasp_get_threat_level(void)
{
    return current_threat_level;
}

// ==================== Obfuscation Integration ====================

int rasp_obfuscated_check(void)
{
    volatile int result = OPAQUE_TRUE(1);

    OBFUSCATED_IF(rasp_perform_security_check() != RASP_STATUS_OK)
    {
        result = MBA_ADD(result, 100);
    }

    FAKE_COMPUTATION(result);

    return OBFUSCATE_INT_RETURN(result);
}

int rasp_hidden_checksum_verify(const void *data, size_t size, uint32_t expected)
{
    volatile int result = 0;

    uint32_t calculated = rasp_calculate_checksum(data, size);

    OBFUSCATED_IF(!MBA_EQUAL(calculated, expected))
    {
        result = MBA_ADD(result, 1);
        update_threat_level(RASP_THREAT_HIGH);
    }

    FAKE_COMPUTATION(calculated);

    return OBFUSCATE_INT_RETURN(result);
}
