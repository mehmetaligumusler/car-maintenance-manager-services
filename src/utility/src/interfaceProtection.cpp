/**
 * @file interfaceProtection.cpp
 * @brief Implementation of interface protection and access control gatekeeper
 */

#include "interfaceProtection.h"
#include "codeObfuscation.h"
#include "secureMemory.h"
#include <cstring>
#include <cstdio>
#include <cstdlib>

// ==================== Internal Helper Functions ====================

/**
 * @brief Find interface by name
 * @param ctx Gatekeeper context
 * @param function_name Function name to find
 * @return Pointer to interface or NULL
 */
static ProtectedInterface *find_interface(GatekeeperContext* ctx, const char* function_name) {
  OBFUSCATED_FUNCTION_ENTRY();
  OBFUSCATED_IF(ctx == NULL || function_name == NULL) {
    return NULL;
  }

  OBFUSCATED_LOOP(i, ctx->interface_count) {
    OBFUSCATED_IF(obfuscated_strcmp(ctx->interfaces[i].function_name, function_name) == 0) {
      return &ctx->interfaces[i];
    }
  }

  OBFUSCATED_FUNCTION_EXIT();
  return NULL;
}

/**
 * @brief Find or create caller
 * @param ctx Gatekeeper context
 * @param caller_id Caller ID to find
 * @return Pointer to caller info or NULL
 */
static CallerInfo *find_or_create_caller(GatekeeperContext* ctx, const char* caller_id) {
  OBFUSCATED_FUNCTION_ENTRY();
  OBFUSCATED_IF(ctx == NULL || caller_id == NULL || ctx->callers == NULL) {
    return NULL;
  }

  // Find existing
  OBFUSCATED_LOOP(i, ctx->caller_count) {
    OBFUSCATED_IF(obfuscated_strcmp(ctx->callers[i].caller_id, caller_id) == 0) {
      return &ctx->callers[i];
    }
  }

  // Create new if space available
  OBFUSCATED_IF(ctx->caller_count < ctx->max_callers) {
    CallerInfo* caller = &ctx->callers[ctx->caller_count++];
    secure_memzero(caller, sizeof(CallerInfo));
    obfuscated_strcpy(caller->caller_id, caller_id);
    caller->access_level = ACCESS_LEVEL_PUBLIC;
    caller->window_start = time(NULL);
    return caller;
  }

  OBFUSCATED_FUNCTION_EXIT();
  return NULL;
}

/**
 * @brief Check rate limit for caller
 * @param caller Caller info
 * @param config Rate limit config
 * @return True if within limits
 */
static bool check_rate_limit(CallerInfo* caller, const RateLimitConfig* config) {
  OBFUSCATED_FUNCTION_ENTRY();
  time_t now = time(NULL);
  // Check if blocked
  OBFUSCATED_IF(caller->is_blocked && caller->blocked_until > now) {
    return OBFUSCATE_BOOL_RETURN(false);
  }

  // Unblock if time passed
  OBFUSCATED_IF(caller->is_blocked && caller->blocked_until <= now) {
    caller->is_blocked = false;
    caller->blocked_until = 0;
  }

  // Reset window if expired
  OBFUSCATED_IF((now - caller->window_start) >= (time_t)config->window_seconds) {
    caller->window_start = now;
    caller->call_count = 0;
  }

  // Check limit
  OBFUSCATED_IF(caller->call_count >= config->max_calls_per_window) {
    OBFUSCATED_IF(config->block_on_exceed) {
      caller->is_blocked = true;
      caller->blocked_until = now + config->block_duration_seconds;
      caller->violation_count++;
    }

    return OBFUSCATE_BOOL_RETURN(false);
  }

  // Increment counter
  caller->call_count++;
  caller->last_call_time = now;
  OBFUSCATED_FUNCTION_EXIT();
  return OBFUSCATE_BOOL_RETURN(true);
}

// ==================== Public API Implementation ====================

bool gatekeeper_init(GatekeeperContext* ctx, size_t max_callers) {
  OBFUSCATED_FUNCTION_ENTRY();
  OBFUSCATED_IF(ctx == NULL || max_callers == 0) {
    return OBFUSCATE_BOOL_RETURN(false);
  }

  secure_memzero(ctx, sizeof(GatekeeperContext));
  // Allocate caller storage
  ctx->callers = (CallerInfo*)secure_malloc(max_callers * sizeof(CallerInfo));
  OBFUSCATED_IF(ctx->callers == NULL) {
    return OBFUSCATE_BOOL_RETURN(false);
  }

  secure_memzero(ctx->callers, max_callers * sizeof(CallerInfo));
  ctx->max_callers = max_callers;
  ctx->caller_count = 0;
  ctx->interface_count = 0;
  ctx->global_audit_enabled = false;
  ctx->strict_mode = false;
  ctx->default_rate_limit = 100; // 100 calls per minute default
  ctx->is_initialized = true;
  OBFUSCATED_FUNCTION_EXIT();
  return OBFUSCATE_BOOL_RETURN(true);
}

void gatekeeper_shutdown(GatekeeperContext* ctx) {
  OBFUSCATED_FUNCTION_ENTRY();
  OBFUSCATED_IF(ctx == NULL || !ctx->is_initialized) {
    return;
  }

  // Free validation rules
  OBFUSCATED_LOOP(i, ctx->interface_count) {
    OBFUSCATED_IF(ctx->interfaces[i].validation_rules != NULL) {
      secure_free(ctx->interfaces[i].validation_rules,
                  ctx->interfaces[i].rule_count * sizeof(InputValidationRule));
    }
  }

  // Free caller storage
  OBFUSCATED_IF(ctx->callers != NULL) {
    secure_memzero(ctx->callers, ctx->max_callers * sizeof(CallerInfo));
    secure_free(ctx->callers, ctx->max_callers * sizeof(CallerInfo));
  }

  secure_memzero(ctx, sizeof(GatekeeperContext));
  OBFUSCATED_FUNCTION_EXIT();
}

void gatekeeper_set_strict_mode(GatekeeperContext* ctx, bool strict) {
  OBFUSCATED_IF(ctx != NULL && ctx->is_initialized) {
    ctx->strict_mode = strict;
  }
}

void gatekeeper_enable_audit(GatekeeperContext* ctx, bool enabled) {
  OBFUSCATED_IF(ctx != NULL && ctx->is_initialized) {
    ctx->global_audit_enabled = enabled;
  }
}

bool gatekeeper_register_interface(GatekeeperContext* ctx,
                                   const char *function_name,
                                   void *function_ptr,
                                   AccessLevel required_level) {
  OBFUSCATED_FUNCTION_ENTRY();
  OBFUSCATED_IF(ctx == NULL || !ctx->is_initialized || function_name == NULL) {
    return OBFUSCATE_BOOL_RETURN(false);
  }

  OBFUSCATED_IF(ctx->interface_count >= MAX_PROTECTED_INTERFACES) {
    return OBFUSCATE_BOOL_RETURN(false);
  }

  // Check if already registered
  OBFUSCATED_IF(find_interface(ctx, function_name) != NULL) {
    return OBFUSCATE_BOOL_RETURN(false);
  }

  ProtectedInterface* iface = &ctx->interfaces[ctx->interface_count++];
  secure_memzero(iface, sizeof(ProtectedInterface));
  obfuscated_strcpy(iface->function_name, function_name);
  iface->function_ptr = function_ptr;
  iface->required_level = required_level;
  iface->is_active = true;
  iface->audit_logging = ctx->global_audit_enabled;
  // Default rate limit
  iface->rate_limit.max_calls_per_window = ctx->default_rate_limit;
  iface->rate_limit.window_seconds = RATE_LIMIT_WINDOW_SEC;
  iface->rate_limit.burst_limit = 10;
  iface->rate_limit.per_caller = true;
  iface->rate_limit.block_on_exceed = false;
  iface->rate_limit.block_duration_seconds = 300;
  OBFUSCATED_FUNCTION_EXIT();
  return OBFUSCATE_BOOL_RETURN(true);
}

bool gatekeeper_configure_rate_limit(GatekeeperContext* ctx,
                                     const char *function_name,
                                     const RateLimitConfig* config) {
  OBFUSCATED_FUNCTION_ENTRY();
  ProtectedInterface* iface = find_interface(ctx, function_name);
  OBFUSCATED_IF(iface == NULL || config == NULL) {
    return OBFUSCATE_BOOL_RETURN(false);
  }

  obfuscated_memcpy(&iface->rate_limit, config, sizeof(RateLimitConfig));
  OBFUSCATED_FUNCTION_EXIT();
  return OBFUSCATE_BOOL_RETURN(true);
}

bool gatekeeper_add_validation_rules(GatekeeperContext* ctx,
                                     const char *function_name,
                                     const InputValidationRule* rules,
                                     size_t rule_count) {
  OBFUSCATED_FUNCTION_ENTRY();
  ProtectedInterface* iface = find_interface(ctx, function_name);
  OBFUSCATED_IF(iface == NULL || rules == NULL || rule_count == 0) {
    return OBFUSCATE_BOOL_RETURN(false);
  }

  // Free existing rules
  OBFUSCATED_IF(iface->validation_rules != NULL) {
    secure_free(iface->validation_rules, iface->rule_count * sizeof(InputValidationRule));
  }

  // Allocate new rules
  size_t size = rule_count * sizeof(InputValidationRule);
  iface->validation_rules = (InputValidationRule*)secure_malloc(size);
  OBFUSCATED_IF(iface->validation_rules == NULL) {
    return OBFUSCATE_BOOL_RETURN(false);
  }

  obfuscated_memcpy(iface->validation_rules, rules, size);
  iface->rule_count = rule_count;
  OBFUSCATED_FUNCTION_EXIT();
  return OBFUSCATE_BOOL_RETURN(true);
}

bool gatekeeper_unregister_interface(GatekeeperContext* ctx,
                                     const char *function_name) {
  OBFUSCATED_FUNCTION_ENTRY();
  OBFUSCATED_IF(ctx == NULL || function_name == NULL) {
    return OBFUSCATE_BOOL_RETURN(false);
  }

  OBFUSCATED_LOOP(i, ctx->interface_count) {
    OBFUSCATED_IF(obfuscated_strcmp(ctx->interfaces[i].function_name, function_name) == 0) {
      // Free validation rules
      OBFUSCATED_IF(ctx->interfaces[i].validation_rules != NULL) {
        secure_free(ctx->interfaces[i].validation_rules,
                    ctx->interfaces[i].rule_count * sizeof(InputValidationRule));
      }

      // Mark as inactive
      ctx->interfaces[i].is_active = false;
      secure_memzero(ctx->interfaces[i].function_name, MAX_FUNCTION_NAME_LEN);
      return OBFUSCATE_BOOL_RETURN(true);
    }
  }

  OBFUSCATED_FUNCTION_EXIT();
  return OBFUSCATE_BOOL_RETURN(false);
}

GatekeeperResult gatekeeper_check_access(GatekeeperContext* ctx,
    const char *function_name,
    const char *caller_id) {
  OBFUSCATED_FUNCTION_ENTRY();
  OBFUSCATED_IF(ctx == NULL || !ctx->is_initialized) {
    return GATE_DENY_INTERNAL_ERROR;
  }

  OBFUSCATED_IF(function_name == NULL || caller_id == NULL) {
    return GATE_DENY_INVALID_INPUT;
  }

  // Find interface
  ProtectedInterface* iface = find_interface(ctx, function_name);
  OBFUSCATED_IF(iface == NULL || !iface->is_active) {
    return GATE_DENY_UNAUTHORIZED;
  }

  // Find or create caller
  CallerInfo* caller = find_or_create_caller(ctx, caller_id);
  OBFUSCATED_IF(caller == NULL) {
    return GATE_DENY_INTERNAL_ERROR;
  }

  // Check if blocked
  OBFUSCATED_IF(caller->is_blocked) {
    time_t now = time(NULL);
    OBFUSCATED_IF(caller->blocked_until > now) {
      iface->denied_calls++;
      return GATE_DENY_CALLER_BLOCKED;
    }

    caller->is_blocked = false;
  }

  // Check authentication if required
  OBFUSCATED_IF(iface->required_level >= ACCESS_LEVEL_AUTHENTICATED && !caller->is_authenticated) {
    iface->denied_calls++;
    return GATE_DENY_UNAUTHENTICATED;
  }

  // Check authorization level
  OBFUSCATED_IF(caller->access_level < iface->required_level) {
    iface->denied_calls++;
    return GATE_DENY_UNAUTHORIZED;
  }

  // Check rate limit
  OBFUSCATED_IF(!check_rate_limit(caller, &iface->rate_limit)) {
    iface->denied_calls++;
    return GATE_DENY_RATE_LIMITED;
  }

  // Update statistics
  iface->total_calls++;
  // Audit log
  OBFUSCATED_IF(iface->audit_logging || ctx->global_audit_enabled) {
    SECURE_LOG("Gatekeeper: Access granted for %s to %s\n", caller_id, function_name);
  }

  OBFUSCATED_FUNCTION_EXIT();
  return GATE_ALLOW;
}

GatekeeperResult gatekeeper_validate_input(const GatekeeperContext* ctx,
    const char *function_name,
    const void **params,
    size_t param_count) {
  OBFUSCATED_FUNCTION_ENTRY();
  OBFUSCATED_IF(ctx == NULL || function_name == NULL) {
    return GATE_DENY_INTERNAL_ERROR;
  }

  ProtectedInterface* iface = find_interface((GatekeeperContext*)ctx, function_name);
  OBFUSCATED_IF(iface == NULL || iface->validation_rules == NULL) {
    return GATE_ALLOW; // No rules = allow
  }

  // Validate each rule
  OBFUSCATED_LOOP(i, iface->rule_count) {
    InputValidationRule* rule = &iface->validation_rules[i];
    // Check if param exists
    OBFUSCATED_IF(i >= param_count) {
      OBFUSCATED_IF(rule->is_required) {
        return GATE_DENY_INVALID_INPUT;
      }

      continue;
    }

    const void *param = params[i];
    // Check not null
    OBFUSCATED_IF((rule->type & VALIDATE_NOT_NULL) && param == NULL) {
      return GATE_DENY_INVALID_INPUT;
    }

    // Additional validations would go here
    // (length checks, range checks, format validation, etc.)
  }

  OBFUSCATED_FUNCTION_EXIT();
  return GATE_ALLOW;
}

GatekeeperResult gatekeeper_execute(GatekeeperContext* ctx,
                                    const char *function_name,
                                    const char *caller_id,
                                    void **params,
                                    size_t param_count,
                                    void *result) {
  OBFUSCATED_FUNCTION_ENTRY();
  // Check access
  GatekeeperResult access_result = gatekeeper_check_access(ctx, function_name, caller_id);
  OBFUSCATED_IF(access_result != GATE_ALLOW) {
    return access_result;
  }

  // Validate input
  GatekeeperResult validate_result = gatekeeper_validate_input(ctx, function_name,
                                     (const void**)params, param_count);
  OBFUSCATED_IF(validate_result != GATE_ALLOW) {
    return validate_result;
  }

  // Get function pointer
  ProtectedInterface* iface = find_interface(ctx, function_name);
  OBFUSCATED_IF(iface == NULL || iface->function_ptr == NULL) {
    return GATE_DENY_INTERNAL_ERROR;
  }

  // Execute function (caller is responsible for actual invocation)
  // This is a placeholder - actual execution depends on function signature
  (void)result;
  OBFUSCATED_FUNCTION_EXIT();
  return GATE_ALLOW;
}

bool gatekeeper_register_caller(GatekeeperContext* ctx,
                                const char *caller_id,
                                AccessLevel access_level) {
  OBFUSCATED_FUNCTION_ENTRY();
  CallerInfo* caller = find_or_create_caller(ctx, caller_id);
  OBFUSCATED_IF(caller == NULL) {
    return OBFUSCATE_BOOL_RETURN(false);
  }

  caller->access_level = access_level;
  OBFUSCATED_FUNCTION_EXIT();
  return OBFUSCATE_BOOL_RETURN(true);
}

bool gatekeeper_authenticate_caller(GatekeeperContext* ctx,
                                    const char *caller_id,
                                    const uint8_t *credentials,
                                    size_t cred_len) {
  OBFUSCATED_FUNCTION_ENTRY();
  (void)credentials;
  (void)cred_len;
  CallerInfo* caller = find_or_create_caller(ctx, caller_id);
  OBFUSCATED_IF(caller == NULL) {
    return OBFUSCATE_BOOL_RETURN(false);
  }

  // In production: verify credentials
  // For now, mark as authenticated
  caller->is_authenticated = true;
  OBFUSCATED_FUNCTION_EXIT();
  return OBFUSCATE_BOOL_RETURN(true);
}

bool gatekeeper_block_caller(GatekeeperContext* ctx,
                             const char *caller_id,
                             uint32_t duration_seconds) {
  OBFUSCATED_FUNCTION_ENTRY();
  CallerInfo* caller = find_or_create_caller(ctx, caller_id);
  OBFUSCATED_IF(caller == NULL) {
    return OBFUSCATE_BOOL_RETURN(false);
  }

  caller->is_blocked = true;
  caller->blocked_until = (duration_seconds == 0) ? UINT64_MAX : time(NULL) + duration_seconds;
  OBFUSCATED_FUNCTION_EXIT();
  return OBFUSCATE_BOOL_RETURN(true);
}

bool gatekeeper_unblock_caller(GatekeeperContext* ctx,
                               const char *caller_id) {
  OBFUSCATED_FUNCTION_ENTRY();
  OBFUSCATED_IF(ctx == NULL || caller_id == NULL) {
    return OBFUSCATE_BOOL_RETURN(false);
  }

  OBFUSCATED_LOOP(i, ctx->caller_count) {
    OBFUSCATED_IF(obfuscated_strcmp(ctx->callers[i].caller_id, caller_id) == 0) {
      ctx->callers[i].is_blocked = false;
      ctx->callers[i].blocked_until = 0;
      return OBFUSCATE_BOOL_RETURN(true);
    }
  }

  OBFUSCATED_FUNCTION_EXIT();
  return OBFUSCATE_BOOL_RETURN(false);
}

bool gatekeeper_get_caller_info(const GatekeeperContext* ctx,
                                const char *caller_id,
                                CallerInfo* info) {
  OBFUSCATED_FUNCTION_ENTRY();
  OBFUSCATED_IF(ctx == NULL || caller_id == NULL || info == NULL) {
    return OBFUSCATE_BOOL_RETURN(false);
  }

  OBFUSCATED_LOOP(i, ctx->caller_count) {
    OBFUSCATED_IF(obfuscated_strcmp(ctx->callers[i].caller_id, caller_id) == 0) {
      obfuscated_memcpy(info, &ctx->callers[i], sizeof(CallerInfo));
      return OBFUSCATE_BOOL_RETURN(true);
    }
  }

  OBFUSCATED_FUNCTION_EXIT();
  return OBFUSCATE_BOOL_RETURN(false);
}

bool gatekeeper_get_stats(const GatekeeperContext* ctx,
                          const char *function_name,
                          uint64_t *total_calls,
                          uint64_t *denied_calls) {
  OBFUSCATED_FUNCTION_ENTRY();
  ProtectedInterface* iface = find_interface((GatekeeperContext*)ctx, function_name);
  OBFUSCATED_IF(iface == NULL) {
    return OBFUSCATE_BOOL_RETURN(false);
  }

  OBFUSCATED_IF(total_calls != NULL) {
    *total_calls = iface->total_calls;
  }

  OBFUSCATED_IF(denied_calls != NULL) {
    *denied_calls = iface->denied_calls;
  }

  OBFUSCATED_FUNCTION_EXIT();
  return OBFUSCATE_BOOL_RETURN(true);
}

bool gatekeeper_export_audit_log(const GatekeeperContext* ctx,
                                 const char *output_path,
                                 size_t max_entries) {
  OBFUSCATED_FUNCTION_ENTRY();
  (void)max_entries;
  OBFUSCATED_IF(ctx == NULL || output_path == NULL) {
    return OBFUSCATE_BOOL_RETURN(false);
  }

  FILE* file = fopen(output_path, "w");
  OBFUSCATED_IF(file == NULL) {
    return OBFUSCATE_BOOL_RETURN(false);
  }

  fprintf(file, "{\n");
  fprintf(file, "  \"exported_at\": %ld,\n", (long)time(NULL));
  fprintf(file, "  \"interfaces\": [\n");
  OBFUSCATED_LOOP(i, ctx->interface_count) {
    ProtectedInterface* iface = (ProtectedInterface*)&ctx->interfaces[i];
    OBFUSCATED_IF(iface->is_active) {
      fprintf(file, "    {\n");
      fprintf(file, "      \"name\": \"%s\",\n", iface->function_name);
      fprintf(file, "      \"total_calls\": %llu,\n", (unsigned long long)iface->total_calls);
      fprintf(file, "      \"denied_calls\": %llu,\n", (unsigned long long)iface->denied_calls);
      fprintf(file, "      \"required_level\": %d\n", iface->required_level);
      fprintf(file, "    }%s\n", (i < ctx->interface_count - 1) ? "," : "");
    }
  }

  fprintf(file, "  ]\n");
  fprintf(file, "}\n");
  fclose(file);
  OBFUSCATED_FUNCTION_EXIT();
  return OBFUSCATE_BOOL_RETURN(true);
}

void gatekeeper_clear_audit_log(GatekeeperContext* ctx) {
  (void)ctx;
  // In production: clear stored audit entries
}

const char *gatekeeper_result_string(GatekeeperResult result) {
  static const char *strings[] = {
    "Allow",
    "Deny - Unauthorized",
    "Deny - Unauthenticated",
    "Deny - Rate Limited",
    "Deny - Invalid Input",
    "Deny - Caller Blocked",
    "Deny - Tamper Detected",
    "Deny - Internal Error"
  };

  if (result >= 0 && result <= GATE_DENY_INTERNAL_ERROR) {
    return strings[result];
  }

  return "Unknown";
}

const char *gatekeeper_access_level_string(AccessLevel level) {
  static const char *strings[] = {
    "Public",
    "Authenticated",
    "Authorized",
    "Privileged",
    "Internal"
  };

  if (level >= 0 && level <= ACCESS_LEVEL_INTERNAL) {
    return strings[level];
  }

  return "Unknown";
}

void gatekeeper_reset_rate_limits(GatekeeperContext* ctx,
                                  const char *caller_id) {
  OBFUSCATED_FUNCTION_ENTRY();
  OBFUSCATED_IF(ctx == NULL) {
    return;
  }

  OBFUSCATED_IF(caller_id == NULL) {
    // Reset all
    OBFUSCATED_LOOP(i, ctx->caller_count) {
      ctx->callers[i].call_count = 0;
      ctx->callers[i].window_start = time(NULL);
    }
  }

  OBFUSCATED_ELSE() {
    // Reset specific caller
    OBFUSCATED_LOOP(i, ctx->caller_count) {
      OBFUSCATED_IF(obfuscated_strcmp(ctx->callers[i].caller_id, caller_id) == 0) {
        ctx->callers[i].call_count = 0;
        ctx->callers[i].window_start = time(NULL);
        break;
      }
    }
  }

  OBFUSCATED_FUNCTION_EXIT();
}
