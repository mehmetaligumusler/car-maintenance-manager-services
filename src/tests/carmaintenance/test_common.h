/**
 * @file test_common.h
 * @brief Common header for modular test files
 *
 * Contains all necessary includes and forward declarations
 * for the modular test files.
 */

#ifndef TEST_COMMON_H
#define TEST_COMMON_H

#include "gtest/gtest.h"
#include <string>
#include <cstring>
#include <cstdio>

// Forward declaration of CarMaintenanceTest fixture
// This will be defined in carmaintenance_test.cpp
class CarMaintenanceTest;

// Forward declaration for MenuSystemTest
class MenuSystemTest;

// Forward declaration for SecurityTest
class SecurityTest;

#endif // TEST_COMMON_H
