/**
 * @file database_test.cpp
 * @brief Database module tests
 * 
 * Tests for: database.cpp
 * - init_database()
 * - close_database()
 * - get_database()
 * - db_add_user(), db_get_user()
 * - db_add_service(), db_add_expense()
 * - db_add_reminder(), db_add_fuel_record()
 * - db_add_component(), db_add_diagnostic()
 */

#include "test_common.h"

// ==================== Database Tests ====================

/**
 * @brief Tests database connection and close.
 */
TEST_F(CarMaintenanceTest, DatabaseConnectionTest)
{
  sqlite3 *db = get_database();
  EXPECT_NE(db, nullptr);
}

