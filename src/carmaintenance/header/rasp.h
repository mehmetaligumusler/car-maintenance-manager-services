/**
 * @file rasp.h
 * @brief Runtime Application Self-Protection (RASP) Techniques
 * @author Kişi-5 (RASP Security Specialist)
 * @date 2025-11-01
 * @version 1.0
 *
 * Bu dosya RASP tekniklerini içerir:
 * - Runtime checksum doğrulaması (Code integrity)
 * - Anti-debug teknikleri (Debugger detection & prevention)
 * - Tamper detection (Binary modification detection)
 * - Environment checks (Emulator/VM detection)
 * - Root/Jailbreak detection
 * - Hooking detection
 *
 * Standards:
 * - OWASP Mobile Top 10 M8: Code Tampering
 * - OWASP Mobile Top 10 M9: Reverse Engineering
 * - NIST SP 800-53: SI-7 (Software, Firmware Integrity)
 */

#ifndef RASP_H
#define RASP_H

#include <string>
#include <cstdint>
#include <cstddef>
#include <vector>

// MSVC compatibility macros
#ifdef _MSC_VER
#define UNUSED_ATTR
#else
#define UNUSED_ATTR __attribute__((unused))
#endif

// Platform detection
#ifdef _WIN32
#define RASP_PLATFORM_WINDOWS
#elif defined(__linux__)
#define RASP_PLATFORM_LINUX
#elif defined(__APPLE__)
#define RASP_PLATFORM_MACOS
#endif

namespace rasp
{

    //==============================================================================
    // 1. CODE INTEGRITY (Runtime Checksum Verification)
    //==============================================================================

    /**
     * @brief Code section information for integrity checking
     */
    struct CodeSection
    {
        const char *name;           // Section name
        const void *start_addr;     // Start address
        size_t size;                // Size in bytes
        uint32_t expected_checksum; // Expected CRC32 checksum
        bool is_critical;           // Is this section critical?
    };

    /**
     * @class CodeIntegrityMonitor
     * @brief Monitors code sections for tampering/modification
     */
    class CodeIntegrityMonitor
    {
    private:
        std::vector<CodeSection> monitored_sections;
        bool is_initialized;
        uint32_t check_counter;

    public:
        CodeIntegrityMonitor();
        ~CodeIntegrityMonitor();

        /**
         * @brief Initialize integrity monitor
         */
        bool initialize();

        /**
         * @brief Register a code section for monitoring
         * @param name Section name (e.g., ".text", "main", "critical_func")
         * @param start_addr Starting address of code section
         * @param size Size of code section in bytes
         * @param is_critical Mark as critical (immediate action on tamper)
         * @return true if registered successfully
         */
        bool register_section(const char *name, const void *start_addr, size_t size, bool is_critical = true);

        /**
         * @brief Calculate checksum for a memory region
         * @param data Pointer to data
         * @param size Size of data
         * @return CRC32 checksum
         */
        static uint32_t calculate_checksum(const void *data, size_t size);

        /**
         * @brief Verify integrity of all registered sections
         * @return true if all sections are intact
         */
        bool verify_all_sections();

        /**
         * @brief Verify integrity of a specific section
         * @param name Section name
         * @return true if section is intact
         */
        bool verify_section(const char *name);

        /**
         * @brief Get number of monitored sections
         */
        size_t get_monitored_count() const { return monitored_sections.size(); }

        /**
         * @brief Continuous integrity monitoring (run in background thread)
         */
        void start_continuous_monitoring(uint32_t interval_ms = 5000);
        void stop_continuous_monitoring();
    };

    //==============================================================================
    // 2. ANTI-DEBUG TECHNIQUES
    //==============================================================================

    /**
     * @class AntiDebugProtection
     * @brief Anti-debugging techniques to prevent reverse engineering
     */
    class AntiDebugProtection
    {
    private:
        UNUSED_ATTR bool debugger_previously_detected; // Reserved for future use
        uint32_t detection_count;

    public:
        AntiDebugProtection();

        /**
         * @brief Check if debugger is currently attached
         * @return true if debugger detected
         */
        bool is_debugger_present();

        /**
         * @brief Check if running under a debugger (multiple techniques)
         * @return true if debugger detected
         */
        bool detect_debugger_advanced();

        /**
         * @brief Detect debugger via timing analysis
         * @details Debugger slows down execution significantly
         * @return true if timing anomaly detected
         */
        bool detect_debugger_timing();

        /**
         * @brief Check for breakpoint instructions in code
         * @param func_addr Function address to check
         * @param func_size Function size
         * @return true if breakpoints detected
         */
        bool detect_breakpoints(const void *func_addr, size_t func_size);

        /**
         * @brief Anti-ptrace protection (Linux/macOS)
         * @details Prevents ptrace attachment
         * @return true if protection enabled successfully
         */
        bool enable_ptrace_protection();

        /**
         * @brief Get number of times debugger was detected
         */
        uint32_t get_detection_count() const { return detection_count; }

        /**
         * @brief Terminate process if debugger detected
         */
        void kill_if_debugger_present();
    };

    //==============================================================================
    // 3. TAMPER DETECTION
    //==============================================================================

    /**
     * @class TamperDetector
     * @brief Detects binary modifications and code injection
     */
    class TamperDetector
    {
    private:
        std::string binary_path;
        uint32_t binary_checksum;
        bool is_initialized;

    public:
        TamperDetector();

        /**
         * @brief Initialize tamper detector
         * @param executable_path Path to executable
         * @return true if initialized successfully
         */
        bool initialize(const char *executable_path = nullptr);

        /**
         * @brief Verify binary file integrity
         * @return true if binary is unmodified
         */
        bool verify_binary_integrity();

        /**
         * @brief Detect code injection in memory
         * @details Checks for unusual memory mappings
         * @return true if injection detected
         */
        bool detect_code_injection();

        /**
         * @brief Check for hooking (function interception)
         * @param func_addr Function address to check
         * @return true if function is hooked
         */
        bool detect_function_hooking(const void *func_addr);

        /**
         * @brief Verify memory permissions
         * @details Checks for writable code sections (potential attack)
         * @return true if suspicious permissions found
         */
        bool detect_suspicious_permissions();

        /**
         * @brief Get binary checksum
         */
        uint32_t get_binary_checksum() const { return binary_checksum; }
    };

    //==============================================================================
    // 4. ENVIRONMENT CHECKS
    //==============================================================================

    /**
     * @class EnvironmentChecker
     * @brief Detects emulators, VMs, and suspicious environments
     */
    class EnvironmentChecker
    {
    public:
        /**
         * @brief Check if running in a virtual machine
         * @return true if VM detected
         */
        static bool is_virtual_machine();

        /**
         * @brief Check if running in an emulator
         * @return true if emulator detected
         */
        static bool is_emulator();

        /**
         * @brief Check if system is rooted/jailbroken
         * @return true if root/jailbreak detected
         */
        static bool is_rooted();

        /**
         * @brief Check for suspicious processes
         * @details Looks for debuggers, disassemblers, hooking tools
         * @return true if suspicious process found
         */
        static bool detect_suspicious_processes();

        /**
         * @brief Check for analysis tools
         * @return true if analysis tools detected
         */
        static bool detect_analysis_tools();

        /**
         * @brief Get environment risk score (0-10, 10 = highest risk)
         */
        static uint32_t get_environment_risk_score();
    };

    //==============================================================================
    // 5. RASP MANAGER (Unified Interface)
    //==============================================================================

    /**
     * @class RASPManager
     * @brief Unified RASP protection manager
     */
    class RASPManager
    {
    private:
        CodeIntegrityMonitor integrity_monitor;
        AntiDebugProtection anti_debug;
        TamperDetector tamper_detector;
        bool is_initialized;
        bool protection_enabled;

    public:
        RASPManager();
        ~RASPManager();

        /**
         * @brief Initialize all RASP protections
         * @param enable_continuous_monitoring Start background monitoring
         * @return true if initialized successfully
         */
        bool initialize(bool enable_continuous_monitoring = true);

        /**
         * @brief Run full security check
         * @return true if all checks passed
         */
        bool run_security_check();

        /**
         * @brief Enable/disable RASP protections
         */
        void enable_protection(bool enable = true);

        /**
         * @brief Check if RASP is protecting the application
         */
        bool is_protected() const { return protection_enabled; }

        /**
         * @brief Get integrity monitor
         */
        CodeIntegrityMonitor &get_integrity_monitor() { return integrity_monitor; }

        /**
         * @brief Get anti-debug protection
         */
        AntiDebugProtection &get_anti_debug() { return anti_debug; }

        /**
         * @brief Get tamper detector
         */
        TamperDetector &get_tamper_detector() { return tamper_detector; }

        /**
         * @brief Get overall security status
         * @return Security score (0-100, 100 = fully protected)
         */
        uint32_t get_security_score();

        /**
         * @brief Response to security violation
         * @param violation_type Type of violation detected
         */
        void handle_security_violation(const char *violation_type);
    };

//==============================================================================
// 6. HELPER FUNCTIONS & MACROS
//==============================================================================

/**
 * @brief Register current function for integrity monitoring
 */
#define RASP_REGISTER_FUNCTION(rasp_mgr, func_name)                                                   \
    do                                                                                                \
    {                                                                                                 \
        extern void *func_name;                                                                       \
        rasp_mgr.get_integrity_monitor().register_section(#func_name, (void *)&func_name, 512, true); \
    } while (0)

/**
 * @brief Quick debugger check (inline)
 */
#define RASP_CHECK_DEBUGGER(rasp_mgr)                                \
    do                                                               \
    {                                                                \
        if (rasp_mgr.get_anti_debug().is_debugger_present())         \
        {                                                            \
            rasp_mgr.handle_security_violation("Debugger Detected"); \
        }                                                            \
    } while (0)

/**
 * @brief Quick integrity check (inline)
 */
#define RASP_CHECK_INTEGRITY(rasp_mgr)                                     \
    do                                                                     \
    {                                                                      \
        if (!rasp_mgr.get_integrity_monitor().verify_all_sections())       \
        {                                                                  \
            rasp_mgr.handle_security_violation("Code Tampering Detected"); \
        }                                                                  \
    } while (0)

    /**
     * @brief Initialize RASP at application start
     */
    bool rasp_initialize_global();

    /**
     * @brief Get global RASP manager instance
     */
    RASPManager &get_global_rasp_manager();

    /**
     * @brief Shutdown RASP protections
     */
    void rasp_shutdown_global();

} // namespace rasp

#endif // RASP_H
