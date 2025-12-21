/**
 * @file secureMemory.h
 * @brief Secure memory operations for runtime data protection
 *
 * This file provides functions for secure memory handling, including
 * secure memory allocation, deallocation, and data sanitization to
 * prevent sensitive data from being recoverable after use.
 */

#ifndef SECURE_MEMORY_H
#define SECURE_MEMORY_H

#include "commonTypes.h"
#include <cstddef>
#include <cstring>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Securely zeros out memory content to prevent data recovery
 * @param ptr Pointer to memory block to clear
 * @param size Size of memory block in bytes
 * @return True if successful, false on error
 * 
 * This function uses volatile pointers and compiler barriers to ensure
 * the memory clearing operation is not optimized away by the compiler.
 */
bool secure_memzero(void* ptr, size_t size);

/**
 * @brief Securely allocates memory and initializes it to zero
 * @param size Size of memory to allocate in bytes
 * @return Pointer to allocated memory, or NULL on failure
 * 
 * Allocated memory is automatically zeroed and should be freed using
 * secure_free() to ensure secure cleanup.
 */
void* secure_malloc(size_t size);

/**
 * @brief Securely frees memory by zeroing it first
 * @param ptr Pointer to memory to free
 * @param size Size of memory block in bytes
 * 
 * This function first securely zeros the memory content before
 * calling the standard free() function.
 */
void secure_free(void* ptr, size_t size);

/**
 * @brief Securely copies memory with source zeroing
 * @param dest Destination buffer
 * @param src Source buffer (will be zeroed after copy)
 * @param size Number of bytes to copy
 * @return True if successful, false on error
 * 
 * Copies data from source to destination and then securely
 * zeros the source buffer to prevent data leakage.
 */
bool secure_memcpy_and_zero(void* dest, void* src, size_t size);

/**
 * @brief Securely compares two memory regions in constant time
 * @param a First memory region
 * @param b Second memory region
 * @param size Size to compare in bytes
 * @return 0 if equal, non-zero if different
 * 
 * This function performs constant-time comparison to prevent
 * timing-based side-channel attacks.
 */
int secure_memcmp(const void* a, const void* b, size_t size);

/**
 * @brief Generates cryptographically secure random bytes
 * @param buffer Buffer to fill with random bytes
 * @param size Number of random bytes to generate
 * @return True if successful, false on error
 * 
 * Uses platform-specific secure random number generation.
 */
bool secure_random_bytes(void* buffer, size_t size);

/**
 * @brief RAII-style secure string class for automatic cleanup
 */
typedef struct {
    char* data;        /**< Pointer to string data */
    size_t length;     /**< Length of string */
    size_t capacity;   /**< Allocated capacity */
} SecureString;

/**
 * @brief Creates a new secure string
 * @param initial_capacity Initial capacity for the string
 * @return Pointer to SecureString, or NULL on failure
 */
SecureString* secure_string_create(size_t initial_capacity);

/**
 * @brief Sets the content of a secure string
 * @param str Pointer to SecureString
 * @param content Content to set
 * @return True if successful, false on error
 */
bool secure_string_set(SecureString* str, const char* content);

/**
 * @brief Gets the content of a secure string (read-only)
 * @param str Pointer to SecureString
 * @return Pointer to string content, or NULL on error
 */
const char* secure_string_get(const SecureString* str);

/**
 * @brief Destroys a secure string and zeros its memory
 * @param str Pointer to SecureString to destroy
 */
void secure_string_destroy(SecureString* str);

/**
 * @brief Secure buffer structure for handling sensitive binary data
 */
typedef struct {
    uint8_t* data;     /**< Pointer to buffer data */
    size_t size;       /**< Size of buffer */
    bool is_locked;    /**< Whether buffer is locked in memory */
} SecureBuffer;

/**
 * @brief Creates a new secure buffer
 * @param size Size of buffer to create
 * @param lock_memory Whether to lock buffer in memory (prevent swapping)
 * @return Pointer to SecureBuffer, or NULL on failure
 */
SecureBuffer* secure_buffer_create(size_t size, bool lock_memory);

/**
 * @brief Writes data to secure buffer
 * @param buffer Pointer to SecureBuffer
 * @param data Data to write
 * @param size Size of data to write
 * @param offset Offset in buffer to write to
 * @return True if successful, false on error
 */
bool secure_buffer_write(SecureBuffer* buffer, const void* data, size_t size, size_t offset);

/**
 * @brief Reads data from secure buffer
 * @param buffer Pointer to SecureBuffer
 * @param data Buffer to read into
 * @param size Size of data to read
 * @param offset Offset in buffer to read from
 * @return True if successful, false on error
 */
bool secure_buffer_read(const SecureBuffer* buffer, void* data, size_t size, size_t offset);

/**
 * @brief Destroys a secure buffer and zeros its memory
 * @param buffer Pointer to SecureBuffer to destroy
 */
void secure_buffer_destroy(SecureBuffer* buffer);

#ifdef __cplusplus
}
#endif

#endif // SECURE_MEMORY_H