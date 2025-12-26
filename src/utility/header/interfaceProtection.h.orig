/**
 * @file interfaceProtection.h
 * @brief Interface (API) protection and access control gatekeeper
 *
 * This module provides protection for externally exposed functions and APIs:
 * - Access control and authorization
 * - Rate limiting and abuse prevention
 * - Input validation and sanitization
 * - Caller verification
 * - Audit logging
 *
 * Implements CEN429 requirement:
 * - Interface protection for public API/DLL exports
 */

#ifndef INTERFACE_PROTECTION_H
#define INTERFACE_PROTECTION_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <time.h>

#ifdef __cplusplus
extern "C" {
#endif

// ==================== Constants ====================

/// Maximum number of protected interfaces
#define MAX_PROTECTED_INTERFACES 64

/// Maximum function name length
#define MAX_FUNCTION_NAME_LEN 128

/// Maximum caller ID length
#define MAX_CALLER_ID_LEN 64

/// Maximum number of access rules
#define MAX_ACCESS_RULES 32

/// Rate limit window in seconds
#define RATE_LIMIT_WINDOW_SEC 60

// ==================== Enumerations ====================

/**
 * @enum AccessLevel
 * @brief Access levels for interface protection
 */
typedef enum {
  ACCESS_LEVEL_PUBLIC = 0,      ///< Public access, no restrictions
  ACCESS_LEVEL_AUTHENTICATED,   ///< Requires authentication
  ACCESS_LEVEL_AUTHORIZED,      ///< Requires specific authorization
  ACCESS_LEVEL_PRIVILEGED,      ///< Requires elevated privileges
  ACCESS_LEVEL_INTERNAL         ///< Internal use only
} AccessLevel;

/**
 * @enum GatekeeperResult
 * @brief Result of gatekeeper check
 */
typedef enum {
  GATE_ALLOW = 0,               ///< Access allowed
  GATE_DENY_UNAUTHORIZED,       ///< Denied - not authorized
  GATE_DENY_UNAUTHENTICATED,    ///< Denied - not authenticated
  GATE_DENY_RATE_LIMITED,       ///< Denied - rate limit exceeded
  GATE_DENY_INVALID_INPUT,      ///< Denied - invalid input
  GATE_DENY_CALLER_BLOCKED,     ///< Denied - caller is blocked
  GATE_DENY_TAMPER_DETECTED,    ///< Denied - tampering detected
  GATE_DENY_INTERNAL_ERROR      ///< Denied - internal error
} GatekeeperResult;

/**
 * @enum InputValidationType
 * @brief Types of input validation
 */
typedef enum {
  VALIDATE_NONE = 0,            ///< No validation
  VALIDATE_NOT_NULL,            ///< Check not null
  VALIDATE_LENGTH,              ///< Check length limits
  VALIDATE_RANGE,               ///< Check numeric range
  VALIDATE_FORMAT,              ///< Check format (regex)
  VALIDATE_SANITIZE,            ///< Sanitize input
  VALIDATE_ALL                  ///< All validations
} InputValidationType;

// ==================== Data Structures ====================

/**
 * @struct InputValidationRule
 * @brief Rule for input validation
 */
typedef struct {
  const char *param_name;        ///< Parameter name
  InputValidationType type;      ///< Validation type
  size_t min_length;             ///< Minimum length
  size_t max_length;             ///< Maximum length
  int64_t min_value;             ///< Minimum numeric value
  int64_t max_value;             ///< Maximum numeric value
  const char *format_pattern;    ///< Format pattern (regex)
  bool is_required;              ///< Parameter is required
} InputValidationRule;

/**
 * @struct RateLimitConfig
 * @brief Rate limiting configuration
 */
typedef struct {
  uint32_t max_calls_per_window;   ///< Maximum calls per time window
  uint32_t window_seconds;          ///< Time window in seconds
  uint32_t burst_limit;             ///< Maximum burst size
  bool per_caller;                  ///< Apply limit per caller
  bool block_on_exceed;             ///< Block caller on exceed
  uint32_t block_duration_seconds;  ///< Block duration
} RateLimitConfig;

/**
 * @struct CallerInfo
 * @brief Information about the caller
 */
typedef struct {
  char caller_id[MAX_CALLER_ID_LEN];  ///< Caller identifier
  AccessLevel access_level;            ///< Caller's access level
  uint32_t call_count;                 ///< Calls in current window
  time_t window_start;                 ///< Current window start time
  time_t last_call_time;               ///< Last call timestamp
  time_t blocked_until;                ///< Blocked until (0 = not blocked)
  bool is_authenticated;               ///< Authentication status
  bool is_blocked;                     ///< Block status
  uint32_t violation_count;            ///< Number of violations
} CallerInfo;

/**
 * @struct ProtectedInterface
 * @brief Definition of a protected interface
 */
typedef struct {
  char function_name[MAX_FUNCTION_NAME_LEN]; ///< Function name
  void *function_ptr;                         ///< Actual function pointer
  AccessLevel required_level;                 ///< Required access level
  RateLimitConfig rate_limit;                 ///< Rate limiting config
  InputValidationRule *validation_rules;      ///< Input validation rules
  size_t rule_count;                          ///< Number of validation rules
  bool audit_logging;                         ///< Enable audit logging
  bool is_active;                             ///< Interface is active
  uint64_t total_calls;                       ///< Total call count
  uint64_t denied_calls;                      ///< Denied call count
} ProtectedInterface;

/**
 * @struct GatekeeperContext
 * @brief Main gatekeeper context
 */
typedef struct {
  ProtectedInterface interfaces[MAX_PROTECTED_INTERFACES]; ///< Protected interfaces
  size_t interface_count;               ///< Number of interfaces
  CallerInfo *callers;                  ///< Known callers
  size_t caller_count;                  ///< Number of callers
  size_t max_callers;                   ///< Maximum callers
  bool global_audit_enabled;            ///< Global audit logging
  bool strict_mode;                     ///< Strict security mode
  uint32_t default_rate_limit;          ///< Default rate limit
  bool is_initialized;                  ///< Initialization status
} GatekeeperContext;

/**
 * @struct AuditLogEntry
 * @brief Audit log entry for interface access
 */
typedef struct {
  time_t timestamp;                          ///< Entry timestamp
  char function_name[MAX_FUNCTION_NAME_LEN]; ///< Called function
  char caller_id[MAX_CALLER_ID_LEN];         ///< Caller ID
  GatekeeperResult result;                   ///< Access result
  const char *denial_reason;                 ///< Denial reason (if denied)
  uint32_t response_time_ms;                 ///< Response time
} AuditLogEntry;

// ==================== Initialization ====================

/**
 * @brief Initialize gatekeeper system
 * @param ctx Gatekeeper context to initialize
 * @param max_callers Maximum number of tracked callers
 * @return True if successful
 */
bool gatekeeper_init(GatekeeperContext* ctx, size_t max_callers);

/**
 * @brief Shutdown gatekeeper system
 * @param ctx Gatekeeper context
 */
void gatekeeper_shutdown(GatekeeperContext* ctx);

/**
 * @brief Set strict security mode
 * @param ctx Gatekeeper context
 * @param strict Enable strict mode
 */
void gatekeeper_set_strict_mode(GatekeeperContext* ctx, bool strict);

/**
 * @brief Enable global audit logging
 * @param ctx Gatekeeper context
 * @param enabled Enable audit logging
 */
void gatekeeper_enable_audit(GatekeeperContext* ctx, bool enabled);

// ==================== Interface Registration ====================

/**
 * @brief Register a protected interface
 * @param ctx Gatekeeper context
 * @param function_name Function name
 * @param function_ptr Actual function pointer
 * @param required_level Required access level
 * @return True if registered successfully
 */
bool gatekeeper_register_interface(GatekeeperContext* ctx,
                                   const char *function_name,
                                   void *function_ptr,
                                   AccessLevel required_level);

/**
 * @brief Configure rate limiting for an interface
 * @param ctx Gatekeeper context
 * @param function_name Function name
 * @param config Rate limit configuration
 * @return True if configured successfully
 */
bool gatekeeper_configure_rate_limit(GatekeeperContext* ctx,
                                     const char *function_name,
                                     const RateLimitConfig* config);

/**
 * @brief Add input validation rules to an interface
 * @param ctx Gatekeeper context
 * @param function_name Function name
 * @param rules Array of validation rules
 * @param rule_count Number of rules
 * @return True if added successfully
 */
bool gatekeeper_add_validation_rules(GatekeeperContext* ctx,
                                     const char *function_name,
                                     const InputValidationRule* rules,
                                     size_t rule_count);

/**
 * @brief Unregister a protected interface
 * @param ctx Gatekeeper context
 * @param function_name Function name to unregister
 * @return True if unregistered successfully
 */
bool gatekeeper_unregister_interface(GatekeeperContext* ctx,
                                     const char *function_name);

// ==================== Access Control ====================

/**
 * @brief Check access for a function call
 * @param ctx Gatekeeper context
 * @param function_name Function being called
 * @param caller_id Caller identifier
 * @return Access result
 */
GatekeeperResult gatekeeper_check_access(GatekeeperContext* ctx,
    const char *function_name,
    const char *caller_id);

/**
 * @brief Validate input parameters
 * @param ctx Gatekeeper context
 * @param function_name Function name
 * @param params Array of parameter values
 * @param param_count Number of parameters
 * @return GATE_ALLOW if valid, GATE_DENY_INVALID_INPUT otherwise
 */
GatekeeperResult gatekeeper_validate_input(const GatekeeperContext* ctx,
    const char *function_name,
    const void **params,
    size_t param_count);

/**
 * @brief Execute protected function through gatekeeper
 * @param ctx Gatekeeper context
 * @param function_name Function to execute
 * @param caller_id Caller identifier
 * @param params Function parameters
 * @param param_count Number of parameters
 * @param result Output for function result
 * @return Gatekeeper result
 */
GatekeeperResult gatekeeper_execute(GatekeeperContext* ctx,
                                    const char *function_name,
                                    const char *caller_id,
                                    void **params,
                                    size_t param_count,
                                    void *result);

// ==================== Caller Management ====================

/**
 * @brief Register a caller
 * @param ctx Gatekeeper context
 * @param caller_id Caller identifier
 * @param access_level Caller's access level
 * @return True if registered successfully
 */
bool gatekeeper_register_caller(GatekeeperContext* ctx,
                                const char *caller_id,
                                AccessLevel access_level);

/**
 * @brief Authenticate a caller
 * @param ctx Gatekeeper context
 * @param caller_id Caller identifier
 * @param credentials Authentication credentials
 * @param cred_len Credentials length
 * @return True if authenticated
 */
bool gatekeeper_authenticate_caller(GatekeeperContext* ctx,
                                    const char *caller_id,
                                    const uint8_t *credentials,
                                    size_t cred_len);

/**
 * @brief Block a caller
 * @param ctx Gatekeeper context
 * @param caller_id Caller to block
 * @param duration_seconds Block duration (0 = permanent)
 * @return True if blocked successfully
 */
bool gatekeeper_block_caller(GatekeeperContext* ctx,
                             const char *caller_id,
                             uint32_t duration_seconds);

/**
 * @brief Unblock a caller
 * @param ctx Gatekeeper context
 * @param caller_id Caller to unblock
 * @return True if unblocked successfully
 */
bool gatekeeper_unblock_caller(GatekeeperContext* ctx,
                               const char *caller_id);

/**
 * @brief Get caller information
 * @param ctx Gatekeeper context
 * @param caller_id Caller identifier
 * @param info Output caller info
 * @return True if found
 */
bool gatekeeper_get_caller_info(const GatekeeperContext* ctx,
                                const char *caller_id,
                                CallerInfo* info);

// ==================== Statistics and Auditing ====================

/**
 * @brief Get interface statistics
 * @param ctx Gatekeeper context
 * @param function_name Function name
 * @param total_calls Output total calls
 * @param denied_calls Output denied calls
 * @return True if found
 */
bool gatekeeper_get_stats(const GatekeeperContext* ctx,
                          const char *function_name,
                          uint64_t *total_calls,
                          uint64_t *denied_calls);

/**
 * @brief Export audit log
 * @param ctx Gatekeeper context
 * @param output_path Path to output file
 * @param max_entries Maximum entries to export
 * @return True if successful
 */
bool gatekeeper_export_audit_log(const GatekeeperContext* ctx,
                                 const char *output_path,
                                 size_t max_entries);

/**
 * @brief Clear audit log
 * @param ctx Gatekeeper context
 */
void gatekeeper_clear_audit_log(GatekeeperContext* ctx);

// ==================== Utility Functions ====================

/**
 * @brief Get result description
 * @param result Gatekeeper result
 * @return Result description string
 */
const char *gatekeeper_result_string(GatekeeperResult result);

/**
 * @brief Get access level name
 * @param level Access level
 * @return Level name string
 */
const char *gatekeeper_access_level_string(AccessLevel level);

/**
 * @brief Reset rate limit counters
 * @param ctx Gatekeeper context
 * @param caller_id Caller to reset (NULL = all callers)
 */
void gatekeeper_reset_rate_limits(GatekeeperContext* ctx,
                                  const char *caller_id);

// ==================== Macro Helpers ====================

/**
 * @brief Macro to protect a function call
 * Usage: PROTECTED_CALL(ctx, "my_function", caller_id, result, my_function(arg1, arg2))
 */
#define PROTECTED_CALL(ctx, func_name, caller_id, out_result, call) \
  do { \
    GatekeeperResult _gate_result = gatekeeper_check_access(ctx, func_name, caller_id); \
    if (_gate_result == GATE_ALLOW) { \
      out_result = call; \
    } else { \
      out_result = (typeof(out_result))0; \
    } \
  } while(0)

#ifdef __cplusplus
}

#endif

#endif // INTERFACE_PROTECTION_H
