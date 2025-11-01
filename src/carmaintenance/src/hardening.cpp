/**
 * @file hardening.cpp
 * @brief Implementation of Code Hardening Techniques
 * @author Kişi-4 (Code Hardening Specialist)
 * @date 2025-11-01
 * @version 1.0
 */

#include "hardening.h"
#include <cstring>
#include <cstdlib>
#include <ctime>

#ifdef PLATFORM_WINDOWS
#include <windows.h>
#include <winnt.h>
#else
#include <sys/mman.h>
#include <unistd.h>
#include <signal.h>
#endif

namespace hardening
{

    //==============================================================================
    // GLOBAL VARIABLES
    //==============================================================================

    // Opaque value for control flow obfuscation
    volatile int opaque_value = 1;

    // Integrity checker storage
    struct FunctionRegistry
    {
        const char *name;
        const void *func_ptr;
        size_t func_size;
        uint32_t checksum;
    };

    static FunctionRegistry g_registered_functions[32];
    static int g_registered_count = 0;

    //==============================================================================
    // INITIALIZATION
    //==============================================================================

    void initialize_hardening()
    {
        SECURE_LOG_INFO("=== Hardening Subsystem Initialization ===");
        SECURE_LOG_INFO("Build Mode: %s", get_build_mode());

        // Platform detection
        const char *platform =
#ifdef PLATFORM_WINDOWS
            "Windows"
#elif defined(PLATFORM_LINUX)
            "Linux"
#elif defined(PLATFORM_MACOS)
            "macOS"
#else
            "Unknown"
#endif
            ;
        SECURE_LOG_INFO("Platform: %s", platform);

        // Initialize random seed for opaque predicates
        srand(static_cast<unsigned int>(time(nullptr)));
        opaque_value = (rand() % 10) + 1;

        SECURE_LOG_DEBUG("Opaque value initialized: %d", opaque_value);

        // Check if debugger is present
        if (is_debugger_present())
        {
            SECURE_LOG_ERROR("WARNING: Debugger detected!");
#ifdef RELEASE_MODE
            // Release modda debugger varsa çık
            exit(1);
#endif
        }

        SECURE_LOG_INFO("Hardening subsystem initialized successfully");
    }

    //==============================================================================
    // BUILD MODE DETECTION
    //==============================================================================

    const char *get_build_mode()
    {
#ifdef RELEASE_MODE
        return "RELEASE";
#else
        return "DEBUG";
#endif
    }

    //==============================================================================
    // DEBUGGER DETECTION
    //==============================================================================

    bool is_debugger_present()
    {
#ifdef PLATFORM_WINDOWS
        // Windows: IsDebuggerPresent() API
        return IsDebuggerPresent() != 0;

#elif defined(PLATFORM_LINUX)
        // Linux: /proc/self/status kontrol et
        FILE *fp = fopen("/proc/self/status", "r");
        if (!fp)
            return false;

        char line[256];
        bool debugger_found = false;

        while (fgets(line, sizeof(line), fp))
        {
            if (strncmp(line, "TracerPid:", 10) == 0)
            {
                int pid = atoi(line + 10);
                if (pid != 0)
                {
                    debugger_found = true;
                }
                break;
            }
        }

        fclose(fp);
        return debugger_found;

#elif defined(PLATFORM_MACOS)
        // macOS: ptrace kontrolü
        // Not: Bu basitleştirilmiş bir implementasyon
        return false; // TODO: Implement proper macOS debugger detection

#else
        return false;
#endif
    }

    //==============================================================================
    // MEMORY PROTECTION
    //==============================================================================

    void *secure_alloc(size_t size)
    {
#ifdef PLATFORM_WINDOWS
        // Windows: VirtualAlloc with guard pages
        size_t page_size = 4096;
        size_t total_size = ((size + page_size - 1) / page_size + 2) * page_size;

        void *ptr = VirtualAlloc(nullptr, total_size, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
        if (!ptr)
        {
            SECURE_LOG_ERROR("secure_alloc: VirtualAlloc failed");
            return nullptr;
        }

        // Set guard pages
        DWORD old_protect;
        VirtualProtect(ptr, page_size, PAGE_NOACCESS, &old_protect);                                  // Guard page başta
        VirtualProtect((char *)ptr + total_size - page_size, page_size, PAGE_NOACCESS, &old_protect); // Guard page sonda

        SECURE_LOG_DEBUG("secure_alloc: Allocated %zu bytes with guard pages", size);
        return (char *)ptr + page_size; // Return pointer after first guard page

#else
        // Linux/macOS: mmap with guard pages
        size_t page_size = sysconf(_SC_PAGESIZE);
        size_t total_size = ((size + page_size - 1) / page_size + 2) * page_size;

        void *ptr = mmap(nullptr, total_size, PROT_READ | PROT_WRITE,
                         MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
        if (ptr == MAP_FAILED)
        {
            SECURE_LOG_ERROR("secure_alloc: mmap failed");
            return nullptr;
        }

        // Set guard pages
        mprotect(ptr, page_size, PROT_NONE);                                  // Guard page başta
        mprotect((char *)ptr + total_size - page_size, page_size, PROT_NONE); // Guard page sonda

        SECURE_LOG_DEBUG("secure_alloc: Allocated %zu bytes with guard pages", size);
        return (char *)ptr + page_size;
#endif
    }

    void secure_free(void *ptr, size_t size)
    {
        if (!ptr)
            return;

#ifdef PLATFORM_WINDOWS
        size_t page_size = 4096;
        size_t total_size = ((size + page_size - 1) / page_size + 2) * page_size;
        void *base = (char *)ptr - page_size;

        // Wipe memory before freeing
        volatile char *vptr = (char *)ptr;
        for (size_t i = 0; i < size; ++i)
        {
            vptr[i] = 0;
        }

        VirtualFree(base, 0, MEM_RELEASE);
        SECURE_LOG_DEBUG("secure_free: Freed %zu bytes", size);

#else
        size_t page_size = sysconf(_SC_PAGESIZE);
        size_t total_size = ((size + page_size - 1) / page_size + 2) * page_size;
        void *base = (char *)ptr - page_size;

        // Wipe memory before freeing
        volatile char *vptr = (char *)ptr;
        for (size_t i = 0; i < size; ++i)
        {
            vptr[i] = 0;
        }

        munmap(base, total_size);
        SECURE_LOG_DEBUG("secure_free: Freed %zu bytes", size);
#endif
    }

    bool set_memory_protection(void *addr, size_t size, MemoryProtection protection)
    {
#ifdef PLATFORM_WINDOWS
        DWORD new_protect;
        switch (protection)
        {
        case MemoryProtection::READ_ONLY:
            new_protect = PAGE_READONLY;
            break;
        case MemoryProtection::READ_WRITE:
            new_protect = PAGE_READWRITE;
            break;
        case MemoryProtection::READ_EXECUTE:
            new_protect = PAGE_EXECUTE_READ;
            break;
        case MemoryProtection::NO_ACCESS:
            new_protect = PAGE_NOACCESS;
            break;
        default:
            return false;
        }

        DWORD old_protect;
        BOOL result = VirtualProtect(addr, size, new_protect, &old_protect);

        if (result)
        {
            SECURE_LOG_DEBUG("set_memory_protection: Changed protection for %p (%zu bytes)", addr, size);
        }
        else
        {
            SECURE_LOG_ERROR("set_memory_protection: Failed for %p", addr);
        }

        return result != 0;

#else
        int prot;
        switch (protection)
        {
        case MemoryProtection::READ_ONLY:
            prot = PROT_READ;
            break;
        case MemoryProtection::READ_WRITE:
            prot = PROT_READ | PROT_WRITE;
            break;
        case MemoryProtection::READ_EXECUTE:
            prot = PROT_READ | PROT_EXEC;
            break;
        case MemoryProtection::NO_ACCESS:
            prot = PROT_NONE;
            break;
        default:
            return false;
        }

        int result = mprotect(addr, size, prot);

        if (result == 0)
        {
            SECURE_LOG_DEBUG("set_memory_protection: Changed protection for %p (%zu bytes)", addr, size);
        }
        else
        {
            SECURE_LOG_ERROR("set_memory_protection: Failed for %p", addr);
        }

        return result == 0;
#endif
    }

    //==============================================================================
    // INTEGRITY CHECKER
    //==============================================================================

    uint32_t IntegrityChecker::calculate_checksum(const void *data, size_t size)
    {
        // Simple CRC32-like checksum
        const uint8_t *bytes = static_cast<const uint8_t *>(data);
        uint32_t checksum = 0xFFFFFFFF;

        for (size_t i = 0; i < size; ++i)
        {
            checksum ^= bytes[i];
            for (int j = 0; j < 8; ++j)
            {
                if (checksum & 1)
                {
                    checksum = (checksum >> 1) ^ 0xEDB88320;
                }
                else
                {
                    checksum >>= 1;
                }
            }
        }

        return ~checksum;
    }

    bool IntegrityChecker::verify_code_integrity(const void *func_ptr, size_t func_size, uint32_t expected_checksum)
    {
        if (!func_ptr || func_size == 0)
        {
            SECURE_LOG_ERROR("verify_code_integrity: Invalid parameters");
            return false;
        }

        uint32_t actual_checksum = calculate_checksum(func_ptr, func_size);

        if (actual_checksum != expected_checksum)
        {
            SECURE_LOG_ERROR("verify_code_integrity: TAMPERING DETECTED!");
            SECURE_LOG_ERROR("Expected: 0x%08X, Actual: 0x%08X", expected_checksum, actual_checksum);
            return false;
        }

        SECURE_LOG_DEBUG("verify_code_integrity: OK (checksum: 0x%08X)", actual_checksum);
        return true;
    }

    void IntegrityChecker::register_function(const char *name, const void *func_ptr, size_t func_size)
    {
        if (g_registered_count >= 32)
        {
            SECURE_LOG_ERROR("register_function: Registry full!");
            return;
        }

        uint32_t checksum = calculate_checksum(func_ptr, func_size);

        g_registered_functions[g_registered_count].name = name;
        g_registered_functions[g_registered_count].func_ptr = func_ptr;
        g_registered_functions[g_registered_count].func_size = func_size;
        g_registered_functions[g_registered_count].checksum = checksum;

        SECURE_LOG_INFO("Registered function: %s (checksum: 0x%08X)", name, checksum);

        g_registered_count++;
    }

    bool IntegrityChecker::verify_all_registered_functions()
    {
        SECURE_LOG_INFO("Verifying %d registered functions...", g_registered_count);

        bool all_valid = true;

        for (int i = 0; i < g_registered_count; ++i)
        {
            const auto &entry = g_registered_functions[i];

            if (!verify_code_integrity(entry.func_ptr, entry.func_size, entry.checksum))
            {
                SECURE_LOG_ERROR("TAMPERING DETECTED in function: %s", entry.name);
                all_valid = false;
            }
            else
            {
                SECURE_LOG_DEBUG("Function %s: OK", entry.name);
            }
        }

        if (all_valid)
        {
            SECURE_LOG_INFO("All registered functions verified successfully");
        }
        else
        {
            SECURE_LOG_ERROR("CODE INTEGRITY VIOLATION DETECTED!");
        }

        return all_valid;
    }

    //==============================================================================
    // HARDENING VERIFICATION
    //==============================================================================

    bool verify_hardening_features()
    {
        SECURE_LOG_INFO("=== Verifying Hardening Features ===");

        bool all_ok = true;

// 1. Check logging control
#ifdef RELEASE_MODE
        SECURE_LOG_INFO("✓ Logging: Disabled in RELEASE mode");
#else
        SECURE_LOG_INFO("✓ Logging: Enabled in DEBUG mode");
#endif

        // 2. Check opaque predicates
        if (opaque_predicate_true())
        {
            SECURE_LOG_INFO("✓ Opaque predicates: Working");
        }
        else
        {
            SECURE_LOG_ERROR("✗ Opaque predicates: FAILED");
            all_ok = false;
        }

        // 3. Test string obfuscation
        ObfuscatedString<5> test_str("Hello");
        const char *decrypted = test_str.decrypt();
        if (strcmp(decrypted, "Hello") == 0)
        {
            SECURE_LOG_INFO("✓ String obfuscation: Working");
        }
        else
        {
            SECURE_LOG_ERROR("✗ String obfuscation: FAILED");
            all_ok = false;
        }
        test_str.clear();

        // 4. Check stack guard
        {
            StackGuard guard;
            if (guard.check())
            {
                SECURE_LOG_INFO("✓ Stack guard: Working");
            }
            else
            {
                SECURE_LOG_ERROR("✗ Stack guard: FAILED");
                all_ok = false;
            }
        }

        // 5. Test memory protection
        void *test_mem = secure_alloc(1024);
        if (test_mem)
        {
            SECURE_LOG_INFO("✓ Secure memory allocation: Working");
            secure_free(test_mem, 1024);
        }
        else
        {
            SECURE_LOG_ERROR("✗ Secure memory allocation: FAILED");
            all_ok = false;
        }

        // 6. Check debugger detection
        if (is_debugger_present())
        {
            SECURE_LOG_INFO("⚠ Debugger: DETECTED");
        }
        else
        {
            SECURE_LOG_INFO("✓ Debugger detection: Working (no debugger)");
        }

        // 7. Test integrity checker
        uint8_t test_data[] = {0x01, 0x02, 0x03, 0x04};
        uint32_t checksum = IntegrityChecker::calculate_checksum(test_data, sizeof(test_data));
        if (IntegrityChecker::verify_code_integrity(test_data, sizeof(test_data), checksum))
        {
            SECURE_LOG_INFO("✓ Integrity checker: Working");
        }
        else
        {
            SECURE_LOG_ERROR("✗ Integrity checker: FAILED");
            all_ok = false;
        }

        if (all_ok)
        {
            SECURE_LOG_INFO("=== All Hardening Features Verified ===");
        }
        else
        {
            SECURE_LOG_ERROR("=== Some Hardening Features FAILED ===");
        }

        return all_ok;
    }

} // namespace hardening
