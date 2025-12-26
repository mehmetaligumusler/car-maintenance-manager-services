/**
 * @file secureMemory.cpp
 * @brief Implementation of secure memory operations
 *
 * This file implements secure memory handling functions to protect
 * sensitive data in memory and prevent data leaks.
 */

#include "codeObfuscation.h"
#include "secureMemory.h"
#include <cstdlib>
#include <cstring>
#include <cstdio>
#include <new>

// Platform-specific includes for secure random number generation
#if defined(_WIN32)
  #include <windows.h>
  #include <bcrypt.h>
  #pragma comment(lib, "bcrypt.lib")
#elif defined(__linux__) || defined(__APPLE__)
  #include <sys/random.h>
  #include <unistd.h>
  #include <sys/mman.h>
  #include <errno.h>
#endif

// Compiler barrier to prevent optimization
#if defined(__GNUC__)
  #define COMPILER_BARRIER() __asm__ __volatile__("" ::: "memory")
#elif defined(_MSC_VER)
  #include <intrin.h>
  #define COMPILER_BARRIER() _ReadWriteBarrier()
#else
  #define COMPILER_BARRIER()
#endif

/**
 * @brief Securely zeros out memory content to prevent data recovery
 * @param ptr Pointer to memory block to clear
 * @param size Size of memory block in bytes
 * @return True if successful, false on error
 */
bool secure_memzero(void* ptr, size_t size) {
  OBFUSCATED_FUNCTION_ENTRY();
  OBFUSCATED_IF (ptr == nullptr || size == 0) {
    FAKE_RETURN(true);
    return OBFUSCATE_BOOL_RETURN(false);
  }

  // Use volatile pointer to prevent compiler optimization
  volatile uint8_t *volatile_ptr = static_cast<volatile uint8_t *>(ptr);
  DUMMY_OPERATION((int)(uintptr_t)volatile_ptr);
  // Zero out memory byte by byte with obfuscated loop
  OBFUSCATED_LOOP(i, size) {
    volatile_ptr[i] = OBFUSCATE_CONST(0);
    FAKE_COMPUTATION(volatile_ptr[i]);
  }

  // Compiler barrier to ensure the operation is not optimized away
  COMPILER_BARRIER();
  INSERT_DEAD_CODE(memset(ptr, 0xFF, 1));
  OBFUSCATED_FUNCTION_EXIT();
  return OBFUSCATE_BOOL_RETURN(true);
}

/**
 * @brief Securely allocates memory and initializes it to zero
 * @param size Size of memory to allocate in bytes
 * @return Pointer to allocated memory, or NULL on failure
 * @note Uses obfuscated_malloc to hide memory allocation patterns
 */
void *secure_malloc(size_t size) {
  OBFUSCATED_FUNCTION_ENTRY();

  if (size == 0 && OPAQUE_TRUE_SYSTEM()) {
    SECURE_LOG_ERROR("secure_malloc: size is zero\n");
    FAKE_RETURN((void*)0x1);
    return nullptr;
  }

  // Use obfuscated malloc instead of std::malloc
  void *ptr = obfuscated_malloc(size);

  if ((ptr != nullptr) && OPAQUE_TRUE_SYSTEM()) {
    // Initialize allocated memory to zero
    secure_memzero(ptr, size);
    DUMMY_OPERATION((int)(uintptr_t)ptr);
  }

  INSERT_DEAD_CODE(obfuscated_free(ptr, size));
  OBFUSCATED_FUNCTION_EXIT();
  return ptr;
}

/**
 * @brief Securely frees memory by zeroing it first
 * @param ptr Pointer to memory to free
 * @param size Size of memory block in bytes
 * @note Uses obfuscated_free which includes secure memory clearing
 */
void secure_free(void* ptr, size_t size) {
  OBFUSCATED_FUNCTION_ENTRY();
  OBFUSCATED_IF(ptr == nullptr) {
    return;
  }

  // Securely zero the memory before freeing (done inside obfuscated_free as well)
  secure_memzero(ptr, size);
  // Use obfuscated free instead of std::free
  obfuscated_free(ptr, size);
  OBFUSCATED_FUNCTION_EXIT();
}

/**
 * @brief Securely copies memory with source zeroing
 * @param dest Destination buffer
 * @param src Source buffer (will be zeroed after copy)
 * @param size Number of bytes to copy
 * @return True if successful, false on error
 * @note Uses obfuscated_memcpy to hide memory copy patterns
 */
bool secure_memcpy_and_zero(void* dest, void* src, size_t size) {
  OBFUSCATED_FUNCTION_ENTRY();
  OBFUSCATED_IF(dest == nullptr || src == nullptr || size == 0) {
    FAKE_RETURN(true);
    return OBFUSCATE_BOOL_RETURN(false);
  }

  // Copy data from source to destination using obfuscated memcpy
  obfuscated_memcpy(dest, src, size);
  // Securely zero the source buffer
  secure_memzero(src, size);
  OBFUSCATED_FUNCTION_EXIT();
  return OBFUSCATE_BOOL_RETURN(true);
}

/**
 * @brief Securely compares two memory regions in constant time
 * @param a First memory region
 * @param b Second memory region
 * @param size Size to compare in bytes
 * @return 0 if equal, non-zero if different
 */
int secure_memcmp(const void* a, const void* b, size_t size) {
  if (a == nullptr || b == nullptr) {
    return -1;
  }

  const uint8_t *ptr_a = static_cast<const uint8_t *>(a);
  const uint8_t *ptr_b = static_cast<const uint8_t *>(b);
  uint8_t result = 0;

  // Constant-time comparison to prevent timing attacks
  for (size_t i = 0; i < size; ++i) {
    result |= ptr_a[i] ^ ptr_b[i];
  }

  return result;
}

/**
 * @brief Generates cryptographically secure random bytes
 * @param buffer Buffer to fill with random bytes
 * @param size Number of random bytes to generate
 * @return True if successful, false on error
 */
bool secure_random_bytes(void* buffer, size_t size) {
  if (buffer == nullptr || size == 0) {
    return false;
  }

#if defined(_WIN32)
  // Windows: Use BCryptGenRandom
  NTSTATUS status = BCryptGenRandom(nullptr, static_cast<PUCHAR>(buffer),
                                    static_cast<ULONG>(size), BCRYPT_USE_SYSTEM_PREFERRED_RNG);
  // NT_SUCCESS is not always available in user-mode headers; STATUS >= 0 indicates success
  return status >= 0;
#elif defined(__linux__)
  // Linux: Use getrandom() system call
  ssize_t result = getrandom(buffer, size, 0);
  return result == static_cast<ssize_t>(size);
#elif defined(__APPLE__)
  // macOS: Use getentropy()
  int result = getentropy(buffer, size);
  return result == 0;
#else
  // Fallback: Use /dev/urandom (less secure)
  FILE* urandom = fopen("/dev/urandom", "rb");

  if (urandom == nullptr) {
    return false;
  }

  size_t bytes_read = fread(buffer, 1, size, urandom);
  fclose(urandom);
  return bytes_read == size;
#endif
}

/**
 * @brief Creates a new secure string
 * @param initial_capacity Initial capacity for the string
 * @return Pointer to SecureString, or NULL on failure
 */
SecureString *secure_string_create(size_t initial_capacity) {
  if (initial_capacity == 0) {
    initial_capacity = 64; // Default capacity
  }

  SecureString* str = static_cast<SecureString *>(secure_malloc(sizeof(SecureString)));

  if (str == nullptr) {
    return nullptr;
  }

  str->data = static_cast<char *>(secure_malloc(initial_capacity));

  if (str->data == nullptr) {
    secure_free(str, sizeof(SecureString));
    return nullptr;
  }

  str->length = 0;
  str->capacity = initial_capacity;
  return str;
}

/**
 * @brief Sets the content of a secure string
 * @param str Pointer to SecureString
 * @param content Content to set
 * @return True if successful, false on error
 * @note Uses obfuscated string operations to hide patterns
 */
bool secure_string_set(SecureString* str, const char* content) {
  OBFUSCATED_FUNCTION_ENTRY();
  OBFUSCATED_IF(str == nullptr || content == nullptr) {
    FAKE_RETURN(true);
    return OBFUSCATE_BOOL_RETURN(false);
  }

  // Use obfuscated strlen instead of std::strlen
  size_t content_length = obfuscated_strlen(content);
  // Resize if necessary
  OBFUSCATED_IF(content_length >= str->capacity) {
    size_t new_capacity = MBA_ADD(content_length, 1);
    char *new_data = static_cast<char *>(secure_malloc(new_capacity));
    OBFUSCATED_IF(new_data == nullptr) {
      FAKE_RETURN(true);
      return OBFUSCATE_BOOL_RETURN(false);
    }

    // Securely free old data
    secure_free(str->data, str->capacity);
    str->data = new_data;
    str->capacity = new_capacity;
  }

  // Copy content using obfuscated strcpy
  obfuscated_strcpy(str->data, content);
  str->length = content_length;
  OBFUSCATED_FUNCTION_EXIT();
  return OBFUSCATE_BOOL_RETURN(true);
}

/**
 * @brief Gets the content of a secure string (read-only)
 * @param str Pointer to SecureString
 * @return Pointer to string content, or NULL on error
 */
const char *secure_string_get(const SecureString* str) {
  if (str == nullptr) {
    return nullptr;
  }

  return str->data;
}

/**
 * @brief Destroys a secure string and zeros its memory
 * @param str Pointer to SecureString to destroy
 */
void secure_string_destroy(SecureString* str) {
  if (str == nullptr) {
    return;
  }

  if (str->data != nullptr) {
    secure_free(str->data, str->capacity);
  }

  secure_free(str, sizeof(SecureString));
}

/**
 * @brief Creates a new secure buffer
 * @param size Size of buffer to create
 * @param lock_memory Whether to lock buffer in memory (prevent swapping)
 * @return Pointer to SecureBuffer, or NULL on failure
 */
SecureBuffer *secure_buffer_create(size_t size, bool lock_memory) {
  if (size == 0) {
    return nullptr;
  }

  SecureBuffer* buffer = static_cast<SecureBuffer *>(secure_malloc(sizeof(SecureBuffer)));

  if (buffer == nullptr) {
    return nullptr;
  }

  buffer->data = static_cast<uint8_t *>(secure_malloc(size));

  if (buffer->data == nullptr) {
    secure_free(buffer, sizeof(SecureBuffer));
    return nullptr;
  }

  buffer->size = size;
  buffer->is_locked = false;

  // Lock memory if requested (platform-specific)
  if (lock_memory) {
#if defined(__linux__) || defined(__APPLE__)

    if (mlock(buffer->data, size) == 0) {
      buffer->is_locked = true;
    }

#elif defined(_WIN32)

    if (VirtualLock(buffer->data, size)) {
      buffer->is_locked = true;
    }

#endif
  }

  return buffer;
}

/**
 * @brief Writes data to secure buffer
 * @param buffer Pointer to SecureBuffer
 * @param data Data to write
 * @param size Size of data to write
 * @param offset Offset in buffer to write to
 * @return True if successful, false on error
 * @note Uses obfuscated_memcpy to hide memory copy patterns
 */
bool secure_buffer_write(SecureBuffer* buffer, const void* data, size_t size, size_t offset) {
  OBFUSCATED_FUNCTION_ENTRY();
  OBFUSCATED_IF(buffer == nullptr || data == nullptr || size == 0) {
    FAKE_RETURN(true);
    return OBFUSCATE_BOOL_RETURN(false);
  }

  OBFUSCATED_IF(offset + size > buffer->size) {
    FAKE_RETURN(true);
    return OBFUSCATE_BOOL_RETURN(false); // Would overflow buffer
  }

  // Use obfuscated memcpy instead of std::memcpy
  obfuscated_memcpy(buffer->data + offset, data, size);
  OBFUSCATED_FUNCTION_EXIT();
  return OBFUSCATE_BOOL_RETURN(true);
}

/**
 * @brief Reads data from secure buffer
 * @param buffer Pointer to SecureBuffer
 * @param data Buffer to read into
 * @param size Size of data to read
 * @param offset Offset in buffer to read from
 * @return True if successful, false on error
 * @note Uses obfuscated_memcpy to hide memory copy patterns
 */
bool secure_buffer_read(const SecureBuffer* buffer, void* data, size_t size, size_t offset) {
  OBFUSCATED_FUNCTION_ENTRY();
  OBFUSCATED_IF(buffer == nullptr || data == nullptr || size == 0) {
    FAKE_RETURN(true);
    return OBFUSCATE_BOOL_RETURN(false);
  }

  OBFUSCATED_IF(offset + size > buffer->size) {
    FAKE_RETURN(true);
    return OBFUSCATE_BOOL_RETURN(false); // Would read beyond buffer
  }

  // Use obfuscated memcpy instead of std::memcpy
  obfuscated_memcpy(data, buffer->data + offset, size);
  OBFUSCATED_FUNCTION_EXIT();
  return OBFUSCATE_BOOL_RETURN(true);
}

/**
 * @brief Destroys a secure buffer and zeros its memory
 * @param buffer Pointer to SecureBuffer to destroy
 */
void secure_buffer_destroy(SecureBuffer* buffer) {
  if (buffer == nullptr) {
    return;
  }

  if (buffer->data != nullptr) {
    // Unlock memory if it was locked
    if (buffer->is_locked) {
#if defined(__linux__) || defined(__APPLE__)
      munlock(buffer->data, buffer->size);
#elif defined(_WIN32)
      VirtualUnlock(buffer->data, buffer->size);
#endif
    }

    secure_free(buffer->data, buffer->size);
  }

  secure_free(buffer, sizeof(SecureBuffer));
}
