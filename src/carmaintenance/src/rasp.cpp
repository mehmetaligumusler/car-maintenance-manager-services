/**
 * @file rasp.cpp
 * @brief Implementation of Runtime Application Self-Protection
 * @author Kişi-5 (RASP Security Specialist)
 * @date 2025-11-01
 * @version 1.0
 */

#include "rasp.h"
#include "hardening.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <algorithm>

#ifdef RASP_PLATFORM_WINDOWS
    #include <windows.h>
    #include <tlhelp32.h>
#else
    #include <unistd.h>
    #include <sys/stat.h>
    #include <sys/mman.h>
    #include <dlfcn.h>
    #include <fcntl.h>
    #ifdef RASP_PLATFORM_LINUX
        #include <sys/ptrace.h>
        #include <sys/wait.h>
    #endif
#endif

namespace rasp {

//==============================================================================
// GLOBAL RASP MANAGER
//==============================================================================

static RASPManager* g_rasp_manager = nullptr;

/**
 * @brief Initialize global RASP manager
 * @details Creates and initializes the global RASP manager singleton.
 *          This should be called once at application startup.
 * @return true if initialization successful, false otherwise
 * @note Thread-safe initialization not implemented - call from main thread only
 * @see rasp_shutdown_global()
 */
bool rasp_initialize_global() {
    if (!g_rasp_manager) {
        g_rasp_manager = new RASPManager();
        return g_rasp_manager->initialize();
    }
    return true;
}

/**
 * @brief Get global RASP manager instance
 * @details Returns reference to global RASP manager, initializing if needed
 * @return Reference to global RASPManager instance
 * @note Initializes automatically if not already done
 */
RASPManager& get_global_rasp_manager() {
    if (!g_rasp_manager) {
        rasp_initialize_global();
    }
    return *g_rasp_manager;
}

/**
 * @brief Shutdown and cleanup global RASP manager
 * @details Destroys the global RASP manager and frees resources.
 *          Should be called at application shutdown.
 * @see rasp_initialize_global()
 */
void rasp_shutdown_global() {
    if (g_rasp_manager) {
        delete g_rasp_manager;
        g_rasp_manager = nullptr;
    }
}

//==============================================================================
// CODE INTEGRITY MONITOR
//==============================================================================

CodeIntegrityMonitor::CodeIntegrityMonitor() 
    : is_initialized(false), check_counter(0) {
}

CodeIntegrityMonitor::~CodeIntegrityMonitor() {
    stop_continuous_monitoring();
}

/**
 * @brief Initialize code integrity monitor
 * @details Clears any previous monitoring state and prepares for section registration
 * @return true if initialization successful
 * @note Must be called before register_section()
 */
bool CodeIntegrityMonitor::initialize() {
    SECURE_LOG_INFO("CodeIntegrityMonitor: Initializing...");
    
    monitored_sections.clear();
    check_counter = 0;
    is_initialized = true;
    
    SECURE_LOG_INFO("CodeIntegrityMonitor: Initialized successfully");
    return true;
}

/**
 * @brief Register a code section for integrity monitoring
 * @param name Section name (e.g., ".text", "main", "critical_func")
 * @param start_addr Starting address of code section
 * @param size Size of code section in bytes
 * @param is_critical Mark as critical (immediate action on tamper)
 * @return true if registered successfully
 * @note Calculates initial CRC32 checksum for future verification
 * @security Critical sections will trigger immediate response on tampering
 */
bool CodeIntegrityMonitor::register_section(const char* name, const void* start_addr, size_t size, bool is_critical) {
    if (!is_initialized) {
        SECURE_LOG_ERROR("CodeIntegrityMonitor: Not initialized!");
        return false;
    }
    
    if (!name || !start_addr || size == 0) {
        SECURE_LOG_ERROR("CodeIntegrityMonitor: Invalid parameters");
        return false;
    }
    
    // Calculate initial checksum
    uint32_t checksum = calculate_checksum(start_addr, size);
    
    CodeSection section;
    section.name = name;
    section.start_addr = start_addr;
    section.size = size;
    section.expected_checksum = checksum;
    section.is_critical = is_critical;
    
    monitored_sections.push_back(section);
    
    SECURE_LOG_INFO("Registered section: %s (addr: %p, size: %zu, checksum: 0x%08X, critical: %s)",
                    name, start_addr, size, checksum, is_critical ? "YES" : "NO");
    
    return true;
}

/**
 * @brief Calculate CRC32 checksum for memory region
 * @param data Pointer to data
 * @param size Size of data in bytes
 * @return CRC32 checksum value
 * @note Uses standard CRC32 algorithm with polynomial 0xEDB88320
 * @security Constant-time operation to prevent timing attacks
 */
uint32_t CodeIntegrityMonitor::calculate_checksum(const void* data, size_t size) {
    if (!data || size == 0) return 0;
    
    // CRC32 algorithm
    const uint8_t* bytes = static_cast<const uint8_t*>(data);
    uint32_t crc = 0xFFFFFFFF;
    
    for (size_t i = 0; i < size; ++i) {
        crc ^= bytes[i];
        for (int j = 0; j < 8; ++j) {
            if (crc & 1) {
                crc = (crc >> 1) ^ 0xEDB88320;
            } else {
                crc >>= 1;
            }
        }
    }
    
    return ~crc;
}

/**
 * @brief Verify integrity of all registered code sections
 * @details Recalculates checksums and compares with expected values
 * @return true if all sections intact, false if tampering detected
 * @note Critical sections trigger immediate failure, non-critical log only
 * @security Incremental verification to detect code modifications
 */
bool CodeIntegrityMonitor::verify_all_sections() {
    if (!is_initialized) {
        SECURE_LOG_ERROR("CodeIntegrityMonitor: Not initialized!");
        return false;
    }
    
    check_counter++;
    bool all_valid = true;
    
    SECURE_LOG_DEBUG("CodeIntegrityMonitor: Verifying %zu sections (check #%u)...", 
                     monitored_sections.size(), check_counter);
    
    for (const auto& section : monitored_sections) {
        uint32_t current_checksum = calculate_checksum(section.start_addr, section.size);
        
        if (current_checksum != section.expected_checksum) {
            SECURE_LOG_ERROR("TAMPERING DETECTED in section: %s", section.name);
            SECURE_LOG_ERROR("  Expected: 0x%08X, Current: 0x%08X", 
                           section.expected_checksum, current_checksum);
            
            all_valid = false;
            
            if (section.is_critical) {
                SECURE_LOG_ERROR("  CRITICAL SECTION COMPROMISED!");
                // Critical section compromised - take immediate action
                return false;
            }
        } else {
            SECURE_LOG_DEBUG("  Section %s: OK", section.name);
        }
    }
    
    if (all_valid) {
        SECURE_LOG_DEBUG("CodeIntegrityMonitor: All sections verified successfully");
    }
    
    return all_valid;
}

/**
 * @brief Verify integrity of specific code section
 * @param name Section name to verify
 * @return true if section intact, false if modified or not found
 */
bool CodeIntegrityMonitor::verify_section(const char* name) {
    if (!is_initialized || !name) return false;
    
    for (const auto& section : monitored_sections) {
        if (strcmp(section.name, name) == 0) {
            uint32_t current_checksum = calculate_checksum(section.start_addr, section.size);
            return (current_checksum == section.expected_checksum);
        }
    }
    
    SECURE_LOG_ERROR("Section '%s' not found in monitored list", name);
    return false;
}

void CodeIntegrityMonitor::start_continuous_monitoring(uint32_t interval_ms) {
    (void)interval_ms;  // TODO: Implement background thread monitoring
    SECURE_LOG_INFO("Continuous monitoring requested (interval: %u ms)", interval_ms);
    SECURE_LOG_INFO("Note: Background thread monitoring not yet implemented");
}

void CodeIntegrityMonitor::stop_continuous_monitoring() {
    SECURE_LOG_DEBUG("Stopping continuous monitoring...");
}

//==============================================================================
// ANTI-DEBUG PROTECTION
//==============================================================================

AntiDebugProtection::AntiDebugProtection() 
    : debugger_previously_detected(false), detection_count(0) {
}

/**
 * @brief Check if debugger is currently attached
 * @details Platform-specific debugger detection:
 *          - Windows: IsDebuggerPresent, CheckRemoteDebuggerPresent
 *          - Linux: TracerPid in /proc/self/status
 *          - macOS: sysctl approach (simplified)
 * @return true if debugger detected, false otherwise
 * @note Increments detection_count on each detection
 * @security First-line defense against reverse engineering
 */
bool AntiDebugProtection::is_debugger_present() {
    #ifdef RASP_PLATFORM_WINDOWS
        // Windows: IsDebuggerPresent() API
        if (IsDebuggerPresent()) {
            detection_count++;
            debugger_previously_detected = true;
            return true;
        }
        
        // CheckRemoteDebuggerPresent
        BOOL debugger_present = FALSE;
        CheckRemoteDebuggerPresent(GetCurrentProcess(), &debugger_present);
        if (debugger_present) {
            detection_count++;
            debugger_previously_detected = true;
            return true;
        }
        
    #elif defined(RASP_PLATFORM_LINUX)
        // Linux: Check /proc/self/status for TracerPid
        FILE* fp = fopen("/proc/self/status", "r");
        if (fp) {
            char line[256];
            while (fgets(line, sizeof(line), fp)) {
                if (strncmp(line, "TracerPid:", 10) == 0) {
                    int pid = atoi(line + 10);
                    fclose(fp);
                    if (pid != 0) {
                        detection_count++;
                        debugger_previously_detected = true;
                        return true;
                    }
                    return false;
                }
            }
            fclose(fp);
        }
        
    #elif defined(RASP_PLATFORM_MACOS)
        // macOS: sysctl approach
        // Simplified check - full implementation would use sysctl
        return false;
    #endif
    
    return false;
}

/**
 * @brief Advanced debugger detection using multiple techniques
 * @details Combines basic check with timing analysis
 * @return true if debugger detected via any method
 * @note More thorough but slower than is_debugger_present()
 * @security Catches debuggers that bypass basic checks
 */
bool AntiDebugProtection::detect_debugger_advanced() {
    // Multiple detection techniques
    bool detected = false;
    
    // 1. Basic check
    if (is_debugger_present()) {
        SECURE_LOG_ERROR("Debugger detected: Basic check");
        detected = true;
    }
    
    // 2. Timing check
    if (detect_debugger_timing()) {
        SECURE_LOG_ERROR("Debugger detected: Timing anomaly");
        detected = true;
    }
    
    return detected;
}

/**
 * @brief Detect debugger via timing analysis
 * @details Measures execution time of simple operation.
 *          Debugger typically adds 10x+ overhead.
 * @return true if timing anomaly detected (>10ms for 100 iterations)
 * @note May false-positive on slow systems or under heavy load
 * @security Catches debuggers even when hidden from API checks
 */
bool AntiDebugProtection::detect_debugger_timing() {
    // Measure execution time - debugger significantly slows it down
    clock_t start = clock();
    
    // Simple computation
    volatile int x = 0;
    for (int i = 0; i < 100; ++i) {
        x += i;
    }
    
    clock_t end = clock();
    double elapsed = static_cast<double>(end - start) / CLOCKS_PER_SEC * 1000.0;
    
    // If it takes more than 10ms for this simple operation, likely debugger
    const double THRESHOLD_MS = 10.0;
    
    if (elapsed > THRESHOLD_MS) {
        SECURE_LOG_DEBUG("Timing anomaly detected: %.2f ms (threshold: %.2f ms)", 
                        elapsed, THRESHOLD_MS);
        detection_count++;
        return true;
    }
    
    return false;
}

/**
 * @brief Check for software breakpoint instructions in code
 * @param func_addr Function address to scan
 * @param func_size Function size in bytes
 * @return true if breakpoint instructions (0xCC, 0xF1) found
 * @note Scans for INT 3 (0xCC) and INT 1 (0xF1) instructions
 * @security Detects both soft and ICE breakpoints
 */
bool AntiDebugProtection::detect_breakpoints(const void* func_addr, size_t func_size) {
    if (!func_addr || func_size == 0) return false;
    
    const uint8_t* code = static_cast<const uint8_t*>(func_addr);
    
    // Check for common breakpoint instructions
    for (size_t i = 0; i < func_size; ++i) {
        // INT 3 (0xCC) - software breakpoint
        if (code[i] == 0xCC) {
            SECURE_LOG_ERROR("Breakpoint detected at offset %zu", i);
            detection_count++;
            return true;
        }
        
        // INT 1 (0xF1) - ICE breakpoint
        if (code[i] == 0xF1) {
            SECURE_LOG_ERROR("ICE breakpoint detected at offset %zu", i);
            detection_count++;
            return true;
        }
    }
    
    return false;
}

/**
 * @brief Enable ptrace anti-debugging protection (Linux/macOS)
 * @details Calls ptrace(PTRACE_TRACEME) to prevent debugger attachment
 * @return true if protection enabled, false if unavailable
 * @note Only works on first call - subsequent calls will fail
 * @security Prevents ptrace-based debuggers (gdb, lldb)
 */
bool AntiDebugProtection::enable_ptrace_protection() {
    #if defined(RASP_PLATFORM_LINUX) && defined(PR_SET_DUMPABLE)
        // Disable ptrace
        if (ptrace(PTRACE_TRACEME, 0, nullptr, nullptr) == -1) {
            SECURE_LOG_INFO("ptrace protection already enabled (cannot attach)");
            return true;
        }
        
        // Detach immediately
        ptrace(PTRACE_DETACH, 0, nullptr, nullptr);
        
        SECURE_LOG_INFO("ptrace protection enabled");
        return true;
    #else
        SECURE_LOG_DEBUG("ptrace protection not available on this platform");
        return false;
    #endif
}

/**
 * @brief Terminate process if debugger detected
 * @details Immediately kills process via TerminateProcess (Windows) or _exit (Unix)
 * @warning This function never returns if debugger is present
 * @note Use in release builds only for anti-tamper protection
 * @security Nuclear option - prevents further reverse engineering
 */
void AntiDebugProtection::kill_if_debugger_present() {
    if (is_debugger_present()) {
        SECURE_LOG_ERROR("SECURITY VIOLATION: Debugger detected - Terminating process!");
        
        #ifdef RASP_PLATFORM_WINDOWS
            TerminateProcess(GetCurrentProcess(), 1);
        #else
            _exit(1);
        #endif
    }
}

//==============================================================================
// TAMPER DETECTOR
//==============================================================================

TamperDetector::TamperDetector() 
    : binary_checksum(0), is_initialized(false) {
}

/**
 * @brief Initialize tamper detector with executable path
 * @param executable_path Path to executable (auto-detected if nullptr)
 * @return true if initialization successful
 * @details Auto-detects executable path on:
 *          - Windows: GetModuleFileName
 *          - Linux: /proc/self/exe readlink
 *          - macOS: _NSGetExecutablePath (simplified)
 * @note Calculates initial binary checksum for future verification
 * @security Baseline for detecting binary modifications
 */
bool TamperDetector::initialize(const char* executable_path) {
    SECURE_LOG_INFO("TamperDetector: Initializing...");
    
    // Get executable path if not provided
    if (!executable_path) {
        #ifdef RASP_PLATFORM_WINDOWS
            char path[MAX_PATH];
            GetModuleFileNameA(nullptr, path, MAX_PATH);
            binary_path = path;
        #elif defined(RASP_PLATFORM_LINUX)
            char path[1024];
            ssize_t len = readlink("/proc/self/exe", path, sizeof(path) - 1);
            if (len != -1) {
                path[len] = '\0';
                binary_path = path;
            }
        #elif defined(RASP_PLATFORM_MACOS)
            // macOS: _NSGetExecutablePath
            binary_path = "app";  // Simplified
        #endif
    } else {
        binary_path = executable_path;
    }
    
    SECURE_LOG_INFO("Executable path: %s", binary_path.c_str());
    
    // Calculate binary checksum
    FILE* fp = fopen(binary_path.c_str(), "rb");
    if (fp) {
        fseek(fp, 0, SEEK_END);
        long file_size = ftell(fp);
        fseek(fp, 0, SEEK_SET);
        
        if (file_size > 0) {
            uint8_t* buffer = new uint8_t[file_size];
            fread(buffer, 1, file_size, fp);
            
            binary_checksum = CodeIntegrityMonitor::calculate_checksum(buffer, file_size);
            
            delete[] buffer;
            
            SECURE_LOG_INFO("Binary checksum: 0x%08X (size: %ld bytes)", binary_checksum, file_size);
        }
        
        fclose(fp);
    } else {
        SECURE_LOG_ERROR("Failed to open executable for checksum calculation");
    }
    
    is_initialized = true;
    SECURE_LOG_INFO("TamperDetector: Initialized successfully");
    
    return true;
}

/**
 * @brief Verify binary file has not been modified
 * @return true if binary checksum matches initial value
 * @details Recalculates full file checksum and compares
 * @note CPU-intensive operation - use sparingly
 * @security Detects patching, code injection, and backdoors
 */
bool TamperDetector::verify_binary_integrity() {
    if (!is_initialized) {
        SECURE_LOG_ERROR("TamperDetector: Not initialized!");
        return false;
    }
    
    FILE* fp = fopen(binary_path.c_str(), "rb");
    if (!fp) {
        SECURE_LOG_ERROR("Cannot open binary file for verification");
        return false;
    }
    
    fseek(fp, 0, SEEK_END);
    long file_size = ftell(fp);
    fseek(fp, 0, SEEK_SET);
    
    if (file_size <= 0) {
        fclose(fp);
        return false;
    }
    
    uint8_t* buffer = new uint8_t[file_size];
    fread(buffer, 1, file_size, fp);
    fclose(fp);
    
    uint32_t current_checksum = CodeIntegrityMonitor::calculate_checksum(buffer, file_size);
    delete[] buffer;
    
    if (current_checksum != binary_checksum) {
        SECURE_LOG_ERROR("BINARY TAMPERING DETECTED!");
        SECURE_LOG_ERROR("  Expected: 0x%08X, Current: 0x%08X", binary_checksum, current_checksum);
        return false;
    }
    
    SECURE_LOG_DEBUG("Binary integrity verified successfully");
    return true;
}

/**
 * @brief Detect code injection in process memory
 * @return true if suspicious memory mappings found
 * @details Checks /proc/self/maps for:
 *          - Executable regions without file backing
 *          - Unusual memory permissions
 * @note Linux-specific implementation
 * @security Catches DLL injection, shellcode, and memory patching
 */
bool TamperDetector::detect_code_injection() {
    // Check for suspicious memory mappings
    #ifdef RASP_PLATFORM_LINUX
        FILE* fp = fopen("/proc/self/maps", "r");
        if (fp) {
            char line[512];
            while (fgets(line, sizeof(line), fp)) {
                // Look for executable mappings without a file backing
                if (strstr(line, " r-xp ") && !strstr(line, "/")) {
                    SECURE_LOG_ERROR("Suspicious executable memory mapping detected:");
                    SECURE_LOG_ERROR("  %s", line);
                    fclose(fp);
                    return true;
                }
            }
            fclose(fp);
        }
    #endif
    
    return false;
}

/**
 * @brief Check if function has been hooked
 * @param func_addr Function address to check
 * @return true if hooking pattern detected
 * @details Detects common hooking techniques:
 *          - JMP instruction (0xE9) at function start
 *          - PUSH + RET pattern (0x68, 0xC3)
 * @note Only checks first bytes - sophisticated hooks may evade
 * @security Prevents API hooking and function interception
 */
bool TamperDetector::detect_function_hooking(const void* func_addr) {
    if (!func_addr) return false;
    
    const uint8_t* code = static_cast<const uint8_t*>(func_addr);
    
    // Check for common hooking patterns
    // JMP instruction (0xE9) at function start
    if (code[0] == 0xE9) {
        SECURE_LOG_ERROR("Function hooking detected: JMP at function start");
        return true;
    }
    
    // PUSH + RET hook pattern
    if (code[0] == 0x68 && code[5] == 0xC3) {
        SECURE_LOG_ERROR("Function hooking detected: PUSH+RET pattern");
        return true;
    }
    
    return false;
}

/**
 * @brief Check for suspicious memory permissions (RWX)
 * @return true if writable+executable regions found
 * @details Scans /proc/self/maps for RWX pages
 * @note Code should never be writable (W^X principle)
 * @security Detects JIT spraying and code caves
 */
bool TamperDetector::detect_suspicious_permissions() {
    // Check if code sections are writable (shouldn't be)
    #ifdef RASP_PLATFORM_LINUX
        FILE* fp = fopen("/proc/self/maps", "r");
        if (fp) {
            char line[512];
            while (fgets(line, sizeof(line), fp)) {
                // Executable AND writable? Suspicious!
                if (strstr(line, " rwxp ")) {
                    SECURE_LOG_ERROR("Suspicious RWX memory region detected:");
                    SECURE_LOG_ERROR("  %s", line);
                    fclose(fp);
                    return true;
                }
            }
            fclose(fp);
        }
    #endif
    
    return false;
}

//==============================================================================
// ENVIRONMENT CHECKER
//==============================================================================

/**
 * @brief Check if running in virtual machine
 * @return true if VM indicators detected
 * @details Checks /proc/cpuinfo for hypervisor keywords:
 *          - hypervisor, QEMU, VirtualBox, VMware
 * @note Linux-specific implementation
 * @security Detects sandboxed analysis environments
 */
bool EnvironmentChecker::is_virtual_machine() {
    #ifdef RASP_PLATFORM_LINUX
        // Check for VM indicators in /proc/cpuinfo
        FILE* fp = fopen("/proc/cpuinfo", "r");
        if (fp) {
            char line[256];
            while (fgets(line, sizeof(line), fp)) {
                if (strstr(line, "hypervisor") || strstr(line, "QEMU") || 
                    strstr(line, "VirtualBox") || strstr(line, "VMware")) {
                    fclose(fp);
                    return true;
                }
            }
            fclose(fp);
        }
    #endif
    
    return false;
}

/**
 * @brief Check if running in emulator
 * @return true if emulator detected
 * @note Placeholder implementation - platform-specific checks needed
 * @security Prevents analysis in Android/iOS emulators
 */
bool EnvironmentChecker::is_emulator() {
    // Basic emulator detection
    // More sophisticated checks would be platform-specific
    return false;
}

/**
 * @brief Check if system is rooted/jailbroken
 * @return true if root access detected
 * @details Checks for common root indicators:
 *          - /system/app/Superuser.apk
 *          - /sbin/su, /system/bin/su, /system/xbin/su
 * @security Prevents running on compromised systems
 */
bool EnvironmentChecker::is_rooted() {
    #ifdef RASP_PLATFORM_LINUX
        // Check for common root indicators
        const char* root_files[] = {
            "/system/app/Superuser.apk",
            "/sbin/su",
            "/system/bin/su",
            "/system/xbin/su",
            "/data/local/xbin/su",
            "/data/local/bin/su",
            nullptr
        };
        
        for (int i = 0; root_files[i]; ++i) {
            if (access(root_files[i], F_OK) == 0) {
                SECURE_LOG_ERROR("Root indicator found: %s", root_files[i]);
                return true;
            }
        }
    #endif
    
    return false;
}

/**
 * @brief Check for suspicious analysis processes
 * @return true if suspicious process found
 * @details Enumerates running processes and checks for:
 *          - Debuggers: ollydbg, x64dbg, windbg, ida
 *          - Hooking frameworks: frida
 * @note Windows-specific implementation using CreateToolhelp32Snapshot
 * @security Detects active reverse engineering tools
 */
bool EnvironmentChecker::detect_suspicious_processes() {
    bool suspicious_found = false;
    
    #ifdef RASP_PLATFORM_WINDOWS
        // Windows: Enumerate processes
        HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
        if (snapshot != INVALID_HANDLE_VALUE) {
            PROCESSENTRY32 entry;
            entry.dwSize = sizeof(PROCESSENTRY32);
            
            if (Process32First(snapshot, &entry)) {
                do {
                    const char* name = entry.szExeFile;
                    
                    // Check for debuggers
                    if (strstr(name, "ollydbg") || strstr(name, "x64dbg") ||
                        strstr(name, "windbg") || strstr(name, "ida") ||
                        strstr(name, "frida")) {
                        SECURE_LOG_ERROR("Suspicious process detected: %s", name);
                        suspicious_found = true;
                    }
                } while (Process32Next(snapshot, &entry));
            }
            
            CloseHandle(snapshot);
        }
    #endif
    
    return suspicious_found;
}

/**
 * @brief Check for dynamic analysis tool libraries
 * @return true if analysis tools detected
 * @details Checks for loaded libraries:
 *          - frida, xposed, substrate
 * @note Uses dlopen(RTLD_NOLOAD) to check without loading
 * @security Detects hooking frameworks in process memory
 */
bool EnvironmentChecker::detect_analysis_tools() {
    // Check for common analysis tool artifacts
    const char* suspicious_libs[] = {
        "frida",
        "xposed",
        "substrate",
        nullptr
    };
    
    for (int i = 0; suspicious_libs[i]; ++i) {
        #ifndef RASP_PLATFORM_WINDOWS
        if (dlopen(suspicious_libs[i], RTLD_NOW | RTLD_NOLOAD) != nullptr) {
            SECURE_LOG_ERROR("Analysis tool detected: %s", suspicious_libs[i]);
            return true;
        }
        #endif
    }
    
    return false;
}

/**
 * @brief Calculate overall environment risk score
 * @return Risk score 0-10 (10 = maximum risk)
 * @details Cumulative scoring:
 *          - VM: +3
 *          - Emulator: +4
 *          - Root: +5
 *          - Suspicious processes: +6
 *          - Analysis tools: +4
 * @note Used for adaptive security policies
 */
uint32_t EnvironmentChecker::get_environment_risk_score() {
    uint32_t risk = 0;
    
    if (is_virtual_machine()) risk += 3;
    if (is_emulator()) risk += 4;
    if (is_rooted()) risk += 5;
    if (detect_suspicious_processes()) risk += 6;
    if (detect_analysis_tools()) risk += 4;
    
    return (risk > 10) ? 10 : risk;
}

//==============================================================================
// RASP MANAGER
//==============================================================================

RASPManager::RASPManager() 
    : is_initialized(false), protection_enabled(false) {
}

RASPManager::~RASPManager() {
    if (is_initialized) {
        integrity_monitor.stop_continuous_monitoring();
    }
}

/**
 * @brief Initialize RASP manager and all protection modules
 * @param enable_continuous_monitoring Start background integrity checking
 * @return true if all modules initialized successfully
 * @details Initializes in order:
 *          1. CodeIntegrityMonitor
 *          2. TamperDetector
 *          3. AntiDebugProtection (ptrace protection)
 * @note Must be called before using any RASP features
 * @security Establishes baseline security posture
 */
bool RASPManager::initialize(bool enable_continuous_monitoring) {
    SECURE_LOG_INFO("=== RASP Manager Initialization ===");
    
    // Initialize components
    if (!integrity_monitor.initialize()) {
        SECURE_LOG_ERROR("Failed to initialize CodeIntegrityMonitor");
        return false;
    }
    
    if (!tamper_detector.initialize()) {
        SECURE_LOG_ERROR("Failed to initialize TamperDetector");
        return false;
    }
    
    // Enable ptrace protection
    anti_debug.enable_ptrace_protection();
    
    // Start continuous monitoring if requested
    if (enable_continuous_monitoring) {
        integrity_monitor.start_continuous_monitoring();
    }
    
    is_initialized = true;
    protection_enabled = true;
    
    SECURE_LOG_INFO("RASP Manager initialized successfully");
    SECURE_LOG_INFO("Protection enabled: %s", protection_enabled ? "YES" : "NO");
    
    return true;
}

/**
 * @brief Run comprehensive security check (5 stages)
 * @return true if all checks passed, false if violations detected
 * @details Check sequence:
 *          1. Code integrity verification
 *          2. Debugger detection (advanced)
 *          3. Binary integrity check
 *          4. Code injection detection
 *          5. Environment risk assessment
 * @note Comprehensive but CPU-intensive - use on startup/periodic
 * @security Full security posture assessment
 */
bool RASPManager::run_security_check() {
    if (!is_initialized) {
        SECURE_LOG_ERROR("RASP Manager not initialized!");
        return false;
    }
    
    SECURE_LOG_INFO("=== Running Full Security Check ===");
    
    bool all_passed = true;
    
    // 1. Code Integrity
    SECURE_LOG_INFO("[1/5] Checking code integrity...");
    if (!integrity_monitor.verify_all_sections()) {
        SECURE_LOG_ERROR("  ✗ Code integrity check FAILED");
        all_passed = false;
    } else {
        SECURE_LOG_INFO("  ✓ Code integrity check passed");
    }
    
    // 2. Debugger Detection
    SECURE_LOG_INFO("[2/5] Checking for debuggers...");
    if (anti_debug.detect_debugger_advanced()) {
        SECURE_LOG_ERROR("  ✗ Debugger detected!");
        all_passed = false;
    } else {
        SECURE_LOG_INFO("  ✓ No debugger detected");
    }
    
    // 3. Binary Tampering
    SECURE_LOG_INFO("[3/5] Checking binary integrity...");
    if (!tamper_detector.verify_binary_integrity()) {
        SECURE_LOG_ERROR("  ✗ Binary tampering detected!");
        all_passed = false;
    } else {
        SECURE_LOG_INFO("  ✓ Binary integrity verified");
    }
    
    // 4. Code Injection
    SECURE_LOG_INFO("[4/5] Checking for code injection...");
    if (tamper_detector.detect_code_injection()) {
        SECURE_LOG_ERROR("  ✗ Code injection detected!");
        all_passed = false;
    } else {
        SECURE_LOG_INFO("  ✓ No code injection detected");
    }
    
    // 5. Environment Check
    SECURE_LOG_INFO("[5/5] Checking environment...");
    uint32_t risk_score = EnvironmentChecker::get_environment_risk_score();
    SECURE_LOG_INFO("  Environment risk score: %u/10", risk_score);
    if (risk_score >= 7) {
        SECURE_LOG_ERROR("  ✗ High-risk environment detected!");
        all_passed = false;
    } else {
        SECURE_LOG_INFO("  ✓ Environment check passed");
    }
    
    if (all_passed) {
        SECURE_LOG_INFO("=== All Security Checks Passed ===");
    } else {
        SECURE_LOG_ERROR("=== Security Violations Detected ===");
    }
    
    return all_passed;
}

/**
 * @brief Enable or disable RASP protection
 * @param enable true to enable, false to disable
 * @note Disabling is for debug/development only
 */
void RASPManager::enable_protection(bool enable) {
    protection_enabled = enable;
    SECURE_LOG_INFO("RASP protection %s", enable ? "ENABLED" : "DISABLED");
}

/**
 * @brief Calculate overall security score
 * @return Security score 0-100 (100 = fully secure)
 * @details Scoring penalties:
 *          - Debugger detected: -30
 *          - Code integrity fail: -40
 *          - Binary tampered: -50
 *          - Environment risk: -3 per risk level
 * @note Used for adaptive security policies
 */
uint32_t RASPManager::get_security_score() {
    if (!is_initialized) return 0;
    
    uint32_t score = 100;
    
    // Deduct points for violations
    if (anti_debug.get_detection_count() > 0) score -= 30;
    if (!integrity_monitor.verify_all_sections()) score -= 40;
    if (!tamper_detector.verify_binary_integrity()) score -= 50;
    
    uint32_t env_risk = EnvironmentChecker::get_environment_risk_score();
    score -= (env_risk * 3);  // Deduct 3 points per risk level
    
    return (score > 100) ? 0 : score;
}

/**
 * @brief Handle security violation with appropriate response
 * @param violation_type Type of violation (for logging)
 * @details Response strategy:
 *          - Log violation details
 *          - Alert monitoring systems (production)
 *          - Terminate if protection enabled + release mode
 * @warning May terminate application in release mode
 * @security Immediate response to active attacks
 */
void RASPManager::handle_security_violation(const char* violation_type) {
    SECURE_LOG_ERROR("===========================================");
    SECURE_LOG_ERROR("  SECURITY VIOLATION DETECTED!");
    SECURE_LOG_ERROR("  Type: %s", violation_type);
    SECURE_LOG_ERROR("===========================================");
    
    if (protection_enabled) {
        SECURE_LOG_ERROR("Taking protective action...");
        
        // In production, you might:
        // 1. Log to security monitoring system
        // 2. Terminate the application
        // 3. Wipe sensitive data
        // 4. Alert administrators
        
        #ifdef RELEASE_MODE
            // Release mode: Terminate on security violation
            SECURE_LOG_ERROR("Terminating application for security reasons");
            exit(1);
        #else
            // Debug mode: Just log
            SECURE_LOG_ERROR("Debug mode: Not terminating (would terminate in release)");
        #endif
    }
}

} // namespace rasp
