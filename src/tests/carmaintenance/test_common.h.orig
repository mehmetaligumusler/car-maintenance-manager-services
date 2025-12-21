/**
 * @file test_common.h
 * @brief Common header for modular test files
 *
 * Contains all necessary includes and forward declarations
 * for the modular test files.
 *
 * TEST ISOLATION RULES:
 * 1. Each test must be completely independent
 * 2. Tests must NOT depend on other test outputs
 * 3. Each test gets its own database file
 * 4. Global state is reset before/after each test
 * 5. No test ordering dependencies allowed
 */

#ifndef TEST_COMMON_H
#define TEST_COMMON_H

#include "gtest/gtest.h"
#include <string>
#include <cstring>
#include <cstdio>
#include <cstdlib>

// Forward declaration of CarMaintenanceTest fixture
// This will be defined in carmaintenance_test.cpp
class CarMaintenanceTest;

// Forward declaration for MenuSystemTest
class MenuSystemTest;

// Forward declaration for SecurityTest
class SecurityTest;

// ============================================================================
// TEST ISOLATION HELPER MACROS
// ============================================================================

/**
 * @brief Helper macro to create unique test database name
 * Uses test suite and test name to ensure uniqueness
 */
#define UNIQUE_TEST_DB_NAME()                                                                            \
    (std::string("test_") + ::testing::UnitTest::GetInstance()->current_test_info()->test_suite_name() + \
     "_" + ::testing::UnitTest::GetInstance()->current_test_info()->name() + ".db")

/**
 * @brief Helper macro to verify test preconditions
 * Ensures clean state before test execution
 */
#define ASSERT_CLEAN_STATE()                                                        \
    do                                                                              \
    {                                                                               \
        ASSERT_EQ(currentUserID, -1) << "currentUserID should be -1 at test start"; \
    } while (0)

#endif // TEST_COMMON_H
