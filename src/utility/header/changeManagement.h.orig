/**
 * @file changeManagement.h
 * @brief Change management and code freeze simulation for secure development
 *
 * This module provides technical implementations for the 7-step change
 * management process required by CEN429 checklist:
 * - Process 1: Request & Registration
 * - Process 2: Impact Analysis
 * - Process 3: Approval
 * - Process 4: Code Freeze Status
 * - Process 5: Implementation Tracking
 * - Process 6: Testing Verification
 * - Process 7: Release & Documentation
 */

#ifndef CHANGE_MANAGEMENT_H
#define CHANGE_MANAGEMENT_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <time.h>

#ifdef __cplusplus
extern "C" {
#endif

// ==================== Change Request States ====================

/// @enum ChangeState
/// @brief States for change request lifecycle
typedef enum {
  CHANGE_STATE_REQUESTED = 0,     ///< Initial request submitted
  CHANGE_STATE_ANALYZING = 1,     ///< Impact analysis in progress
  CHANGE_STATE_APPROVED = 2,      ///< Change approved
  CHANGE_STATE_REJECTED = 3,      ///< Change rejected
  CHANGE_STATE_IMPLEMENTING = 4,  ///< Implementation in progress
  CHANGE_STATE_TESTING = 5,       ///< Testing in progress
  CHANGE_STATE_RELEASED = 6,      ///< Released to production
  CHANGE_STATE_ROLLBACK = 7       ///< Rollback initiated
} ChangeState;

/// @enum CodeFreezeStatus
/// @brief Code freeze status levels
typedef enum {
  FREEZE_NONE = 0,          ///< No freeze, development allowed
  FREEZE_SOFT = 1,          ///< Soft freeze, only bug fixes allowed
  FREEZE_HARD = 2,          ///< Hard freeze, no changes allowed
  FREEZE_EMERGENCY_ONLY = 3 ///< Emergency patches only
} CodeFreezeStatus;

/// @enum ChangeImpactLevel
/// @brief Impact level of a change
typedef enum {
  IMPACT_LOW = 0,      ///< Low impact, minimal testing required
  IMPACT_MEDIUM = 1,   ///< Medium impact, standard testing
  IMPACT_HIGH = 2,     ///< High impact, extensive testing
  IMPACT_CRITICAL = 3  ///< Critical impact, full regression
} ChangeImpactLevel;

/// @enum ChangeCategory
/// @brief Category of the change
typedef enum {
  CATEGORY_FEATURE = 0,       ///< New feature
  CATEGORY_BUGFIX = 1,        ///< Bug fix
  CATEGORY_SECURITY = 2,      ///< Security patch
  CATEGORY_PERFORMANCE = 3,   ///< Performance optimization
  CATEGORY_REFACTOR = 4,      ///< Code refactoring
  CATEGORY_DOCUMENTATION = 5  ///< Documentation update
} ChangeCategory;

// ==================== Data Structures ====================

/// @def MAX_CHANGE_ID_LEN
/// @brief Maximum length of change ID
#define MAX_CHANGE_ID_LEN 32

/// @def MAX_DESCRIPTION_LEN
/// @brief Maximum length of description
#define MAX_DESCRIPTION_LEN 256

/// @def MAX_AUTHOR_LEN
/// @brief Maximum length of author name
#define MAX_AUTHOR_LEN 64

/// @def MAX_AFFECTED_FILES
/// @brief Maximum number of affected files
#define MAX_AFFECTED_FILES 50

/// @def MAX_FILE_PATH_LEN
/// @brief Maximum length of file path
#define MAX_FILE_PATH_LEN 256

/// @struct ChangeRequest
/// @brief Represents a change request in the system
typedef struct {
  char id[MAX_CHANGE_ID_LEN];                 ///< Unique change ID
  char description[MAX_DESCRIPTION_LEN];       ///< Change description
  char author[MAX_AUTHOR_LEN];                 ///< Author of the change
  ChangeState state;                           ///< Current state
  ChangeCategory category;                     ///< Change category
  ChangeImpactLevel impact;                    ///< Impact level
  time_t created_at;                           ///< Creation timestamp
  time_t updated_at;                           ///< Last update timestamp
  time_t approved_at;                          ///< Approval timestamp (if approved)
  time_t released_at;                          ///< Release timestamp (if released)
  uint32_t affected_file_count;                ///< Number of affected files
  char affected_files[MAX_AFFECTED_FILES][MAX_FILE_PATH_LEN]; ///< List of affected files
  bool requires_security_review;               ///< Security review required flag
  bool testing_passed;                         ///< Testing verification flag
  uint32_t checksum;                           ///< Integrity checksum
} ChangeRequest;

/// @struct CodeFreezeRecord
/// @brief Represents a code freeze period
typedef struct {
  CodeFreezeStatus status;       ///< Current freeze status
  time_t started_at;             ///< Freeze start time
  time_t ends_at;                ///< Freeze end time
  char reason[MAX_DESCRIPTION_LEN]; ///< Reason for freeze
  bool allow_security_patches;   ///< Allow security patches during freeze
  uint32_t checksum;             ///< Integrity checksum
} CodeFreezeRecord;

/// @struct ChangeManagementConfig
/// @brief Configuration for change management system
typedef struct {
  bool enabled;                           ///< System enabled flag
  bool require_approval_for_all;          ///< Require approval for all changes
  bool require_security_review_for_critical; ///< Security review for critical changes
  uint32_t min_testing_duration_hours;    ///< Minimum testing duration
  uint32_t max_changes_per_release;       ///< Maximum changes per release
  CodeFreezeStatus current_freeze;        ///< Current freeze status
} ChangeManagementConfig;

// ==================== Process Functions ====================

/**
 * @brief Initialize the change management system
 * @return True if successful, false on error
 */
bool change_mgmt_init(void);

/**
 * @brief Shutdown the change management system
 */
void change_mgmt_shutdown(void);

/**
 * @brief Process 1: Create and register a new change request
 * @param description Description of the change
 * @param author Author name
 * @param category Change category
 * @param impact Expected impact level
 * @param out_request Output pointer for created request
 * @return True if successful, false on error
 */
bool change_mgmt_create_request(
  const char *description,
  const char *author,
  ChangeCategory category,
  ChangeImpactLevel impact,
  ChangeRequest* out_request
);

/**
 * @brief Process 2: Perform impact analysis on a change request
 * @param request_id Change request ID
 * @param affected_files Array of affected file paths
 * @param file_count Number of affected files
 * @param requires_security_review Whether security review is required
 * @return True if analysis completed, false on error
 */
bool change_mgmt_analyze_impact(
  const char *request_id,
  const char **affected_files,
  size_t file_count,
  bool requires_security_review
);

/**
 * @brief Process 3: Approve or reject a change request
 * @param request_id Change request ID
 * @param approved True to approve, false to reject
 * @param reviewer Reviewer name
 * @return True if successful, false on error
 */
bool change_mgmt_approve(
  const char *request_id,
  bool approved,
  const char *reviewer
);

/**
 * @brief Process 4: Check if changes are allowed under current code freeze
 * @param category Change category
 * @return True if changes allowed, false if frozen
 */
bool change_mgmt_is_change_allowed(ChangeCategory category);

/**
 * @brief Process 4: Set code freeze status
 * @param status New freeze status
 * @param reason Reason for freeze
 * @param duration_hours Duration in hours (0 for indefinite)
 * @return True if successful, false on error
 */
bool change_mgmt_set_freeze_status(
  CodeFreezeStatus status,
  const char *reason,
  uint32_t duration_hours
);

/**
 * @brief Process 5: Mark change as being implemented
 * @param request_id Change request ID
 * @return True if successful, false on error
 */
bool change_mgmt_start_implementation(const char* request_id);

/**
 * @brief Process 6: Record testing verification result
 * @param request_id Change request ID
 * @param test_passed Whether tests passed
 * @param test_report_path Path to test report
 * @return True if successful, false on error
 */
bool change_mgmt_verify_testing(
  const char *request_id,
  bool test_passed,
  const char *test_report_path
);

/**
 * @brief Process 7: Mark change as released
 * @param request_id Change request ID
 * @param release_notes Release notes
 * @return True if successful, false on error
 */
bool change_mgmt_release(
  const char *request_id,
  const char *release_notes
);

/**
 * @brief Process 7: Initiate rollback for a released change
 * @param request_id Change request ID
 * @param reason Rollback reason
 * @return True if successful, false on error
 */
bool change_mgmt_rollback(
  const char *request_id,
  const char *reason
);

// ==================== Query Functions ====================

/**
 * @brief Get a change request by ID
 * @param request_id Change request ID
 * @param out_request Output pointer for request
 * @return True if found, false otherwise
 */
bool change_mgmt_get_request(
  const char *request_id,
  ChangeRequest* out_request
);

/**
 * @brief Get current code freeze status
 * @param out_freeze Output pointer for freeze record
 * @return True if successful, false on error
 */
bool change_mgmt_get_freeze_status(CodeFreezeRecord* out_freeze);

/**
 * @brief Get change management configuration
 * @param out_config Output pointer for configuration
 * @return True if successful, false on error
 */
bool change_mgmt_get_config(ChangeManagementConfig* out_config);

/**
 * @brief Validate the integrity of a change request
 * @param request Pointer to change request
 * @return True if valid, false if tampered
 */
bool change_mgmt_validate_integrity(const ChangeRequest* request);

// ==================== Logging Functions ====================

/**
 * @brief Export change log to JSON file
 * @param output_path Path to output JSON file
 * @return True if successful, false on error
 */
bool change_mgmt_export_log(const char* output_path);

/**
 * @brief Import change log from JSON file
 * @param input_path Path to input JSON file
 * @return True if successful, false on error
 */
bool change_mgmt_import_log(const char* input_path);

#ifdef __cplusplus
}

#endif

#endif // CHANGE_MANAGEMENT_H
