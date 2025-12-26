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

// ============================================================================
// CONSOLE I/O MOCK HELPER CLASSES
// ============================================================================

/**
 * @brief Helper class to redirect stdin for testing console input functions
 * 
 * This class allows testing of functions that use scanf() by redirecting
 * stdin to a file containing simulated user input.
 */
class StdinRedirector {
private:
    FILE* original_stdin;
    const char* input_file;
    
public:
    /**
     * @brief Constructor - redirects stdin to a test input file
     * @param input_content The simulated user input
     */
    StdinRedirector(const char* input_content) {
        input_file = "test_stdin_redirect.txt";
        
        // Write input to file
        FILE* f = fopen(input_file, "w");
        if (f) {
            fprintf(f, "%s", input_content);
            fclose(f);
        }
        
        // Save original stdin and redirect
        original_stdin = stdin;
        freopen(input_file, "r", stdin);
    }
    
    /**
     * @brief Destructor - restores original stdin
     */
    ~StdinRedirector() {
        // Restore stdin
#ifdef _WIN32
        freopen("CON", "r", stdin);
#else
        freopen("/dev/tty", "r", stdin);
#endif
        // Clean up test input file
        remove(input_file);
    }
};

/**
 * @brief Helper class to suppress stdout during tests
 * 
 * This class redirects stdout to NULL to suppress console output
 * during test execution.
 */
class StdoutSuppressor {
private:
    FILE* original_stdout;
    
public:
    /**
     * @brief Constructor - redirects stdout to NULL
     */
    StdoutSuppressor() {
        original_stdout = stdout;
#ifdef _WIN32
        freopen("NUL", "w", stdout);
#else
        freopen("/dev/null", "w", stdout);
#endif
    }
    
    /**
     * @brief Destructor - restores original stdout
     */
    ~StdoutSuppressor() {
#ifdef _WIN32
        freopen("CON", "w", stdout);
#else
        freopen("/dev/tty", "w", stdout);
#endif
    }
};

#endif // TEST_COMMON_H
