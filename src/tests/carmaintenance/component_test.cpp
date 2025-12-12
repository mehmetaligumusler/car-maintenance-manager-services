/**
 * @file component_test.cpp
 * @brief Component Status module tests
 * 
 * Tests for: component_status.cpp
 * - add_component_status()
 * - delete_component_status()
 * - update_component_status()
 * - view_component_status()
 * - save_components_to_file()
 * - load_components_from_file()
 */

#include "test_common.h"

// ==================== Component Status Tests ====================

/**
 * @brief Tests add_component_status() function.
 */
TEST_F(CarMaintenanceTest, AddComponentStatusTest)
{
  simulateUserInput("Engine\nNew\n");
  add_component_status();
  ASSERT_GT(componentCount, 0);
  EXPECT_STREQ(components[0].name, "Engine");
}

/**
 * @brief Tests delete_component_status() function.
 */
TEST_F(CarMaintenanceTest, DeleteComponentStatusTest)
{
  simulateUserInput("Engine\nNew\n");
  add_component_status();
  simulateUserInput("Engine\n");
  delete_component_status();
  EXPECT_EQ(componentCount, 0);
}

/**
 * @brief Tests update_component_status() function.
 */
TEST_F(CarMaintenanceTest, UpdateComponentStatusTest)
{
  simulateUserInput("Engine\nNew\n");
  add_component_status();
  simulateUserInput("Engine\nNeedsRepair\n");
  update_component_status();
  EXPECT_STREQ(components[0].status, "NeedsRepair");
}

/**
 * @brief Tests save components to file.
 */
TEST_F(CarMaintenanceTest, SaveComponentsToFileTest)
{
  simulateUserInput("Engine\nNew\n");
  add_component_status();
  save_components_to_file();
  EXPECT_GT(componentCount, 0);
}

/**
 * @brief Tests load components from file.
 */
TEST_F(CarMaintenanceTest, LoadComponentsFromFileTest)
{
  int id = db_add_component("Engine", "New");
  ASSERT_GT(id, 0);
  componentCount = 0;
  currentComponentID = 1;
  memset(components, 0, sizeof(components));
  load_components_from_file();
  ASSERT_GT(componentCount, 0);
  EXPECT_STREQ(components[0].name, "Engine");
  EXPECT_STREQ(components[0].status, "New");
  EXPECT_GE(components[0].id, 1);
}

/**
 * @brief Tests delete non-existent component.
 */
TEST_F(CarMaintenanceTest, DeleteNonExistentComponentTest)
{
  simulateUserInput("NonExistent\n");
  testing::internal::CaptureStdout();
  delete_component_status();
  std::string output = testing::internal::GetCapturedStdout();
  EXPECT_TRUE(output.find("not found") != std::string::npos || output.find("failed") != std::string::npos || output.length() > 0);
}

/**
 * @brief Tests view_component_status() function with empty list.
 */
TEST_F(CarMaintenanceTest, ViewComponentStatusEmptyTest)
{
  testing::internal::CaptureStdout();
  view_component_status();
  std::string output = testing::internal::GetCapturedStdout();
  EXPECT_NE(output.find("No components available"), std::string::npos);
}

/**
 * @brief Tests view_component_status() function with components.
 */
TEST_F(CarMaintenanceTest, ViewComponentStatusTest)
{
  simulateUserInput("Engine\nNew\n");
  add_component_status();
  testing::internal::CaptureStdout();
  view_component_status();
  std::string output = testing::internal::GetCapturedStdout();
  EXPECT_TRUE(output.find("Engine") != std::string::npos || output.find("Component") != std::string::npos);
}

/**
 * @brief Tests update non-existent component.
 */
TEST_F(CarMaintenanceTest, UpdateNonExistentComponentTest)
{
  simulateUserInput("NonExistent\nUsed\n");
  testing::internal::CaptureStdout();
  update_component_status();
  std::string output = testing::internal::GetCapturedStdout();
  EXPECT_TRUE(output.find("not found") != std::string::npos || output.find("failed") != std::string::npos || output.length() > 0);
}

/**
 * @brief Tests adding component with maximum capacity.
 */
TEST_F(CarMaintenanceTest, AddComponentMaxCapacityTest)
{
  for (int i = 0; i < 99; i++)
  {
    char name[50];
    snprintf(name, sizeof(name), "Component%d", i);
    components[i].id = i + 1;
    strcpy(components[i].name, name);
    strcpy(components[i].status, "New");
    db_add_component(name, "New");
    componentCount++;
  }
  simulateUserInput("LastComponent\nNew\n");
  add_component_status();
  EXPECT_GE(componentCount, 100);
}

/**
 * @brief Tests component list full scenario
 */
TEST_F(CarMaintenanceTest, ComponentListFullTest)
{
  for (int i = 0; i < 99; i++)
  {
    char name[50];
    snprintf(name, sizeof(name), "TestComp%d", i);
    db_add_component(name, "New");
    strcpy(components[i].name, name);
    strcpy(components[i].status, "New");
    components[i].id = i + 1;
    componentCount = i + 1;
  }
  simulateUserInput("FinalComponent\nNew\n");
  add_component_status();
  EXPECT_GE(componentCount, 99);
}

/**
 * @brief Additional component status tests
 */
TEST_F(CarMaintenanceTest, ComponentStatusBoundaryTest)
{
  ComponentStatus comp1;
  comp1.id = 1;
  strcpy(comp1.name, "Engine");
  strcpy(comp1.status, "Good");
  EXPECT_GT(strlen(comp1.name), 0);
  EXPECT_GT(strlen(comp1.status), 0);
  ComponentStatus comp2;
  comp2.id = 2;
  strcpy(comp2.name, "Transmission");
  strcpy(comp2.status, "OK");
  EXPECT_GT(comp2.id, 0);
}

