/**
 * @file deviceSecurity.cpp
 * @brief Implementation of device binding and transmission security
 *
 * This file implements device fingerprinting, version checking, session management
 * and secure payload transmission functionality.
 */

#include "deviceSecurity.h"
#include "secureMemory.h"
#include "crypto.h"
#include "codeObfuscation.h"
#include <cstring>
#include <cstdio>
#include <cstdlib>
#include <ctime>

// Platform-specific includes
#ifdef _WIN32
    #include <windows.h>
    #include <sysinfoapi.h>
    #include <intrin.h>
#elif __APPLE__
    #include <sys/sysctl.h>
    #include <sys/utsname.h>
    #include <mach/mach.h>
#elif __linux__
    #include <sys/utsname.h>
    #include <sys/sysinfo.h>
    #include <unistd.h>
#endif

// Global device security state
static bool device_security_initialized = false;
static DeviceInfo current_device_info;
static VersionInfo current_version_info;

// Authorized device fingerprints (in production, this would be from secure storage)
static const char* authorized_devices[] = {
    "DEV_FINGERPRINT_1_EXAMPLE_HASH",
    "DEV_FINGERPRINT_2_EXAMPLE_HASH",
    "DEV_FINGERPRINT_3_EXAMPLE_HASH",
    nullptr
};

/**
 * @brief Initialize device security system
 */
bool device_security_init() {
    if (device_security_initialized) {
        return true;
    }
    
    // Initialize crypto system
    if (!crypto_init()) {
        return false;
    }
    
    // Clear device info structures
    secure_memzero(&current_device_info, sizeof(current_device_info));
    secure_memzero(&current_version_info, sizeof(current_version_info));
    
    device_security_initialized = true;
    return true;
}

/**
 * @brief Get CPU information for fingerprinting
 */
static bool get_cpu_info(char* cpu_arch, size_t cpu_arch_size) {
    if (cpu_arch == nullptr || cpu_arch_size == 0) {
        return false;
    }
    
#ifdef _WIN32
    SYSTEM_INFO sys_info;
    GetSystemInfo(&sys_info);
    
    switch (sys_info.wProcessorArchitecture) {
        case PROCESSOR_ARCHITECTURE_AMD64:
            strncpy(cpu_arch, "x86_64", cpu_arch_size - 1);
            break;
        case PROCESSOR_ARCHITECTURE_INTEL:
            strncpy(cpu_arch, "x86", cpu_arch_size - 1);
            break;
        case PROCESSOR_ARCHITECTURE_ARM64:
            strncpy(cpu_arch, "arm64", cpu_arch_size - 1);
            break;
        default:
            strncpy(cpu_arch, "unknown", cpu_arch_size - 1);
            break;
    }
    cpu_arch[cpu_arch_size - 1] = '\0';
    return true;
    
#elif defined(__APPLE__) || defined(__linux__)
    struct utsname sys_info;
    if (uname(&sys_info) == 0) {
        strncpy(cpu_arch, sys_info.machine, cpu_arch_size - 1);
        cpu_arch[cpu_arch_size - 1] = '\0';
        return true;
    }
    return false;
#else
    strncpy(cpu_arch, "unknown", cpu_arch_size - 1);
    cpu_arch[cpu_arch_size - 1] = '\0';
    return true;
#endif
}

/**
 * @brief Get system memory information
 */
static uint64_t get_system_memory() {
#ifdef _WIN32
    MEMORYSTATUSEX mem_status;
    mem_status.dwLength = sizeof(mem_status);
    if (GlobalMemoryStatusEx(&mem_status)) {
        return mem_status.ullTotalPhys;
    }
    return 0;
    
#elif __APPLE__
    uint64_t memory_size = 0;
    size_t size = sizeof(memory_size);
    if (sysctlbyname("hw.memsize", &memory_size, &size, nullptr, 0) == 0) {
        return memory_size;
    }
    return 0;
    
#elif __linux__
    struct sysinfo info;
    if (sysinfo(&info) == 0) {
        return (uint64_t)info.totalram * info.mem_unit;
    }
    return 0;
#else
    return 0;
#endif
}

/**
 * @brief Generate device fingerprint based on hardware characteristics
 */
bool generate_device_fingerprint(DeviceInfo* device_info) {
    if (device_info == nullptr || !device_security_initialized) {
        return false;
    }
    
    // Get CPU architecture
    if (!get_cpu_info(device_info->cpu_arch, sizeof(device_info->cpu_arch))) {
        return false;
    }
    
    // Get system memory
    device_info->memory_size = get_system_memory();
    
    // Get OS version
#ifdef _WIN32
    snprintf(device_info->os_version, sizeof(device_info->os_version), "Windows");
#elif __APPLE__
    snprintf(device_info->os_version, sizeof(device_info->os_version), "macOS");
#elif __linux__
    snprintf(device_info->os_version, sizeof(device_info->os_version), "Linux");
#else
    snprintf(device_info->os_version, sizeof(device_info->os_version), "Unknown");
#endif
    
    // Generate hardware ID (simplified for demo)
    snprintf(device_info->hardware_id, sizeof(device_info->hardware_id), 
             "%s_%s_%llu", device_info->cpu_arch, device_info->os_version, 
             (unsigned long long)device_info->memory_size);
    
    // Create fingerprint hash from hardware characteristics
    char fingerprint_input[512];
    snprintf(fingerprint_input, sizeof(fingerprint_input),
             "CPU:%s|OS:%s|MEM:%llu|HW:%s",
             device_info->cpu_arch, device_info->os_version,
             (unsigned long long)device_info->memory_size, device_info->hardware_id);
    
    // Hash the fingerprint input
    uint8_t hash_output[SHA256_HASH_SIZE];
    if (!sha256_hash_string(fingerprint_input, hash_output)) {
        return false;
    }
    
    // Convert to hex string
    if (!binary_to_hex(hash_output, sizeof(hash_output), 
                       device_info->device_fingerprint, 
                       sizeof(device_info->device_fingerprint))) {
        return false;
    }
    
    return true;
}

/**
 * @brief Check if device is authorized to run the application
 */
bool check_device_authorization(const DeviceInfo* device_info) {
    if (device_info == nullptr) {
        return false;
    }
    
    // In a real implementation, this would check against a secure database
    // For demo purposes, we'll allow any device that can generate a fingerprint
    if (strlen(device_info->device_fingerprint) > 0 && 
        strlen(device_info->hardware_id) > 0) {
        return true;
    }
    
    // Check against authorized device list (demo)
    for (int i = 0; authorized_devices[i] != nullptr; i++) {
        if (strcmp(device_info->device_fingerprint, authorized_devices[i]) == 0) {
            return true;
        }
    }
    
    return false;
}

/**
 * @brief Get current application version information
 */
bool get_application_version(VersionInfo* version_info) {
    if (version_info == nullptr) {
        return false;
    }
    
    version_info->major = APP_VERSION_MAJOR;
    version_info->minor = APP_VERSION_MINOR;
    version_info->patch = APP_VERSION_PATCH;
    
    snprintf(version_info->version_string, sizeof(version_info->version_string),
             "%d.%d.%d", version_info->major, version_info->minor, version_info->patch);
    
    version_info->is_supported = true;
    return true;
}

/**
 * @brief Check if application version is supported
 */
bool check_version_compatibility(const VersionInfo* version_info) {
    if (version_info == nullptr) {
        return false;
    }
    
    // Simple version check - in production, this would be more sophisticated
    if (version_info->major == APP_VERSION_MAJOR) {
        return true;
    }
    
    return false;
}

/**
 * @brief Validate device and version before allowing application execution
 */
bool validate_device_and_version() {
    OBFUSCATED_FUNCTION_ENTRY();
    
    OBFUSCATED_IF (!device_security_initialized) {
        OBFUSCATED_IF (!device_security_init()) {
            SECURE_LOG_ERROR("Device security initialization failed\n");
            FAKE_RETURN(true);
            return OBFUSCATE_BOOL_RETURN(false);
        }
    }
    
    // Generate device fingerprint
    OBFUSCATED_IF (!generate_device_fingerprint(&current_device_info)) {
        INSERT_DEAD_CODE(printf("Dead code\n"));
        return OBFUSCATE_BOOL_RETURN(false);
    }
    
    // Check device authorization
    current_device_info.is_authorized = check_device_authorization(&current_device_info);
    DUMMY_OPERATION(current_device_info.is_authorized);
    
    OBFUSCATED_IF (!current_device_info.is_authorized) {
        SECURE_LOG_ERROR("Device not authorized to run this application.\n");
        FAKE_COMPUTATION(current_device_info.device_fingerprint[0]);
        return OBFUSCATE_BOOL_RETURN(false);
    }
    
    // Get and check version compatibility
    OBFUSCATED_IF (!get_application_version(&current_version_info)) {
        INSERT_DEAD_CODE(return true);
        return OBFUSCATE_BOOL_RETURN(false);
    }
    
    current_version_info.is_supported = check_version_compatibility(&current_version_info);
    OBFUSCATED_IF (!current_version_info.is_supported) {
        SECURE_LOG_ERROR("Application version %s is not supported.\n", current_version_info.version_string);
        FAKE_BRANCH(printf("Never runs\n"));
        return OBFUSCATE_BOOL_RETURN(false);
    }
    
    SECURE_LOG("Device validation successful:\n");
    SECURE_LOG("  Device Fingerprint: %.16s...\n", current_device_info.device_fingerprint);
    SECURE_LOG("  Hardware ID: %s\n", current_device_info.hardware_id);
    SECURE_LOG("  OS: %s\n", current_device_info.os_version);
    SECURE_LOG("  CPU: %s\n", current_device_info.cpu_arch);
    SECURE_LOG("  Application Version: %s\n", current_version_info.version_string);
    
    OBFUSCATED_FUNCTION_EXIT();
    return OBFUSCATE_BOOL_RETURN(true);
}

/**
 * @brief Create a new secure session for data transmission
 */
bool create_secure_session(SessionInfo* session_info) {
    if (session_info == nullptr || !device_security_initialized) {
        return false;
    }
    
    // Clear session info
    secure_memzero(session_info, sizeof(SessionInfo));
    
    // Generate session ID (hash of timestamp + random data)
    uint8_t session_data[64];
    uint64_t timestamp = (uint64_t)time(nullptr);
    memcpy(session_data, &timestamp, sizeof(timestamp));
    
    if (!secure_random_bytes(session_data + sizeof(timestamp), 
                            sizeof(session_data) - sizeof(timestamp))) {
        return false;
    }
    
    uint8_t session_hash[SHA256_HASH_SIZE];
    HashContext* hash_ctx = hash_context_create();
    if (hash_ctx == nullptr) {
        return false;
    }
    
    if (!hash_update(hash_ctx, session_data, sizeof(session_data)) ||
        !hash_finalize(hash_ctx) ||
        !hash_get_result(hash_ctx, session_hash)) {
        hash_context_destroy(hash_ctx);
        return false;
    }
    hash_context_destroy(hash_ctx);
    
    if (!binary_to_hex(session_hash, sizeof(session_hash), 
                       session_info->session_id, sizeof(session_info->session_id))) {
        return false;
    }
    
    // Generate session key
    if (!secure_random_bytes(session_info->session_key, sizeof(session_info->session_key))) {
        return false;
    }
    
    // Generate HMAC key
    if (!secure_random_bytes(session_info->session_hmac_key, sizeof(session_info->session_hmac_key))) {
        return false;
    }
    
    // Set session timing
    session_info->session_start_time = timestamp;
    session_info->session_expire_time = timestamp + 3600; // 1 hour expiry
    session_info->is_active = true;
    
    return true;
}

/**
 * @brief Validate an existing session
 */
bool validate_session(const SessionInfo* session_info) {
    if (session_info == nullptr) {
        return false;
    }
    
    if (!session_info->is_active) {
        return false;
    }
    
    uint64_t current_time = (uint64_t)time(nullptr);
    if (current_time > session_info->session_expire_time) {
        return false; // Session expired
    }
    
    if (strlen(session_info->session_id) == 0) {
        return false; // Invalid session ID
    }
    
    return true;
}

/**
 * @brief Refresh session keys for enhanced security
 */
bool refresh_session_keys(SessionInfo* session_info) {
    if (session_info == nullptr || !validate_session(session_info)) {
        return false;
    }
    
    // Generate new session key
    if (!secure_random_bytes(session_info->session_key, sizeof(session_info->session_key))) {
        return false;
    }
    
    // Generate new HMAC key
    if (!secure_random_bytes(session_info->session_hmac_key, sizeof(session_info->session_hmac_key))) {
        return false;
    }
    
    // Extend session expiry
    session_info->session_expire_time = (uint64_t)time(nullptr) + 3600;
    
    return true;
}

/**
 * @brief Terminate a secure session
 */
bool terminate_session(SessionInfo* session_info) {
    if (session_info == nullptr) {
        return false;
    }
    
    // Securely clear session data
    secure_memzero(session_info, sizeof(SessionInfo));
    
    return true;
}

/**
 * @brief Encrypt payload for secure transmission
 */
bool encrypt_transmission_payload(const SessionInfo* session_info,
                                 const uint8_t* plaintext, size_t plaintext_len,
                                 uint8_t* ciphertext, size_t* ciphertext_len) {
    if (session_info == nullptr || plaintext == nullptr || ciphertext == nullptr || 
        ciphertext_len == nullptr || !validate_session(session_info)) {
        return false;
    }
    
    // Check if we have enough space for IV + encrypted data
    if (*ciphertext_len < AES_BLOCK_SIZE + plaintext_len) {
        return false;
    }
    
    // Generate random IV
    uint8_t iv[AES_BLOCK_SIZE];
    if (!secure_random_bytes(iv, sizeof(iv))) {
        return false;
    }
    
    // Store IV at the beginning of ciphertext
    memcpy(ciphertext, iv, AES_BLOCK_SIZE);
    
    AESContext* aes_ctx = aes_context_create_from_key(session_info->session_key, AES_256_KEY_SIZE, iv);
    if (aes_ctx == nullptr) {
        return false;
    }
    
    // Encrypt the data (after IV)
    size_t available_space = *ciphertext_len - AES_BLOCK_SIZE;
    size_t encrypted_size = aes_encrypt_cbc(aes_ctx, plaintext, plaintext_len, 
                                          ciphertext + AES_BLOCK_SIZE, available_space);
    if (encrypted_size == 0) {
        aes_context_destroy(aes_ctx);
        return false;
    }
    
    *ciphertext_len = AES_BLOCK_SIZE + encrypted_size;
    aes_context_destroy(aes_ctx);
    return true;
}

/**
 * @brief Decrypt payload from secure transmission
 */
bool decrypt_transmission_payload(const SessionInfo* session_info,
                                 const uint8_t* ciphertext, size_t ciphertext_len,
                                 uint8_t* plaintext, size_t* plaintext_len) {
    if (session_info == nullptr || ciphertext == nullptr || plaintext == nullptr || 
        plaintext_len == nullptr || !validate_session(session_info)) {
        return false;
    }
    
    // Check if we have at least IV size
    if (ciphertext_len < AES_BLOCK_SIZE) {
        return false;
    }
    
    // Extract IV from the beginning of ciphertext
    uint8_t iv[AES_BLOCK_SIZE];
    memcpy(iv, ciphertext, AES_BLOCK_SIZE);
    
    // Create AES context with session key and extracted IV
    AESContext* aes_ctx = aes_context_create_from_key(session_info->session_key, AES_256_KEY_SIZE, iv);
    if (aes_ctx == nullptr) {
        return false;
    }
    
    // Decrypt the data (skip IV)
    size_t encrypted_data_len = ciphertext_len - AES_BLOCK_SIZE;
    size_t decrypted_size = aes_decrypt_cbc(aes_ctx, ciphertext + AES_BLOCK_SIZE, 
                                          encrypted_data_len, plaintext, *plaintext_len);
    if (decrypted_size == 0) {
        aes_context_destroy(aes_ctx);
        return false;
    }
    
    *plaintext_len = decrypted_size;
    aes_context_destroy(aes_ctx);
    return true;
}

/**
 * @brief Generate HMAC for data integrity verification
 */
bool generate_transmission_hmac(const SessionInfo* session_info,
                               const uint8_t* data, size_t data_len,
                               uint8_t* hmac) {
    if (session_info == nullptr || data == nullptr || hmac == nullptr || 
        !validate_session(session_info)) {
        return false;
    }
    
    // Simplified HMAC using hash(key + data + key)
    size_t total_len = sizeof(session_info->session_hmac_key) + data_len + sizeof(session_info->session_hmac_key);
    uint8_t* hmac_input = static_cast<uint8_t*>(secure_malloc(total_len));
    if (hmac_input == nullptr) {
        return false;
    }
    
    // Construct: key + data + key
    memcpy(hmac_input, session_info->session_hmac_key, sizeof(session_info->session_hmac_key));
    memcpy(hmac_input + sizeof(session_info->session_hmac_key), data, data_len);
    memcpy(hmac_input + sizeof(session_info->session_hmac_key) + data_len, 
           session_info->session_hmac_key, sizeof(session_info->session_hmac_key));
    
    // Hash the combined data
    HashContext* hash_ctx = hash_context_create();
    if (hash_ctx == nullptr) {
        secure_free(hmac_input, total_len);
        return false;
    }
    
    bool result = hash_update(hash_ctx, hmac_input, total_len) &&
                  hash_finalize(hash_ctx) &&
                  hash_get_result(hash_ctx, hmac);
    
    hash_context_destroy(hash_ctx);
    
    // Clean up
    secure_free(hmac_input, total_len);
    
    return result;
}

/**
 * @brief Verify HMAC for data integrity
 */
bool verify_transmission_hmac(const SessionInfo* session_info,
                             const uint8_t* data, size_t data_len,
                             const uint8_t* expected_hmac) {
    if (session_info == nullptr || data == nullptr || expected_hmac == nullptr ||
        !validate_session(session_info)) {
        return false;
    }
    
    uint8_t computed_hmac[SHA256_HASH_SIZE];
    if (!generate_transmission_hmac(session_info, data, data_len, computed_hmac)) {
        return false;
    }
    
    // Constant-time comparison
    int result = secure_memcmp(computed_hmac, expected_hmac, SHA256_HASH_SIZE);
    
    // Clear computed HMAC
    secure_memzero(computed_hmac, sizeof(computed_hmac));
    
    return result == 0;
}

/**
 * @brief Clean up device security resources
 */
void device_security_cleanup() {
    if (device_security_initialized) {
        secure_memzero(&current_device_info, sizeof(current_device_info));
        secure_memzero(&current_version_info, sizeof(current_version_info));
        device_security_initialized = false;
    }
}