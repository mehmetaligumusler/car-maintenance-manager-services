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

bool rasp_initialize_global() {
    if (!g_rasp_manager) {
        g_rasp_manager = new RASPManager();
        return g_rasp_manager->initialize();
    }
    return true;
}

RASPManager& get_global_rasp_manager() {
    if (!g_rasp_manager) {
        rasp_initialize_global();
    }
    return *g_rasp_manager;
}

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

bool CodeIntegrityMonitor::initialize() {
    SECURE_LOG_INFO("CodeIntegrityMonitor: Initializing...");
    
    monitored_sections.clear();
    check_counter = 0;
    is_initialized = true;
    
    SECURE_LOG_INFO("CodeIntegrityMonitor: Initialized successfully");
    return true;
}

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

bool EnvironmentChecker::is_emulator() {
    // Basic emulator detection
    // More sophisticated checks would be platform-specific
    return false;
}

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

void RASPManager::enable_protection(bool enable) {
    protection_enabled = enable;
    SECURE_LOG_INFO("RASP protection %s", enable ? "ENABLED" : "DISABLED");
}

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
