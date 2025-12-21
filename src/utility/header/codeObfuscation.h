/**
 * @file codeObfuscation.h
 * @brief Code hardening and obfuscation techniques for reverse engineering protection
 *
 * This module provides various code obfuscation techniques to make reverse
 * engineering and static analysis more difficult:
 * - Opaque predicates (always true/false conditions)
 * - Control flow flattening
 * - String obfuscation
 * - Arithmetic obfuscation (Mixed Boolean-Arithmetic)
 * - Dead code insertion
 * - Function call hiding
 * - Fake branches and operations
 */

#ifndef CODE_OBFUSCATION_H
#define CODE_OBFUSCATION_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

// ==================== Compile-Time Configuration ====================

/// Enable obfuscation in release builds
#ifndef NDEBUG
#define OBFUSCATION_ENABLED 0
#else
#define OBFUSCATION_ENABLED 1
#endif

/// Obfuscation complexity level (1-5, higher = more obfuscation)
#ifndef OBFUSCATION_LEVEL
#define OBFUSCATION_LEVEL 3
#endif

// ==================== Opaque Predicates ====================

/**
 * @brief Opaque predicate that always evaluates to true
 * Uses mathematical properties that are always true but hard to detect
 */
#define OPAQUE_TRUE(x) \
  ((((x) * (x)) - ((x) * (x)) + 1) == 1)

/**
 * @brief Opaque predicate that always evaluates to false
 */
#define OPAQUE_FALSE(x) \
  ((((x) * (x)) - ((x) * (x))) == 1)

/**
 * @brief Complex opaque predicate using pointer arithmetic
 */
#define OPAQUE_TRUE_PTR(p) \
  (((uintptr_t)(p) | 0x1) != 0)

/**
 * @brief Opaque predicate based on system properties
 */
#define OPAQUE_TRUE_SYSTEM() \
  ((sizeof(void*) == 4) || (sizeof(void*) == 8))

// ==================== Opaque Loops ====================

/**
 * @brief Obfuscated loop with opaque iteration count
 * Makes it harder to determine loop bounds statically
 */
#define OBFUSCATED_LOOP(var, count) \
  for (size_t var = 0, _obf_limit = static_cast<size_t>(count) + (OPAQUE_TRUE(count) ? 0 : 100); \
       var < _obf_limit && OPAQUE_TRUE(var); \
       var++)

/**
 * @brief Loop with fake exit condition
 */
#define OPAQUE_LOOP_WITH_FAKE_EXIT(var, count) \
  for (int var = 0; var < (count); var++) \
    if (OPAQUE_FALSE(var)) break; \
    else

// ==================== Control Flow Obfuscation ====================

/**
 * @brief Obfuscated if-statement with opaque predicate
 */
#define OBFUSCATED_IF(condition) \
  if ((condition) && OPAQUE_TRUE_SYSTEM())

/**
 * @brief Fake branch that never executes
 */
#define FAKE_BRANCH(code) \
  if (OPAQUE_FALSE(0)) { \
    code; \
  }

/**
 * @brief Obfuscated else branch
 */
#define OBFUSCATED_ELSE() \
  else if (OPAQUE_TRUE(1))

/**
 * @brief Control flow state machine for flattening
 */
#define CONTROL_FLOW_STATE(initial_state) \
  volatile int _cf_state = (initial_state); \
  while (OPAQUE_TRUE(_cf_state)) \
    switch (_cf_state)

/**
 * @brief Switch case for flattened control flow
 * Usage: FLOW_CASE(0) { code; FLOW_GOTO(1); }
 */
#define FLOW_CASE(state) \
  case state

/**
 * @brief Transition to next state
 */
#define FLOW_GOTO(next_state) \
  do { \
    _cf_state = (next_state); \
    continue; \
  } while(0)

/**
 * @brief Exit control flow
 */
#define FLOW_EXIT() \
  do { _cf_state = -1; break; } while(0)

// ==================== String Obfuscation ====================

/**
 * @brief Simple compile-time XOR string obfuscation
 * Note: If staticAssets.h is included, its OBFUSCATE_CHAR will be used
 */
#ifndef OBFUSCATE_CHAR
#define OBFUSCATE_CHAR(c, key) ((c) ^ (key))
#endif

/**
 * @brief Deobfuscate character at runtime
 */
#ifndef DEOBFUSCATE_CHAR
#define DEOBFUSCATE_CHAR(c, key) ((c) ^ (key))
#endif

/**
 * @brief Obfuscated string literal (manual for short strings)
 * Usage: OBFUSCATED_STRING_4("Test", 0x42)
 */
#define OBFUSCATED_STRING_4(s, key) \
  ((char[]){ \
    OBFUSCATE_CHAR(s[0], key), \
    OBFUSCATE_CHAR(s[1], key), \
    OBFUSCATE_CHAR(s[2], key), \
    OBFUSCATE_CHAR(s[3], key), \
    '\0' \
  })

// ==================== Arithmetic Obfuscation (MBA) ====================

/**
 * @brief Mixed Boolean-Arithmetic obfuscation for addition
 * Instead of: x + y
 * Use: (x ^ y) + 2 * (x & y)
 */
#define MBA_ADD(x, y) \
  (((x) ^ (y)) + 2 * ((x) & (y)))

/**
 * @brief MBA obfuscation for subtraction
 * Instead of: x - y
 * Use: (x ^ y) - 2 * (~x & y)
 */
#define MBA_SUB(x, y) \
  (((x) ^ (y)) - 2 * (~(x) & (y)))

/**
 * @brief MBA obfuscation for equality check
 * Instead of: x == y
 * Use: ((x ^ y) == 0)
 */
#define MBA_EQUAL(x, y) \
  (((x) ^ (y)) == 0)

/**
 * @brief Obfuscated constant using MBA
 */
#define OBFUSCATE_CONST(n) \
  (((n) + 0x42) - 0x42)

/**
 * @brief Complex constant obfuscation
 */
#define OBFUSCATE_CONST_COMPLEX(n) \
  ((((n) * 2) + 100) - 100) / 2)

// ==================== Dead Code Insertion ====================

/**
 * @brief Insert unreachable code that appears reachable
 */
#define INSERT_DEAD_CODE(code) \
  FAKE_BRANCH(code)

/**
 * @brief Fake computation that never affects result
 */
#define FAKE_COMPUTATION(var) \
  do { \
    if (OPAQUE_FALSE(0)) { \
      volatile int _fake = (int)(uintptr_t)(var) * 42; \
      _fake++; \
    } \
  } while(0)

/**
 * @brief Dummy operation to confuse static analysis
 */
#define DUMMY_OPERATION(x) \
  do { \
    volatile int _dummy = (x); \
    if (OPAQUE_FALSE(_dummy)) { \
      _dummy = _dummy * _dummy + _dummy; \
    } \
  } while(0)

// ==================== Function Call Obfuscation ====================

/**
 * @brief Obfuscated function call with fake parameter
 */
#define OBFUSCATED_CALL_1(func, arg1) \
  do { \
    FAKE_COMPUTATION(arg1); \
    func(arg1); \
    if (OPAQUE_FALSE(arg1)) func(arg1); \
  } while(0)

/**
 * @brief Function pointer obfuscation
 */
#define HIDE_FUNCTION_CALL(ret, func, ...) \
  do { \
    typedef ret (*func_ptr_t)(__VA_ARGS__); \
    volatile func_ptr_t _fp = func; \
    if (OPAQUE_TRUE_SYSTEM()) { \
      ret = _fp(__VA_ARGS__); \
    } \
  } while(0)

// ==================== Return Value Obfuscation ====================

/**
 * @brief Obfuscate boolean return value
 */
#define OBFUSCATE_BOOL_RETURN(value) \
  ((value) ? (OPAQUE_TRUE(1) ? true : false) : (OPAQUE_FALSE(0) ? true : false))

/**
 * @brief Obfuscate integer return value
 */
#define OBFUSCATE_INT_RETURN(value) \
  (MBA_ADD((value), 0))

/**
 * @brief Add fake return path
 */
#define FAKE_RETURN(value) \
  if (OPAQUE_FALSE(0)) return (value)

// ==================== Logging Control ====================

/**
 * @brief Secure logging that's disabled in release builds
 */
#ifdef NDEBUG
#define SECURE_LOG(...)
#define SECURE_LOG_ERROR(...)
#define SECURE_LOG_DEBUG(...)
#else
#define SECURE_LOG(...) fprintf(stderr, __VA_ARGS__)
#define SECURE_LOG_ERROR(...) fprintf(stderr, "[ERROR] " __VA_ARGS__)
#define SECURE_LOG_DEBUG(...) fprintf(stderr, "[DEBUG] " __VA_ARGS__)
#endif

// ==================== Runtime Obfuscation Functions ====================

/**
 * @brief Obfuscate a string at runtime
 * @param str String to obfuscate
 * @param key XOR key
 * @param len Length of string
 */
void obfuscate_string_runtime(char* str, uint8_t key, size_t len);

/**
 * @brief Deobfuscate a string at runtime
 * @param str Obfuscated string
 * @param key XOR key
 * @param len Length of string
 */
void deobfuscate_string_runtime(char* str, uint8_t key, size_t len);

/**
 * @brief Generate opaque predicate value at runtime
 * @param seed Seed value
 * @return Always true value (non-zero)
 */
int runtime_opaque_true(int seed);

/**
 * @brief Generate opaque false value at runtime
 * @param seed Seed value
 * @return Always false value (zero)
 */
int runtime_opaque_false(int seed);

/**
 * @brief Obfuscate integer value using multiple techniques
 * @param value Value to obfuscate
 * @param complexity Obfuscation complexity (1-5)
 * @return Obfuscated value
 */
int obfuscate_integer(int value, int complexity);

/**
 * @brief Deobfuscate integer value
 * @param obfuscated Obfuscated value
 * @param complexity Obfuscation complexity used
 * @return Original value
 */
int deobfuscate_integer(int obfuscated, int complexity);

/**
 * @brief Insert junk instructions for timing obfuscation
 * @param iterations Number of junk operations
 */
void insert_junk_code(int iterations);

/**
 * @brief Obfuscated memcpy that's harder to detect
 * @param dest Destination buffer
 * @param src Source buffer
 * @param n Number of bytes
 */
void obfuscated_memcpy(void* dest, const void* src, size_t n);

/**
 * @brief Obfuscated memset
 * @param s Pointer to memory
 * @param c Value to set
 * @param n Number of bytes
 */
void obfuscated_memset(void* s, int c, size_t n);

/**
 * @brief Obfuscated strcmp that's timing-safe
 * @param s1 First string
 * @param s2 Second string
 * @return 0 if equal, non-zero if different
 */
int obfuscated_strcmp(const char* s1, const char* s2);

/**
 * @brief Obfuscated malloc that hides memory allocation patterns
 * @param size Size of memory to allocate
 * @return Pointer to allocated memory, or NULL on failure
 */
void *obfuscated_malloc(size_t size);

/**
 * @brief Obfuscated free that securely clears memory before freeing
 * @param ptr Pointer to memory to free
 * @param size Size of memory block (for secure clearing)
 */
void obfuscated_free(void* ptr, size_t size);

/**
 * @brief Obfuscated strlen that's harder to detect
 * @param s String to measure
 * @return Length of string
 */
size_t obfuscated_strlen(const char* s);

/**
 * @brief Obfuscated strcpy that's harder to detect
 * @param dest Destination buffer
 * @param src Source string
 * @return Pointer to destination
 */
char *obfuscated_strcpy(char* dest, const char* src);

// ==================== Control Flow Integrity ====================

/**
 * @brief Control flow guard - verifies execution path
 * @param expected_state Expected control flow state
 * @param actual_state Actual control flow state
 * @return True if control flow is valid
 */
bool verify_control_flow(uint32_t expected_state, uint32_t actual_state);

/**
 * @brief Generate control flow hash
 * @param func_id Function identifier
 * @param call_site Call site identifier
 * @return Control flow hash
 */
uint32_t generate_control_flow_hash(uint32_t func_id, uint32_t call_site);

// ==================== Anti-Analysis Helpers ====================

/**
 * @brief Check if debugger is present (basic check)
 * @return True if debugger detected
 */
bool detect_debugger_simple(void);

/**
 * @brief Insert timing check to detect single-stepping
 * @return True if suspicious timing detected
 */
bool detect_timing_anomaly(void);

/**
 * @brief Obfuscate function entry/exit
 */
#define OBFUSCATED_FUNCTION_ENTRY() \
  do { \
    FAKE_COMPUTATION(__LINE__); \
  } while(0)

#define OBFUSCATED_FUNCTION_EXIT() \
  do { \
    DUMMY_OPERATION(__LINE__); \
  } while(0)

#ifdef __cplusplus
}

#endif

#endif // CODE_OBFUSCATION_H
