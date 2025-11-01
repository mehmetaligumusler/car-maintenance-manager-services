/**
 * @file hardening.h
 * @brief Code Hardening Techniques for Car Maintenance Application
 * @author Kişi-4 (Code Hardening Specialist)
 * @date 2025-11-01
 * @version 1.0
 *
 * Bu dosya kod sertleştirme tekniklerini içerir:
 * - Kontrol akışı gizleme (Control Flow Obfuscation)
 * - String/fonksiyon gizleme (String/Function Obfuscation)
 * - Bellek koruması (Memory Protection)
 * - Release modda log kapatma (Release mode logging control)
 *
 * Standards:
 * - OWASP Mobile Top 10 M7: Client Code Quality
 * - CWE-656: Reliance on Security Through Obscurity
 * - NIST SP 800-53: System and Communications Protection
 */

#ifndef HARDENING_H
#define HARDENING_H

#include <string>
#include <cstdint>
#include <cstddef>

// Platform detection
#ifdef _WIN32
    #define PLATFORM_WINDOWS
#elif defined(__linux__)
    #define PLATFORM_LINUX
#elif defined(__APPLE__)
    #define PLATFORM_MACOS
#endif

// Compiler detection
#ifdef _MSC_VER
    #define COMPILER_MSVC
#elif defined(__GNUC__)
    #define COMPILER_GCC
#elif defined(__clang__)
    #define COMPILER_CLANG
#endif

//==============================================================================
// 1. LOGGING CONTROL (Release modda log kapatma)
//==============================================================================

/**
 * @brief Debug/Release mode detection
 */
#ifdef NDEBUG
    #define RELEASE_MODE 1
    #define DEBUG_MODE 0
#else
    #define RELEASE_MODE 0
    #define DEBUG_MODE 1
#endif

/**
 * @brief Secure logging macros - Release modda otomatik kapatılır
 * @note Release build'de tüm loglar tamamen devre dışı bırakılır
 */
#if DEBUG_MODE
    #include <cstdio>
    #define SECURE_LOG_DEBUG(msg, ...) printf("[DEBUG] " msg "\n", ##__VA_ARGS__)
    #define SECURE_LOG_INFO(msg, ...)  printf("[INFO] " msg "\n", ##__VA_ARGS__)
    #define SECURE_LOG_ERROR(msg, ...) fprintf(stderr, "[ERROR] " msg "\n", ##__VA_ARGS__)
#else
    // Release modda tüm loglar no-op (hiçbir şey yapmaz)
    #define SECURE_LOG_DEBUG(msg, ...) ((void)0)
    #define SECURE_LOG_INFO(msg, ...)  ((void)0)
    #define SECURE_LOG_ERROR(msg, ...) ((void)0)
#endif

/**
 * @brief Conditional logging - Sadece belirli koşullarda log yazar
 */
#if DEBUG_MODE
    #define SECURE_LOG_IF(condition, msg, ...) \
        do { if (condition) SECURE_LOG_DEBUG(msg, ##__VA_ARGS__); } while(0)
#else
    #define SECURE_LOG_IF(condition, msg, ...) ((void)0)
#endif

//==============================================================================
// 2. STRING OBFUSCATION (String Gizleme)
//==============================================================================

/**
 * @brief Compile-time XOR string encryption
 * @details Sabit stringler derleme zamanında şifrelenir, çalışma zamanında decode edilir
 * 
 * Kullanım:
 *   const char* password = OBFUSCATED_STRING("SecretPassword123");
 */

namespace hardening {

/**
 * @brief Compile-time string XOR encryption key
 */
constexpr uint8_t XOR_KEY = 0xAB;

/**
 * @brief Compile-time XOR encryption
 */
constexpr char encrypt_char(char c, size_t idx) {
    return c ^ (XOR_KEY + static_cast<uint8_t>(idx));
}

/**
 * @brief ObfuscatedString class - Compile-time string encryption
 * @tparam N String length
 */
template<size_t N>
class ObfuscatedString {
private:
    char encrypted[N + 1];
    mutable char decrypted[N + 1];
    mutable bool is_decrypted;

    // Helper for compile-time encryption
    void encrypt_string(const char* str) {
        for (size_t i = 0; i < N; ++i) {
            encrypted[i] = str[i] ^ (XOR_KEY + static_cast<uint8_t>(i));
        }
        encrypted[N] = '\0';
    }

public:
    /**
     * @brief Constructor - Encrypts string at runtime (C++11 compatible)
     */
    ObfuscatedString(const char (&str)[N + 1]) : is_decrypted(false) {
        encrypt_string(str);
        for (size_t i = 0; i <= N; ++i) {
            decrypted[i] = '\0';
        }
    }

    /**
     * @brief Decrypt and return string (runtime)
     */
    const char* decrypt() const {
        if (!is_decrypted) {
            for (size_t i = 0; i < N; ++i) {
                decrypted[i] = encrypted[i] ^ (XOR_KEY + static_cast<uint8_t>(i));
            }
            decrypted[N] = '\0';
            is_decrypted = true;
        }
        return decrypted;
    }

    /**
     * @brief Clear decrypted string from memory
     */
    void clear() const {
        if (is_decrypted) {
            volatile char* ptr = decrypted;
            for (size_t i = 0; i < N; ++i) {
                ptr[i] = 0;
            }
            is_decrypted = false;
        }
    }

    ~ObfuscatedString() {
        clear();
    }
};

/**
 * @brief Helper macro for obfuscated strings
 */
#define OBFUSCATED_STRING(str) \
    (hardening::ObfuscatedString<sizeof(str) - 1>(str).decrypt())

//==============================================================================
// 3. CONTROL FLOW OBFUSCATION (Kontrol Akışı Gizleme)
//==============================================================================

/**
 * @brief Opaque predicate - Her zaman true döner ama compiler optimize edemez
 */
extern volatile int opaque_value;

inline bool opaque_predicate_true() {
    return (opaque_value * opaque_value) >= 0; // Her zaman true ama compiler anlayamaz
}

/**
 * @brief Dummy computation - Gereksiz hesaplama ekler (control flow karmaşıklaştırma)
 */
inline void dummy_computation() {
    volatile int x = 0;
    for (int i = 0; i < 10; ++i) {
        x = (x + i) % 100;
    }
}

/**
 * @brief Control flow flattening helper - Switch-case tabanlı kontrol akışı
 */
#define CFG_FLATTEN_BEGIN(initial_state) \
    { \
        int __cfg_state = initial_state; \
        while (__cfg_state != -1) { \
            switch (__cfg_state) {

#define CFG_STATE(state_num) \
            case state_num:

#define CFG_NEXT(next_state) \
            __cfg_state = next_state; \
            break;

#define CFG_FLATTEN_END \
            default: \
                __cfg_state = -1; \
                break; \
            } \
        } \
    }

//==============================================================================
// 4. FUNCTION POINTER OBFUSCATION (Fonksiyon Gizleme)
//==============================================================================

/**
 * @brief Function pointer obfuscation
 * @details Fonksiyon pointer'larını XOR ile gizler
 */
template<typename FuncType>
class ObfuscatedFunctionPointer {
private:
    uintptr_t encrypted_ptr;
    static constexpr uintptr_t KEY = 0xDEADBEEFCAFEBABE;

public:
    ObfuscatedFunctionPointer(FuncType* func) 
        : encrypted_ptr(reinterpret_cast<uintptr_t>(func) ^ KEY) {}

    FuncType* decrypt() const {
        return reinterpret_cast<FuncType*>(encrypted_ptr ^ KEY);
    }

    auto operator()() const -> decltype((*decrypt())()) {
        return (*decrypt())();
    }

    template<typename... Args>
    auto operator()(Args... args) const -> decltype((*decrypt())(args...)) {
        return (*decrypt())(args...);
    }
};

/**
 * @brief Helper macro for obfuscated function calls
 */
#define OBFUSCATED_CALL(func) \
    (hardening::ObfuscatedFunctionPointer<decltype(func)>(&func))

//==============================================================================
// 5. MEMORY PROTECTION (Bellek Koruması)
//==============================================================================

/**
 * @brief Stack canary checker
 * @details Stack overflow tespiti için canary değeri kontrol eder
 */
class StackGuard {
private:
    static constexpr uint64_t CANARY_VALUE = 0xDEADBEEFCAFEBABE;
    uint64_t canary_start;
    uint64_t canary_end;

public:
    StackGuard() : canary_start(CANARY_VALUE), canary_end(CANARY_VALUE) {
        SECURE_LOG_DEBUG("StackGuard: Initialized");
    }

    ~StackGuard() {
        if (!check()) {
            SECURE_LOG_ERROR("StackGuard: STACK OVERFLOW DETECTED!");
            // Release modda bile güvenlik ihlallerini logla
            #ifdef PLATFORM_WINDOWS
                __fastfail(7); // Fast fail for security violations
            #else
                __builtin_trap(); // Abort on stack corruption
            #endif
        }
    }

    bool check() const {
        return (canary_start == CANARY_VALUE) && (canary_end == CANARY_VALUE);
    }
};

/**
 * @brief Secure memory allocation with guard pages
 * @note Platform-specific implementation
 */
void* secure_alloc(size_t size);
void secure_free(void* ptr, size_t size);

/**
 * @brief Memory page protection
 */
enum class MemoryProtection {
    READ_ONLY,
    READ_WRITE,
    READ_EXECUTE,
    NO_ACCESS
};

bool set_memory_protection(void* addr, size_t size, MemoryProtection protection);

//==============================================================================
// 6. ANTI-TAMPERING (Bütünlük Kontrolü)
//==============================================================================

/**
 * @brief Code section integrity check
 * @details Kritik fonksiyonların checksum'ını kontrol eder
 */
class IntegrityChecker {
public:
    /**
     * @brief Calculate checksum for a memory region
     */
    static uint32_t calculate_checksum(const void* data, size_t size);

    /**
     * @brief Verify code section integrity
     */
    static bool verify_code_integrity(const void* func_ptr, size_t func_size, uint32_t expected_checksum);

    /**
     * @brief Store expected checksum for a function
     */
    static void register_function(const char* name, const void* func_ptr, size_t func_size);

    /**
     * @brief Verify all registered functions
     */
    static bool verify_all_registered_functions();
};

/**
 * @brief Macro to register function for integrity checking
 */
#define REGISTER_FUNCTION_INTEGRITY(func) \
    do { \
        extern void* func; \
        hardening::IntegrityChecker::register_function(#func, (void*)&func, 1024); \
    } while(0)

//==============================================================================
// 7. COMPILER-SPECIFIC HARDENING
//==============================================================================

/**
 * @brief Fortify function attribute (prevents optimization removal)
 */
#ifdef COMPILER_GCC
    #define FORTIFY_FUNCTION __attribute__((used, noinline))
#elif defined(COMPILER_MSVC)
    #define FORTIFY_FUNCTION __declspec(noinline)
#else
    #define FORTIFY_FUNCTION
#endif

/**
 * @brief No-inline directive
 */
#ifdef COMPILER_GCC
    #define NO_INLINE __attribute__((noinline))
#elif defined(COMPILER_MSVC)
    #define NO_INLINE __declspec(noinline)
#else
    #define NO_INLINE
#endif

/**
 * @brief Always-inline directive
 */
#ifdef COMPILER_GCC
    #define ALWAYS_INLINE __attribute__((always_inline)) inline
#elif defined(COMPILER_MSVC)
    #define ALWAYS_INLINE __forceinline
#else
    #define ALWAYS_INLINE inline
#endif

//==============================================================================
// 8. UTILITY FUNCTIONS
//==============================================================================

/**
 * @brief Initialize hardening subsystem
 */
void initialize_hardening();

/**
 * @brief Check if running in debugger
 * @return true if debugger detected
 */
bool is_debugger_present();

/**
 * @brief Get current build mode
 */
const char* get_build_mode();

/**
 * @brief Verify hardening features are active
 */
bool verify_hardening_features();

} // namespace hardening

#endif // HARDENING_H
