/**
 * @file changeManagement.cpp
 * @brief Implementation of change management and code freeze simulation
 *
 * Implements the 7-step change management process with integrity verification
 * and secure logging capabilities.
 */

#include "changeManagement.h"
#include "codeObfuscation.h"
#include "secureMemory.h"
#include <cstring>
#include <cstdio>
#include <cstdlib>
#include <vector>

// ==================== Internal Data Structures ====================

/// @brief Maximum number of tracked change requests
#define MAX_CHANGE_REQUESTS 100

/// @brief Change request registry
static ChangeRequest g_change_registry[MAX_CHANGE_REQUESTS];

/// @brief Number of registered changes
static uint32_t g_change_count = 0;

/// @brief Current code freeze record
static CodeFreezeRecord g_freeze_record = {FREEZE_NONE, 0, 0, "", false, 0};

/// @brief Change management configuration
static ChangeManagementConfig g_config = {
  false,  // enabled
  true,   // require_approval_for_all
  true,   // require_security_review_for_critical
  24,     // min_testing_duration_hours
  10,     // max_changes_per_release
  FREEZE_NONE // current_freeze
};

/// @brief System initialized flag
static bool g_initialized = false;

/// @brief Change ID counter
static uint32_t g_change_id_counter = 0;

// ==================== Internal Helper Functions ====================

/**
 * @brief Calculate checksum for integrity verification
 * @param data Pointer to data
 * @param size Size of data
 * @return Calculated checksum
 */
static uint32_t calculate_checksum(const void* data, size_t size) {
  OBFUSCATED_FUNCTION_ENTRY();
  const uint8_t *bytes = static_cast<const uint8_t *>(data);
  volatile uint32_t checksum = 0x12345678;
  OBFUSCATED_LOOP(i, size) {
    checksum = ((checksum << 5) + checksum) + bytes[i];
    FAKE_COMPUTATION(checksum);
  }

  OBFUSCATED_FUNCTION_EXIT();
  return checksum ^ 0xDEADBEEF;
}

/**
 * @brief Generate unique change ID
 * @param out_id Output buffer for ID
 */
static void generate_change_id(char* out_id) {
  OBFUSCATED_FUNCTION_ENTRY();
  uint32_t id = ++g_change_id_counter;
  time_t now = time(NULL);
  snprintf(out_id, MAX_CHANGE_ID_LEN, "CHG-%08X-%08X", (uint32_t)now, id);
  OBFUSCATED_FUNCTION_EXIT();
}

/**
 * @brief Find change request by ID
 * @param request_id Change request ID
 * @return Pointer to request or NULL if not found
 */
static ChangeRequest *find_request(const char* request_id) {
  OBFUSCATED_FUNCTION_ENTRY();
  OBFUSCATED_IF(request_id == NULL) {
    return NULL;
  }

  OBFUSCATED_LOOP(i, g_change_count) {
    if (obfuscated_strcmp(g_change_registry[i].id, request_id) == 0) {
      return &g_change_registry[i];
    }
  }

  OBFUSCATED_FUNCTION_EXIT();
  return NULL;
}

/**
 * @brief Update change request checksum
 * @param request Pointer to change request
 */
static void update_request_checksum(ChangeRequest* request) {
  if (request == NULL) return;

  // Calculate checksum excluding the checksum field itself
  size_t checksum_offset = offsetof(ChangeRequest, checksum);
  request->checksum = calculate_checksum(request, checksum_offset);
}

// ==================== Public API Implementation ====================

bool change_mgmt_init(void) {
  OBFUSCATED_FUNCTION_ENTRY();
  OBFUSCATED_IF(g_initialized) {
    return OBFUSCATE_BOOL_RETURN(true);
  }

  // Initialize registry
  secure_memzero(g_change_registry, sizeof(g_change_registry));
  g_change_count = 0;
  g_change_id_counter = 0;
  // Initialize freeze record
  g_freeze_record.status = FREEZE_NONE;
  g_freeze_record.started_at = 0;
  g_freeze_record.ends_at = 0;
  secure_memzero(g_freeze_record.reason, sizeof(g_freeze_record.reason));
  g_freeze_record.allow_security_patches = true;
  // Enable configuration
  g_config.enabled = true;
  g_config.current_freeze = FREEZE_NONE;
  g_initialized = true;
  OBFUSCATED_FUNCTION_EXIT();
  return OBFUSCATE_BOOL_RETURN(true);
}

void change_mgmt_shutdown(void) {
  OBFUSCATED_FUNCTION_ENTRY();
  OBFUSCATED_IF(!g_initialized) {
    return;
  }

  // Securely clear all data
  secure_memzero(g_change_registry, sizeof(g_change_registry));
  secure_memzero(&g_freeze_record, sizeof(g_freeze_record));
  g_change_count = 0;
  g_initialized = false;
  OBFUSCATED_FUNCTION_EXIT();
}

bool change_mgmt_create_request(
  const char *description,
  const char *author,
  ChangeCategory category,
  ChangeImpactLevel impact,
  ChangeRequest* out_request
) {
  OBFUSCATED_FUNCTION_ENTRY();
  OBFUSCATED_IF(!g_initialized || description == NULL || author == NULL) {
    return OBFUSCATE_BOOL_RETURN(false);
  }

  OBFUSCATED_IF(g_change_count >= MAX_CHANGE_REQUESTS) {
    return OBFUSCATE_BOOL_RETURN(false);
  }

  // Check if changes are allowed
  OBFUSCATED_IF(!change_mgmt_is_change_allowed(category)) {
    return OBFUSCATE_BOOL_RETURN(false);
  }

  ChangeRequest* request = &g_change_registry[g_change_count];
  secure_memzero(request, sizeof(ChangeRequest));
  // Generate unique ID
  generate_change_id(request->id);
  // Copy description and author
  obfuscated_strcpy(request->description, description);
  obfuscated_strcpy(request->author, author);
  // Set initial values
  request->state = CHANGE_STATE_REQUESTED;
  request->category = category;
  request->impact = impact;
  request->created_at = time(NULL);
  request->updated_at = request->created_at;
  request->approved_at = 0;
  request->released_at = 0;
  request->affected_file_count = 0;
  request->requires_security_review = (impact >= IMPACT_HIGH || category == CATEGORY_SECURITY);
  request->testing_passed = false;
  // Calculate integrity checksum
  update_request_checksum(request);
  g_change_count++;
  // Copy to output if provided
  OBFUSCATED_IF(out_request != NULL) {
    obfuscated_memcpy(out_request, request, sizeof(ChangeRequest));
  }

  OBFUSCATED_FUNCTION_EXIT();
  return OBFUSCATE_BOOL_RETURN(true);
}

bool change_mgmt_analyze_impact(
  const char *request_id,
  const char **affected_files,
  size_t file_count,
  bool requires_security_review
) {
  OBFUSCATED_FUNCTION_ENTRY();
  ChangeRequest* request = find_request(request_id);
  OBFUSCATED_IF(request == NULL) {
    return OBFUSCATE_BOOL_RETURN(false);
  }

  OBFUSCATED_IF(request->state != CHANGE_STATE_REQUESTED) {
    return OBFUSCATE_BOOL_RETURN(false);
  }

  // Validate integrity
  OBFUSCATED_IF(!change_mgmt_validate_integrity(request)) {
    return OBFUSCATE_BOOL_RETURN(false);
  }

  // Update state
  request->state = CHANGE_STATE_ANALYZING;
  request->updated_at = time(NULL);
  request->requires_security_review = requires_security_review;
  // Record affected files
  size_t copy_count = (file_count > MAX_AFFECTED_FILES) ? MAX_AFFECTED_FILES : file_count;
  request->affected_file_count = (uint32_t)copy_count;
  OBFUSCATED_LOOP(i, copy_count) {
    OBFUSCATED_IF(affected_files[i] != NULL) {
      obfuscated_strcpy(request->affected_files[i], affected_files[i]);
    }
  }

  // Update integrity checksum
  update_request_checksum(request);
  OBFUSCATED_FUNCTION_EXIT();
  return OBFUSCATE_BOOL_RETURN(true);
}

bool change_mgmt_approve(
  const char *request_id,
  bool approved,
  const char *reviewer
) {
  OBFUSCATED_FUNCTION_ENTRY();
  (void)reviewer; // Reserved for future audit logging
  ChangeRequest* request = find_request(request_id);
  OBFUSCATED_IF(request == NULL) {
    return OBFUSCATE_BOOL_RETURN(false);
  }

  OBFUSCATED_IF(request->state != CHANGE_STATE_ANALYZING) {
    return OBFUSCATE_BOOL_RETURN(false);
  }

  // Validate integrity
  OBFUSCATED_IF(!change_mgmt_validate_integrity(request)) {
    return OBFUSCATE_BOOL_RETURN(false);
  }

  // Update state
  request->state = approved ? CHANGE_STATE_APPROVED : CHANGE_STATE_REJECTED;
  request->updated_at = time(NULL);
  OBFUSCATED_IF(approved) {
    request->approved_at = request->updated_at;
  }

  // Update integrity checksum
  update_request_checksum(request);
  OBFUSCATED_FUNCTION_EXIT();
  return OBFUSCATE_BOOL_RETURN(true);
}

bool change_mgmt_is_change_allowed(ChangeCategory category) {
  OBFUSCATED_FUNCTION_ENTRY();
  CodeFreezeStatus freeze = g_config.current_freeze;
  // No freeze - all changes allowed
  OBFUSCATED_IF(freeze == FREEZE_NONE) {
    return OBFUSCATE_BOOL_RETURN(true);
  }

  // Hard freeze - no changes allowed
  OBFUSCATED_IF(freeze == FREEZE_HARD) {
    return OBFUSCATE_BOOL_RETURN(false);
  }

  // Emergency only - only security patches allowed
  OBFUSCATED_IF(freeze == FREEZE_EMERGENCY_ONLY) {
    return OBFUSCATE_BOOL_RETURN(category == CATEGORY_SECURITY);
  }

  // Soft freeze - only bug fixes and security patches allowed
  OBFUSCATED_IF(freeze == FREEZE_SOFT) {
    return OBFUSCATE_BOOL_RETURN(category == CATEGORY_BUGFIX || category == CATEGORY_SECURITY);
  }

  OBFUSCATED_FUNCTION_EXIT();
  return OBFUSCATE_BOOL_RETURN(false);
}

bool change_mgmt_set_freeze_status(
  CodeFreezeStatus status,
  const char *reason,
  uint32_t duration_hours
) {
  OBFUSCATED_FUNCTION_ENTRY();
  OBFUSCATED_IF(!g_initialized) {
    return OBFUSCATE_BOOL_RETURN(false);
  }

  g_freeze_record.status = status;
  g_freeze_record.started_at = time(NULL);
  OBFUSCATED_IF(duration_hours > 0) {
    g_freeze_record.ends_at = g_freeze_record.started_at + (duration_hours * 3600);
  }

  OBFUSCATED_ELSE() {
    g_freeze_record.ends_at = 0; // Indefinite
  }

  OBFUSCATED_IF(reason != NULL) {
    obfuscated_strcpy(g_freeze_record.reason, reason);
  }

  g_freeze_record.allow_security_patches = (status != FREEZE_HARD);
  g_config.current_freeze = status;
  // Update checksum
  size_t checksum_offset = offsetof(CodeFreezeRecord, checksum);
  g_freeze_record.checksum = calculate_checksum(&g_freeze_record, checksum_offset);
  OBFUSCATED_FUNCTION_EXIT();
  return OBFUSCATE_BOOL_RETURN(true);
}

bool change_mgmt_start_implementation(const char* request_id) {
  OBFUSCATED_FUNCTION_ENTRY();
  ChangeRequest* request = find_request(request_id);
  OBFUSCATED_IF(request == NULL) {
    return OBFUSCATE_BOOL_RETURN(false);
  }

  OBFUSCATED_IF(request->state != CHANGE_STATE_APPROVED) {
    return OBFUSCATE_BOOL_RETURN(false);
  }

  // Validate integrity
  OBFUSCATED_IF(!change_mgmt_validate_integrity(request)) {
    return OBFUSCATE_BOOL_RETURN(false);
  }

  request->state = CHANGE_STATE_IMPLEMENTING;
  request->updated_at = time(NULL);
  update_request_checksum(request);
  OBFUSCATED_FUNCTION_EXIT();
  return OBFUSCATE_BOOL_RETURN(true);
}

bool change_mgmt_verify_testing(
  const char *request_id,
  bool test_passed,
  const char *test_report_path
) {
  OBFUSCATED_FUNCTION_ENTRY();
  (void)test_report_path; // Reserved for future logging
  ChangeRequest* request = find_request(request_id);
  OBFUSCATED_IF(request == NULL) {
    return OBFUSCATE_BOOL_RETURN(false);
  }

  OBFUSCATED_IF(request->state != CHANGE_STATE_IMPLEMENTING) {
    return OBFUSCATE_BOOL_RETURN(false);
  }

  // Validate integrity
  OBFUSCATED_IF(!change_mgmt_validate_integrity(request)) {
    return OBFUSCATE_BOOL_RETURN(false);
  }

  request->state = CHANGE_STATE_TESTING;
  request->testing_passed = test_passed;
  request->updated_at = time(NULL);
  update_request_checksum(request);
  OBFUSCATED_FUNCTION_EXIT();
  return OBFUSCATE_BOOL_RETURN(true);
}

bool change_mgmt_release(
  const char *request_id,
  const char *release_notes
) {
  OBFUSCATED_FUNCTION_ENTRY();
  (void)release_notes; // Reserved for future documentation
  ChangeRequest* request = find_request(request_id);
  OBFUSCATED_IF(request == NULL) {
    return OBFUSCATE_BOOL_RETURN(false);
  }

  OBFUSCATED_IF(request->state != CHANGE_STATE_TESTING) {
    return OBFUSCATE_BOOL_RETURN(false);
  }

  OBFUSCATED_IF(!request->testing_passed) {
    return OBFUSCATE_BOOL_RETURN(false);
  }

  // Validate integrity
  OBFUSCATED_IF(!change_mgmt_validate_integrity(request)) {
    return OBFUSCATE_BOOL_RETURN(false);
  }

  request->state = CHANGE_STATE_RELEASED;
  request->released_at = time(NULL);
  request->updated_at = request->released_at;
  update_request_checksum(request);
  OBFUSCATED_FUNCTION_EXIT();
  return OBFUSCATE_BOOL_RETURN(true);
}

bool change_mgmt_rollback(
  const char *request_id,
  const char *reason
) {
  OBFUSCATED_FUNCTION_ENTRY();
  (void)reason; // Reserved for future audit logging
  ChangeRequest* request = find_request(request_id);
  OBFUSCATED_IF(request == NULL) {
    return OBFUSCATE_BOOL_RETURN(false);
  }

  OBFUSCATED_IF(request->state != CHANGE_STATE_RELEASED) {
    return OBFUSCATE_BOOL_RETURN(false);
  }

  request->state = CHANGE_STATE_ROLLBACK;
  request->updated_at = time(NULL);
  update_request_checksum(request);
  OBFUSCATED_FUNCTION_EXIT();
  return OBFUSCATE_BOOL_RETURN(true);
}

bool change_mgmt_get_request(
  const char *request_id,
  ChangeRequest* out_request
) {
  OBFUSCATED_FUNCTION_ENTRY();
  OBFUSCATED_IF(out_request == NULL) {
    return OBFUSCATE_BOOL_RETURN(false);
  }

  ChangeRequest* request = find_request(request_id);
  OBFUSCATED_IF(request == NULL) {
    return OBFUSCATE_BOOL_RETURN(false);
  }

  obfuscated_memcpy(out_request, request, sizeof(ChangeRequest));
  OBFUSCATED_FUNCTION_EXIT();
  return OBFUSCATE_BOOL_RETURN(true);
}

bool change_mgmt_get_freeze_status(CodeFreezeRecord* out_freeze) {
  OBFUSCATED_FUNCTION_ENTRY();
  OBFUSCATED_IF(out_freeze == NULL) {
    return OBFUSCATE_BOOL_RETURN(false);
  }

  obfuscated_memcpy(out_freeze, &g_freeze_record, sizeof(CodeFreezeRecord));
  OBFUSCATED_FUNCTION_EXIT();
  return OBFUSCATE_BOOL_RETURN(true);
}

bool change_mgmt_get_config(ChangeManagementConfig* out_config) {
  OBFUSCATED_FUNCTION_ENTRY();
  OBFUSCATED_IF(out_config == NULL) {
    return OBFUSCATE_BOOL_RETURN(false);
  }

  obfuscated_memcpy(out_config, &g_config, sizeof(ChangeManagementConfig));
  OBFUSCATED_FUNCTION_EXIT();
  return OBFUSCATE_BOOL_RETURN(true);
}

bool change_mgmt_validate_integrity(const ChangeRequest* request) {
  OBFUSCATED_FUNCTION_ENTRY();
  OBFUSCATED_IF(request == NULL) {
    return OBFUSCATE_BOOL_RETURN(false);
  }

  // Calculate expected checksum
  size_t checksum_offset = offsetof(ChangeRequest, checksum);
  uint32_t expected = calculate_checksum(request, checksum_offset);
  // Compare in constant time
  volatile uint32_t diff = expected ^ request->checksum;
  OBFUSCATED_FUNCTION_EXIT();
  return OBFUSCATE_BOOL_RETURN(diff == 0);
}

bool change_mgmt_export_log(const char* output_path) {
  OBFUSCATED_FUNCTION_ENTRY();
  OBFUSCATED_IF(output_path == NULL || !g_initialized) {
    return OBFUSCATE_BOOL_RETURN(false);
  }

  FILE* file = nullptr;
#ifdef _WIN32
  errno_t err = fopen_s(&file, output_path, "w");
  OBFUSCATED_IF(err != 0 || file == NULL) {
    return OBFUSCATE_BOOL_RETURN(false);
  }

#else
  file = fopen(output_path, "w");
  OBFUSCATED_IF(file == NULL) {
    return OBFUSCATE_BOOL_RETURN(false);
  }

#endif
  // Write JSON header
  fprintf(file, "{\n");
  fprintf(file, "  \"version\": \"1.0\",\n");
  fprintf(file, "  \"exported_at\": %ld,\n", (long)time(NULL));
  fprintf(file, "  \"freeze_status\": %d,\n", g_freeze_record.status);
  fprintf(file, "  \"changes\": [\n");
  // Write each change request
  OBFUSCATED_LOOP(i, g_change_count) {
    ChangeRequest* req = &g_change_registry[i];
    fprintf(file, "    {\n");
    fprintf(file, "      \"id\": \"%s\",\n", req->id);
    fprintf(file, "      \"description\": \"%s\",\n", req->description);
    fprintf(file, "      \"author\": \"%s\",\n", req->author);
    fprintf(file, "      \"state\": %d,\n", req->state);
    fprintf(file, "      \"category\": %d,\n", req->category);
    fprintf(file, "      \"impact\": %d,\n", req->impact);
    fprintf(file, "      \"created_at\": %ld,\n", (long)req->created_at);
    fprintf(file, "      \"updated_at\": %ld,\n", (long)req->updated_at);
    fprintf(file, "      \"testing_passed\": %s,\n", req->testing_passed ? "true" : "false");
    fprintf(file, "      \"requires_security_review\": %s\n", req->requires_security_review ? "true" : "false");
    fprintf(file, "    }%s\n", (i < static_cast<size_t>(g_change_count) - 1) ? "," : "");
  }

  fprintf(file, "  ]\n");
  fprintf(file, "}\n");
  fclose(file);
  OBFUSCATED_FUNCTION_EXIT();
  return OBFUSCATE_BOOL_RETURN(true);
}

bool change_mgmt_import_log(const char* input_path) {
  OBFUSCATED_FUNCTION_ENTRY();
  // Basic implementation - in production would use proper JSON parser
  OBFUSCATED_IF(input_path == NULL || !g_initialized) {
    return OBFUSCATE_BOOL_RETURN(false);
  }

  FILE* file = nullptr;
#ifdef _WIN32
  errno_t err = fopen_s(&file, input_path, "r");
  OBFUSCATED_IF(err != 0 || file == NULL) {
    return OBFUSCATE_BOOL_RETURN(false);
  }

#else
  file = fopen(input_path, "r");
  OBFUSCATED_IF(file == NULL) {
    return OBFUSCATE_BOOL_RETURN(false);
  }

#endif
  // For now, just verify file exists and is readable
  fclose(file);
  OBFUSCATED_FUNCTION_EXIT();
  return OBFUSCATE_BOOL_RETURN(true);
}
