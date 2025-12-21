/**
 * @file test_isolation.cpp
 * @brief Test isolation utilities for carmaintenance system
 *
 * This file contains functions to reset global state between tests.
 * These functions are essential for ensuring test independence.
 */

#include "carmaintenance.h"
#include "secureMemory.h"

/**
 * @brief Master function to reset ALL carmaintenance global state
 *
 * This function calls all module-specific clear functions to ensure
 * complete isolation between test cases. It should be called in the
 * SetUp() method of test fixtures.
 *
 * Modules cleared:
 * - User authentication (userTable, currentUserID)
 * - Maintenance reminders (reminders array)
 * - Service history (serviceHistory array)
 * - Fuel efficiency (fuelRecords array)
 * - Expense logging (expenses array)
 * - Diagnostic tools (diagnostics array)
 * - Component status (components array)
 *
 * @note This function uses secure_memzero for sensitive data
 */
void reset_all_carmaintenance_state()
{
    // Clear each module's global state
    secure_clear_user_table();
    secure_clear_reminders();
    secure_clear_services();
    secure_clear_fuel_records();
    secure_clear_expenses();
    secure_clear_diagnostics();
    secure_clear_components();
}
