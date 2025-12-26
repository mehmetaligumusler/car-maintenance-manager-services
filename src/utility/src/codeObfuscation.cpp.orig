/**
 * @file codeObfuscation.cpp
 * @brief Implementation of code obfuscation and hardening techniques
 */

#include "codeObfuscation.h"
#include "secureMemory.h"
#include <string.h>
#include <stdio.h>
#include <time.h>
#include <stdlib.h>

#ifdef _WIN32
  #include <windows.h>
#else
  #include <sys/time.h>
  #include <unistd.h>
#endif

// ==================== String Obfuscation ====================

void obfuscate_string_runtime(char *str, uint8_t key, size_t len) {
  if (!str || len == 0)
    return;

  // Add fake operations to confuse analysis
  FAKE_COMPUTATION(len);
  // XOR each character with key
  OBFUSCATED_LOOP(i, len) {
    str[i] ^= key;
    // Insert dead code
    FAKE_BRANCH({
      str[i] ^= 0xFF;
      str[i] ^= 0xFF;
    });
  }

  DUMMY_OPERATION(key);
}

void deobfuscate_string_runtime(char *str, uint8_t key, size_t len) {
  // Deobfuscation is same as obfuscation with XOR
  obfuscate_string_runtime(str, key, len);
}

// ==================== Opaque Predicates ====================

int runtime_opaque_true(int seed) {
  // Always returns non-zero, but hard to detect statically
  // Uses mathematical identity: (x * x) >= 0 for all x
  volatile int x = seed;
  volatile int result = (x * x) - (x * x) + 1;

  // Add fake branch to confuse analysis
  if (OPAQUE_FALSE(seed)) {
    result = 0;
  }

  return result;
}

int runtime_opaque_false(int seed) {
  // Always returns zero
  volatile int x = seed;
  volatile int result = (x * x) - (x * x);

  // Fake computation
  if (OPAQUE_TRUE(seed)) {
    result = result * 1;
  }

  return result;
}

// ==================== Integer Obfuscation ====================

int obfuscate_integer(int value, int complexity) {
  if (complexity <= 0)
    return value;

  volatile int result = value;

  // Level 1: Simple XOR
  if (complexity >= 1) {
    result ^= 0xDEADBEEF;
  }

  // Level 2: Add transformation to make it different from level 1
  if (complexity >= 2) {
    FAKE_COMPUTATION(result);
    result = (result ^ 0x12345678) + 1;
    result = MBA_ADD(result, -1); // Effectively does nothing but adds obfuscation
  }

  // Level 3: Multiple transformations
  if (complexity >= 3) {
    result = (result * 2654435761U) ^ 0x5A5A5A5A;
  }

  // Level 4: Complex mixing
  if (complexity >= 4) {
    result = ((result << 13) | (result >> 19)) ^ 0x12345678;
  }

  // Level 5: Maximum obfuscation
  if (complexity >= 5) {
    result ^= (result >> 16);
    result *= 0x85ebca6b;
    result ^= (result >> 13);
  }

  DUMMY_OPERATION(complexity);
  return result;
}

int deobfuscate_integer(int obfuscated, int complexity) {
  if (complexity <= 0)
    return obfuscated;

  volatile int result = obfuscated;

  // Reverse level 5
  if (complexity >= 5) {
    result ^= (result >> 13);
    result *= 0xd6e8feb1; // Multiplicative inverse
    result ^= (result >> 16);
  }

  // Reverse level 4
  if (complexity >= 4) {
    result ^= 0x12345678;
    result = ((result >> 13) | (result << 19));
  }

  // Reverse level 3
  if (complexity >= 3) {
    result ^= 0x5A5A5A5A;
    result *= 0x9e3779b1; // Multiplicative inverse
  }

  // Reverse level 2
  if (complexity >= 2) {
    result = MBA_SUB(result, -1);       // Reverse MBA_ADD(result, -1)
    result = (result - 1) ^ 0x12345678; // Reverse (result ^ 0x12345678) + 1
  }

  // Reverse level 1
  if (complexity >= 1) {
    result ^= 0xDEADBEEF;
  }

  return result;
}

// ==================== Junk Code Insertion ====================

void insert_junk_code(int iterations) {
  if (iterations <= 0)
    return;

  volatile int dummy = 0;
  OBFUSCATED_LOOP(i, iterations) {
    // Pointless computation
    dummy = (dummy * 1103515245 + 12345) & 0x7fffffff;

    // Fake branches
    if (OPAQUE_FALSE(i)) {
      dummy = dummy * dummy;
    }

    if (OPAQUE_TRUE(i)) {
      dummy = dummy + 1 - 1;
    }

    // Nested fake condition
    FAKE_BRANCH({
      for (volatile int j = 0; j < 10; j++) {
      dummy += j;
    }
  });
  }

  // Prevent compiler optimization
  if (dummy == 0x7FFFFFFF) {
    volatile int temp = dummy;
    (void)temp;
  }
}

// ==================== Obfuscated Memory Operations ====================

void obfuscated_memcpy(void *dest, const void *src, size_t n) {
  if (!dest || !src || n == 0)
    return;

  volatile uint8_t *d = (volatile uint8_t *)dest;
  volatile const uint8_t *s = (volatile const uint8_t *)src;
  // Use obfuscated loop
  OBFUSCATED_LOOP(i, n) {
    // Copy with fake operations
    d[i] = s[i];

    // Insert dead code
    if (OPAQUE_FALSE(i)) {
      d[i] = 0xFF;
    }

    // Fake computation to confuse analysis
    DUMMY_OPERATION(d[i]);
  }
}

void obfuscated_memset(void *s, int c, size_t n) {
  if (!s || n == 0)
    return;

  volatile uint8_t *p = (volatile uint8_t *)s;
  volatile uint8_t value = (uint8_t)c;
  OBFUSCATED_LOOP(i, n) {
    p[i] = value;

    // Fake branch
    if (OPAQUE_FALSE(i)) {
      p[i] = ~value;
    }
  }
}

int obfuscated_strcmp(const char *s1, const char *s2) {
  if (!s1 || !s2)
    return -1;

  volatile int result = 0;
  size_t i = 0;

  // Timing-safe comparison
  while (OPAQUE_TRUE(i)) {
    volatile char c1 = s1[i];
    volatile char c2 = s2[i];
    // Accumulate differences (timing-safe)
    result |= (c1 ^ c2);

    // Exit when null terminator found in both
    if (c1 == '\0' || c2 == '\0') {
      // Add final difference if lengths differ
      result |= (c1 ^ c2);
      break;
    }

    i++;
    // Fake computation
    FAKE_COMPUTATION(result);
  }

  return runtime_opaque_true(1) ? result : result;
}

// ==================== Obfuscated Memory Allocation ====================

void *obfuscated_malloc(size_t size) {
  OBFUSCATED_FUNCTION_ENTRY();
  // Add fake computation to hide allocation size
  FAKE_COMPUTATION(size);
  OBFUSCATED_IF(size == 0) {
    FAKE_RETURN(NULL);
    return NULL;
  }

  // Calculate obfuscated size (add some padding for confusion)
  volatile size_t obf_size = MBA_ADD(size, 0);
  // Fake branch to confuse analysis
  FAKE_BRANCH({
    obf_size = size * 2;
  });
  // Allocate memory using platform-specific calls
#ifdef _WIN32
  void *ptr = HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, obf_size);
#else
  void *ptr = malloc(obf_size);

  if (ptr != NULL) {
    // Zero-initialize memory
    obfuscated_memset(ptr, 0, obf_size);
  }

#endif
  DUMMY_OPERATION((int)(uintptr_t)ptr);
  OBFUSCATED_FUNCTION_EXIT();
  return ptr;
}

void obfuscated_free(void* ptr, size_t size) {
  OBFUSCATED_FUNCTION_ENTRY();
  OBFUSCATED_IF(ptr == NULL) {
    return;
  }

  // Securely clear memory before freeing
  OBFUSCATED_IF(size > 0) {
    volatile uint8_t *volatile_ptr = (volatile uint8_t*)ptr;
    // First pass: zero out
    OBFUSCATED_LOOP(i, size) {
      volatile_ptr[i] = 0;
      FAKE_COMPUTATION(volatile_ptr[i]);
    }

    // Second pass: write pattern (defense against cold boot attacks)
    OBFUSCATED_LOOP(j, size) {
      volatile_ptr[j] = 0xFF;
    }

    // Third pass: zero again
    OBFUSCATED_LOOP(k, size) {
      volatile_ptr[k] = 0;
    }
  }

  // Free memory using platform-specific calls
#ifdef _WIN32
  HeapFree(GetProcessHeap(), 0, ptr);
#else
  free(ptr);
#endif
  DUMMY_OPERATION((int)(uintptr_t)ptr);
  OBFUSCATED_FUNCTION_EXIT();
}

size_t obfuscated_strlen(const char* s) {
  OBFUSCATED_IF(s == NULL) {
    return 0;
  }

  volatile size_t len = 0;

  // Obfuscated length calculation
  while (OPAQUE_TRUE(len)) {
    volatile char c = s[len];

    if (c == '\0') {
      break;
    }

    len++;
    // Fake computation
    FAKE_COMPUTATION(c);
  }

  DUMMY_OPERATION(len);
  return len;
}

char *obfuscated_strcpy(char* dest, const char* src) {
  OBFUSCATED_IF(dest == NULL || src == NULL) {
    return dest;
  }

  volatile size_t i = 0;

  while (OPAQUE_TRUE(i)) {
    volatile char c = src[i];
    dest[i] = c;

    if (c == '\0') {
      break;
    }

    i++;
    // Fake computation
    FAKE_COMPUTATION(c);
  }

  DUMMY_OPERATION(i);
  return dest;
}

// ==================== Control Flow Integrity ====================

bool verify_control_flow(uint32_t expected_state, uint32_t actual_state) {
  // Simple XOR-based verification
  volatile uint32_t xor_result = expected_state ^ actual_state;

  // Add opaque computation
  if (OPAQUE_TRUE(expected_state)) {
    xor_result = xor_result | 0;
  }

  // Fake branch
  FAKE_BRANCH({
    return false;
  });
  return (xor_result == 0) ? true : false;
}

uint32_t generate_control_flow_hash(uint32_t func_id, uint32_t call_site) {
  // Simple hash combining function ID and call site
  volatile uint32_t hash = func_id;
  hash = (hash << 16) | (hash >> 16);
  hash ^= call_site;
  hash *= 0x9e3779b9;

  // Add fake operations
  if (OPAQUE_FALSE(func_id)) {
    hash = 0;
  }

  DUMMY_OPERATION(hash);
  return hash;
}

// ==================== Anti-Debug Detection ====================

bool detect_debugger_simple(void) {
#ifdef _WIN32
  // Windows: Check if debugger is present
  return IsDebuggerPresent() != 0;
#else
  // Unix-like: Check for ptrace
  // This is a simplified check - real implementation would be more sophisticated
  // Check if we're being traced
  volatile int traced = 0;
#ifdef __linux__
  // On Linux, check /proc/self/status for TracerPid
  FILE *status = fopen("/proc/self/status", "r");

  if (status) {
    char line[256];

    while (fgets(line, sizeof(line), status)) {
      if (strncmp(line, "TracerPid:", 10) == 0) {
        int pid = 0;

        if (sscanf(line + 10, "%d", &pid) == 1 && pid != 0) {
          traced = 1;
        }

        break;
      }
    }

    fclose(status);
  }

#endif
  // Add fake operations
  FAKE_COMPUTATION(traced);
  return traced != 0;
#endif
}

bool detect_timing_anomaly(void) {
  // Measure time for a simple operation
  // Single-stepping will take much longer
#ifdef _WIN32
  LARGE_INTEGER start, end, freq;
  QueryPerformanceFrequency(&freq);
  QueryPerformanceCounter(&start);
  // Do some simple operations
  volatile int sum = 0;

  for (volatile int i = 0; i < 100; i++) {
    sum += i;
  }

  QueryPerformanceCounter(&end);
  // Calculate elapsed microseconds
  double elapsed = ((end.QuadPart - start.QuadPart) * 1000000.0) / freq.QuadPart;
  // If it took more than 1ms for 100 iterations, suspicious
  return elapsed > 1000.0;
#else
  struct timeval start, end;
  gettimeofday(&start, NULL);
  // Do some simple operations
  volatile int sum = 0;

  for (volatile int i = 0; i < 100; i++) {
    sum += i;
  }

  gettimeofday(&end, NULL);
  // Calculate elapsed microseconds
  long elapsed = (end.tv_sec - start.tv_sec) * 1000000 +
                 (end.tv_usec - start.tv_usec);
  // If it took more than 1ms, suspicious
  return elapsed > 1000;
#endif
}

// ==================== Example Obfuscated Function ====================

/**
 * @brief Example of fully obfuscated function
 * This demonstrates how to use various obfuscation techniques together
 */
static int obfuscated_example_function(int input) {
  // Use control flow state machine
  int output = input;
  CONTROL_FLOW_STATE(0) {
    FLOW_CASE(0) : {
      // Do some computation
      volatile int temp = MBA_ADD(input, 42);
      // Insert junk code
      insert_junk_code(5);
      FLOW_GOTO(1);
    }

    FLOW_CASE(1) : {
      // More processing
      volatile int result = MBA_SUB(input, 10);
      // Fake branch
      FAKE_BRANCH({
        result = result * 2;
      });

      if (OPAQUE_TRUE(result)) {
        FLOW_GOTO(2);
      } else {
        FLOW_GOTO(3); // Never reached
      }
    }

    FLOW_CASE(2) : {
      // Final result
      output = obfuscate_integer(input, 3);
      FLOW_EXIT();
      break;
    }

    FLOW_CASE(3) : {
      // Dead code - never reached
      FAKE_COMPUTATION(input);
      FLOW_EXIT();
      break;
    }

  default:
    FLOW_EXIT();
    break;
  }

  return output;
}

// ==================== Initialization ====================

/**
 * @brief Initialize code obfuscation module
 */
void code_obfuscation_init(void) {
  // Seed random for junk code generation
  srand((unsigned int)time(NULL));
  // Insert some junk code
  insert_junk_code(10);

  // Check for debugging
  if (detect_debugger_simple()) {
    SECURE_LOG_ERROR("Debugger detected!\n");
  }
}

/**
 * @brief Cleanup obfuscation module
 */
void code_obfuscation_cleanup(void) {
  // Nothing to cleanup in this implementation
  DUMMY_OPERATION(0);
}
