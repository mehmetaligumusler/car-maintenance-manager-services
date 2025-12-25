/**
 * @file reminders_test.cpp
 * @brief Unit tests for maintenance reminders using Input/Output Struct pattern
 *
 * TEST RULES:
 * - Each test is completely independent
 * - Uses CarMaintenanceTest fixture (SetUp/TearDown manages database)
 * - Resets all global state in SetUp/TearDown
 * - No test depends on another test's output or ordering
 *
 * Total: 25 tests
 */
#include "test_common.h"

// ============================================================================
// TEST GROUP 1: add_reminder_from_input - NULL and Invalid Input Tests (5 tests)
// ============================================================================

/**
 * @test Test 1: AddReminderFromInput with NULL input pointer
 */
TEST_F(CarMaintenanceTest, AddReminderFromInput_NullInput_ReturnsInvalidInput) {
  // Execute
  ReminderResult result = add_reminder_from_input(NULL);
  // Verify
  EXPECT_EQ(result.status, REMINDER_INVALID_INPUT);
  EXPECT_EQ(result.reminder_id, -1);
  EXPECT_STRNE(result.error_msg, "");
}

/**
 * @test Test 2: AddReminderFromInput with NULL description
 */
TEST_F(CarMaintenanceTest, AddReminderFromInput_NullDescription_ReturnsInvalidInput) {
  ReminderInput input = {NULL, 5};
  // Execute
  ReminderResult result = add_reminder_from_input(&input);
  // Verify
  EXPECT_EQ(result.status, REMINDER_INVALID_INPUT);
  EXPECT_EQ(result.reminder_id, -1);
  EXPECT_TRUE(strstr(result.error_msg, "NULL") != NULL);
}

/**
 * @test Test 3: AddReminderFromInput with empty description
 */
TEST_F(CarMaintenanceTest, AddReminderFromInput_EmptyDescription_ReturnsInvalidInput) {
  ReminderInput input = {"", 5};
  // Execute
  ReminderResult result = add_reminder_from_input(&input);
  // Verify
  EXPECT_EQ(result.status, REMINDER_INVALID_INPUT);
  EXPECT_EQ(result.reminder_id, -1);
  EXPECT_TRUE(strstr(result.error_msg, "empty") != NULL);
}

/**
 * @test Test 4: AddReminderFromInput with negative priority
 */
TEST_F(CarMaintenanceTest, AddReminderFromInput_NegativePriority_ReturnsInvalidInput) {
  ReminderInput input = {"Oil Change", -1};
  // Execute
  ReminderResult result = add_reminder_from_input(&input);
  // Verify
  EXPECT_EQ(result.status, REMINDER_INVALID_INPUT);
  EXPECT_EQ(result.reminder_id, -1);
  EXPECT_TRUE(strstr(result.error_msg, "negative") != NULL);
}

/**
 * @test Test 5: AddReminderFromInput with description too long
 */
TEST_F(CarMaintenanceTest, AddReminderFromInput_DescriptionTooLong_ReturnsInvalidInput) {
  // 60 characters - exceeds 49 char limit
  ReminderInput input = {"This description is way too long and exceeds the maximum allowed length for reminder", 5};
  // Execute
  ReminderResult result = add_reminder_from_input(&input);
  // Verify
  EXPECT_EQ(result.status, REMINDER_INVALID_INPUT);
  EXPECT_EQ(result.reminder_id, -1);
  EXPECT_TRUE(strstr(result.error_msg, "long") != NULL);
}

// ============================================================================
// TEST GROUP 2: add_reminder_from_input - Success Tests (5 tests)
// ============================================================================

/**
 * @test Test 6: AddReminderFromInput with valid data succeeds
 */
TEST_F(CarMaintenanceTest, AddReminderFromInput_ValidData_ReturnsSuccess) {
  ReminderInput input = {"Oil Change Due", 10};
  // Execute
  ReminderResult result = add_reminder_from_input(&input);
  // Verify
  EXPECT_EQ(result.status, REMINDER_SUCCESS);
  EXPECT_GT(result.reminder_id, 0);
  EXPECT_STREQ(result.error_msg, "");
}

/**
 * @test Test 7: AddReminderFromInput increments reminder count
 */
TEST_F(CarMaintenanceTest, AddReminderFromInput_ValidData_IncrementsCount) {
  EXPECT_EQ(get_reminder_count(), 0);
  ReminderInput input = {"Brake Check", 5};
  // Execute
  add_reminder_from_input(&input);
  // Verify
  EXPECT_EQ(get_reminder_count(), 1);
}

/**
 * @test Test 8: AddReminderFromInput stores correct data
 */
TEST_F(CarMaintenanceTest, AddReminderFromInput_ValidData_StoresCorrectData) {
  ReminderInput input = {"Tire Rotation", 15};
  // Execute
  ReminderResult result = add_reminder_from_input(&input);
  // Verify by reading back
  int out_id;
  char out_desc[50];
  int out_priority;
  EXPECT_EQ(get_reminder_by_index(0, &out_id, out_desc, sizeof(out_desc), &out_priority), REMINDER_SUCCESS);
  EXPECT_EQ(out_id, result.reminder_id);
  EXPECT_STREQ(out_desc, "Tire Rotation");
  EXPECT_EQ(out_priority, 15);
}

/**
 * @test Test 9: AddReminderFromInput adds multiple reminders with unique IDs
 */
TEST_F(CarMaintenanceTest, AddReminderFromInput_MultipleReminders_UniqueIDs) {
  ReminderInput input1 = {"Reminder 1", 1};
  ReminderInput input2 = {"Reminder 2", 2};
  ReminderInput input3 = {"Reminder 3", 3};
  // Execute
  ReminderResult r1 = add_reminder_from_input(&input1);
  ReminderResult r2 = add_reminder_from_input(&input2);
  ReminderResult r3 = add_reminder_from_input(&input3);
  // Verify all success and unique IDs
  EXPECT_EQ(r1.status, REMINDER_SUCCESS);
  EXPECT_EQ(r2.status, REMINDER_SUCCESS);
  EXPECT_EQ(r3.status, REMINDER_SUCCESS);
  EXPECT_NE(r1.reminder_id, r2.reminder_id);
  EXPECT_NE(r2.reminder_id, r3.reminder_id);
  EXPECT_NE(r1.reminder_id, r3.reminder_id);
  EXPECT_EQ(get_reminder_count(), 3);
}

/**
 * @test Test 10: AddReminderFromInput with zero priority succeeds
 */
TEST_F(CarMaintenanceTest, AddReminderFromInput_ZeroPriority_Succeeds) {
  ReminderInput input = {"Low Priority Task", 0};
  // Execute
  ReminderResult result = add_reminder_from_input(&input);
  // Verify
  EXPECT_EQ(result.status, REMINDER_SUCCESS);
  EXPECT_GT(result.reminder_id, 0);
}

// ============================================================================
// TEST GROUP 3: edit_reminder_from_input Tests (5 tests)
// ============================================================================

/**
 * @test Test 11: EditReminderFromInput with NULL input
 */
TEST_F(CarMaintenanceTest, EditReminderFromInput_NullInput_ReturnsInvalidInput) {
  // Execute
  ReminderResult result = edit_reminder_from_input(NULL);
  // Verify
  EXPECT_EQ(result.status, REMINDER_INVALID_INPUT);
  EXPECT_EQ(result.reminder_id, -1);
}

/**
 * @test Test 12: EditReminderFromInput with invalid ID
 */
TEST_F(CarMaintenanceTest, EditReminderFromInput_InvalidID_ReturnsInvalidInput) {
  ReminderEditInput input = {0, "New Description", 5};
  // Execute
  ReminderResult result = edit_reminder_from_input(&input);
  // Verify
  EXPECT_EQ(result.status, REMINDER_INVALID_INPUT);
}

/**
 * @test Test 13: EditReminderFromInput with non-existent ID
 */
TEST_F(CarMaintenanceTest, EditReminderFromInput_NonExistentID_ReturnsNotFound) {
  ReminderEditInput input = {9999, "New Description", 5};
  // Execute
  ReminderResult result = edit_reminder_from_input(&input);
  // Verify
  EXPECT_EQ(result.status, REMINDER_NOT_FOUND);
}

/**
 * @test Test 14: EditReminderFromInput with valid data succeeds
 */
TEST_F(CarMaintenanceTest, EditReminderFromInput_ValidData_Succeeds) {
  // First add a reminder
  ReminderInput add_input = {"Original Description", 5};
  ReminderResult add_result = add_reminder_from_input(&add_input);
  ASSERT_EQ(add_result.status, REMINDER_SUCCESS);
  ReminderEditInput edit_input = {add_result.reminder_id, "Updated Description", 10};
  // Execute
  ReminderResult result = edit_reminder_from_input(&edit_input);
  // Verify
  EXPECT_EQ(result.status, REMINDER_SUCCESS);
  EXPECT_EQ(result.reminder_id, add_result.reminder_id);
}

/**
 * @test Test 15: EditReminderFromInput updates memory correctly
 */
TEST_F(CarMaintenanceTest, EditReminderFromInput_ValidData_UpdatesMemory) {
  // First add a reminder
  ReminderInput add_input = {"Old Text", 1};
  ReminderResult add_result = add_reminder_from_input(&add_input);
  ASSERT_EQ(add_result.status, REMINDER_SUCCESS);
  ReminderEditInput edit_input = {add_result.reminder_id, "New Text", 99};
  // Execute
  edit_reminder_from_input(&edit_input);
  // Verify
  char out_desc[50];
  int out_priority;
  get_reminder_by_index(0, NULL, out_desc, sizeof(out_desc), &out_priority);
  EXPECT_STREQ(out_desc, "New Text");
  EXPECT_EQ(out_priority, 99);
}

// ============================================================================
// TEST GROUP 4: delete_reminder_from_input Tests (5 tests)
// ============================================================================

/**
 * @test Test 16: DeleteReminderFromInput with NULL input
 */
TEST_F(CarMaintenanceTest, DeleteReminderFromInput_NullInput_ReturnsInvalidInput) {
  // Execute
  ReminderResult result = delete_reminder_from_input(NULL);
  // Verify
  EXPECT_EQ(result.status, REMINDER_INVALID_INPUT);
}

/**
 * @test Test 17: DeleteReminderFromInput with invalid ID
 */
TEST_F(CarMaintenanceTest, DeleteReminderFromInput_InvalidID_ReturnsInvalidInput) {
  ReminderDeleteInput input = {0};
  // Execute
  ReminderResult result = delete_reminder_from_input(&input);
  // Verify
  EXPECT_EQ(result.status, REMINDER_INVALID_INPUT);
}

/**
 * @test Test 18: DeleteReminderFromInput with non-existent ID
 */
TEST_F(CarMaintenanceTest, DeleteReminderFromInput_NonExistentID_ReturnsNotFound) {
  ReminderDeleteInput input = {9999};
  // Execute
  ReminderResult result = delete_reminder_from_input(&input);
  // Verify
  EXPECT_EQ(result.status, REMINDER_NOT_FOUND);
}

/**
 * @test Test 19: DeleteReminderFromInput with valid ID succeeds
 */
TEST_F(CarMaintenanceTest, DeleteReminderFromInput_ValidID_Succeeds) {
  // First add a reminder
  ReminderInput add_input = {"To Be Deleted", 5};
  ReminderResult add_result = add_reminder_from_input(&add_input);
  ASSERT_EQ(add_result.status, REMINDER_SUCCESS);
  ASSERT_EQ(get_reminder_count(), 1);
  ReminderDeleteInput delete_input = {add_result.reminder_id};
  // Execute
  ReminderResult result = delete_reminder_from_input(&delete_input);
  // Verify
  EXPECT_EQ(result.status, REMINDER_SUCCESS);
  EXPECT_EQ(get_reminder_count(), 0);
}

/**
 * @test Test 20: DeleteReminderFromInput shifts remaining elements
 */
TEST_F(CarMaintenanceTest, DeleteReminderFromInput_MiddleElement_ShiftsCorrectly) {
  // Add 3 reminders
  ReminderInput input1 = {"First", 1};
  ReminderInput input2 = {"Second", 2};
  ReminderInput input3 = {"Third", 3};
  ReminderResult r1 = add_reminder_from_input(&input1);
  ReminderResult r2 = add_reminder_from_input(&input2);
  ReminderResult r3 = add_reminder_from_input(&input3);
  ASSERT_EQ(get_reminder_count(), 3);
  // Delete middle (second)
  ReminderDeleteInput delete_input = {r2.reminder_id};
  // Execute
  delete_reminder_from_input(&delete_input);
  // Verify
  EXPECT_EQ(get_reminder_count(), 2);
  // First and Third should remain
  char desc[50];
  get_reminder_by_index(0, NULL, desc, sizeof(desc), NULL);
  EXPECT_STREQ(desc, "First");
  get_reminder_by_index(1, NULL, desc, sizeof(desc), NULL);
  EXPECT_STREQ(desc, "Third");
}

// ============================================================================
// TEST GROUP 5: Helper Functions and Integration Tests (5 tests)
// ============================================================================

/**
 * @test Test 21: get_reminder_count returns correct count
 */
TEST_F(CarMaintenanceTest, GetReminderCount_AfterMultipleOps_ReturnsCorrectCount) {
  EXPECT_EQ(get_reminder_count(), 0);
  // Add 3
  ReminderInput input = {"Test", 1};
  add_reminder_from_input(&input);
  add_reminder_from_input(&input);
  ReminderResult r3 = add_reminder_from_input(&input);
  EXPECT_EQ(get_reminder_count(), 3);
  // Delete 1
  ReminderDeleteInput del = {r3.reminder_id};
  delete_reminder_from_input(&del);
  EXPECT_EQ(get_reminder_count(), 2);
}

/**
 * @test Test 22: get_reminder_by_index with invalid index
 */
TEST_F(CarMaintenanceTest, GetReminderByIndex_InvalidIndex_ReturnsNotFound) {
  // Execute with negative
  int result1 = get_reminder_by_index(-1, NULL, NULL, 0, NULL);
  // Execute with out of range
  int result2 = get_reminder_by_index(100, NULL, NULL, 0, NULL);
  // Verify
  EXPECT_EQ(result1, REMINDER_NOT_FOUND);
  EXPECT_EQ(result2, REMINDER_NOT_FOUND);
}

/**
 * @test Test 23: Full CRUD cycle works correctly
 */
TEST_F(CarMaintenanceTest, ReminderCRUD_FullCycle_Works) {
  // CREATE
  ReminderInput add_input = {"CRUD Test", 50};
  ReminderResult create_result = add_reminder_from_input(&add_input);
  EXPECT_EQ(create_result.status, REMINDER_SUCCESS);
  int id = create_result.reminder_id;
  // READ
  char desc[50];
  int priority;
  EXPECT_EQ(get_reminder_by_index(0, NULL, desc, sizeof(desc), &priority), REMINDER_SUCCESS);
  EXPECT_STREQ(desc, "CRUD Test");
  EXPECT_EQ(priority, 50);
  // UPDATE
  ReminderEditInput edit_input = {id, "Updated CRUD", 100};
  ReminderResult update_result = edit_reminder_from_input(&edit_input);
  EXPECT_EQ(update_result.status, REMINDER_SUCCESS);
  get_reminder_by_index(0, NULL, desc, sizeof(desc), &priority);
  EXPECT_STREQ(desc, "Updated CRUD");
  EXPECT_EQ(priority, 100);
  // DELETE
  ReminderDeleteInput del_input = {id};
  ReminderResult delete_result = delete_reminder_from_input(&del_input);
  EXPECT_EQ(delete_result.status, REMINDER_SUCCESS);
  EXPECT_EQ(get_reminder_count(), 0);
}

/**
 * @test Test 24: Error messages are informative
 */
TEST_F(CarMaintenanceTest, ReminderFromInput_ErrorMessages_AreInformative) {
  // Test various error scenarios
  ReminderResult r1 = add_reminder_from_input(NULL);
  EXPECT_TRUE(strlen(r1.error_msg) > 0);
  EXPECT_TRUE(strstr(r1.error_msg, "NULL") != NULL);
  ReminderInput empty_input = {"", 1};
  ReminderResult r2 = add_reminder_from_input(&empty_input);
  EXPECT_TRUE(strlen(r2.error_msg) > 0);
  ReminderEditInput invalid_edit = {9999, "Test", 1};
  ReminderResult r3 = edit_reminder_from_input(&invalid_edit);
  EXPECT_TRUE(strlen(r3.error_msg) > 0);
  EXPECT_TRUE(strstr(r3.error_msg, "not found") != NULL);
}

/**
 * @test Test 25: secure_clear_reminders resets state completely
 */
TEST_F(CarMaintenanceTest, SecureClearReminders_ResetsState_Reminder) {
  // Add some reminders
  ReminderInput input = {"Test Reminder", 10};
  add_reminder_from_input(&input);
  add_reminder_from_input(&input);
  add_reminder_from_input(&input);
  ASSERT_EQ(get_reminder_count(), 3);
  // Execute
  secure_clear_reminders();
  // Verify
  EXPECT_EQ(get_reminder_count(), 0);
  EXPECT_EQ(get_reminder_by_index(0, NULL, NULL, 0, NULL), REMINDER_NOT_FOUND);
}

// ============================================================================
// TEST GROUP 6: edit_reminder_from_input Validation Tests (Coverage Lines 421-447)
// ============================================================================

/**
 * @test Test 26: EditReminderFromInput with NULL new_description
 * Covers line 421-425
 */
TEST_F(CarMaintenanceTest, EditReminderFromInput_NullDescription_ReturnsInvalidInput) {
  // First add a reminder
  ReminderInput add_input = {"Original", 5};
  ReminderResult add_result = add_reminder_from_input(&add_input);
  ASSERT_EQ(add_result.status, REMINDER_SUCCESS);
  
  // Try to edit with NULL description
  ReminderEditInput edit_input = {add_result.reminder_id, NULL, 10};
  ReminderResult result = edit_reminder_from_input(&edit_input);
  
  // Verify
  EXPECT_EQ(result.status, REMINDER_INVALID_INPUT);
  EXPECT_TRUE(strstr(result.error_msg, "NULL") != NULL) 
      << "Error message should mention NULL: " << result.error_msg;
}

/**
 * @test Test 27: EditReminderFromInput with empty new_description
 * Covers line 428-432
 */
TEST_F(CarMaintenanceTest, EditReminderFromInput_EmptyDescription_ReturnsInvalidInput) {
  // First add a reminder
  ReminderInput add_input = {"Original", 5};
  ReminderResult add_result = add_reminder_from_input(&add_input);
  ASSERT_EQ(add_result.status, REMINDER_SUCCESS);
  
  // Try to edit with empty description
  ReminderEditInput edit_input = {add_result.reminder_id, "", 10};
  ReminderResult result = edit_reminder_from_input(&edit_input);
  
  // Verify
  EXPECT_EQ(result.status, REMINDER_INVALID_INPUT);
  EXPECT_TRUE(strstr(result.error_msg, "empty") != NULL) 
      << "Error message should mention empty: " << result.error_msg;
}

/**
 * @test Test 28: EditReminderFromInput with new_description too long
 * Covers line 435-439
 */
TEST_F(CarMaintenanceTest, EditReminderFromInput_DescriptionTooLong_ReturnsInvalidInput) {
  // First add a reminder
  ReminderInput add_input = {"Original", 5};
  ReminderResult add_result = add_reminder_from_input(&add_input);
  ASSERT_EQ(add_result.status, REMINDER_SUCCESS);
  
  // Try to edit with too long description (50+ chars)
  const char* longDesc = "This new description is way too long to fit in buffer max limit";
  ReminderEditInput edit_input = {add_result.reminder_id, longDesc, 10};
  ReminderResult result = edit_reminder_from_input(&edit_input);
  
  // Verify
  EXPECT_EQ(result.status, REMINDER_INVALID_INPUT);
  EXPECT_TRUE(strstr(result.error_msg, "long") != NULL) 
      << "Error message should mention too long: " << result.error_msg;
}

/**
 * @test Test 29: EditReminderFromInput with negative new_priority
 * Covers line 443-447
 */
TEST_F(CarMaintenanceTest, EditReminderFromInput_NegativePriority_ReturnsInvalidInput) {
  // First add a reminder
  ReminderInput add_input = {"Original", 5};
  ReminderResult add_result = add_reminder_from_input(&add_input);
  ASSERT_EQ(add_result.status, REMINDER_SUCCESS);
  
  // Try to edit with negative priority
  ReminderEditInput edit_input = {add_result.reminder_id, "New Description", -5};
  ReminderResult result = edit_reminder_from_input(&edit_input);
  
  // Verify
  EXPECT_EQ(result.status, REMINDER_INVALID_INPUT);
  EXPECT_TRUE(strstr(result.error_msg, "negative") != NULL) 
      << "Error message should mention negative: " << result.error_msg;
}

// ============================================================================
// TEST GROUP 7: Delete Array Shift Tests (Coverage Lines 544-546)
// ============================================================================

/**
 * @test Test 30: Delete first element shifts all remaining
 */
TEST_F(CarMaintenanceTest, DeleteReminderFromInput_FirstElement_ShiftsAll) {
  // Add 4 reminders
  ReminderInput input1 = {"First", 1};
  ReminderInput input2 = {"Second", 2};
  ReminderInput input3 = {"Third", 3};
  ReminderInput input4 = {"Fourth", 4};
  
  ReminderResult r1 = add_reminder_from_input(&input1);
  ReminderResult r2 = add_reminder_from_input(&input2);
  ReminderResult r3 = add_reminder_from_input(&input3);
  ReminderResult r4 = add_reminder_from_input(&input4);
  
  ASSERT_EQ(get_reminder_count(), 4);
  
  // Delete first
  ReminderDeleteInput delete_input = {r1.reminder_id};
  ReminderResult result = delete_reminder_from_input(&delete_input);
  
  // Verify
  EXPECT_EQ(result.status, REMINDER_SUCCESS);
  EXPECT_EQ(get_reminder_count(), 3);
  
  // Verify remaining order: Second, Third, Fourth
  char desc[50];
  get_reminder_by_index(0, NULL, desc, sizeof(desc), NULL);
  EXPECT_STREQ(desc, "Second");
  get_reminder_by_index(1, NULL, desc, sizeof(desc), NULL);
  EXPECT_STREQ(desc, "Third");
  get_reminder_by_index(2, NULL, desc, sizeof(desc), NULL);
  EXPECT_STREQ(desc, "Fourth");
}

/**
 * @test Test 31: Delete all elements one by one
 */
TEST_F(CarMaintenanceTest, DeleteReminderFromInput_AllElements_OneByOne) {
  // Add 5 reminders
  std::vector<int> ids;
  for (int i = 0; i < 5; i++) {
    char desc[50];
    snprintf(desc, sizeof(desc), "Reminder%d", i);
    ReminderInput input = {desc, i};
    ReminderResult result = add_reminder_from_input(&input);
    ASSERT_EQ(result.status, REMINDER_SUCCESS);
    ids.push_back(result.reminder_id);
  }
  
  ASSERT_EQ(get_reminder_count(), 5);
  
  // Delete all in forward order (causes shifts each time)
  for (size_t i = 0; i < ids.size(); i++) {
    ReminderDeleteInput delete_input = {ids[i]};
    ReminderResult result = delete_reminder_from_input(&delete_input);
    EXPECT_EQ(result.status, REMINDER_SUCCESS) << "Delete failed for ID " << ids[i];
  }
  
  // Verify all gone
  EXPECT_EQ(get_reminder_count(), 0);
}

/**
 * @test Test 32: Delete alternating elements
 */
TEST_F(CarMaintenanceTest, DeleteReminderFromInput_AlternatingElements_ShiftsCorrectly) {
  // Add 6 reminders
  std::vector<int> ids;
  for (int i = 0; i < 6; i++) {
    char desc[50];
    snprintf(desc, sizeof(desc), "Item%d", i);
    ReminderInput input = {desc, i};
    ReminderResult result = add_reminder_from_input(&input);
    ASSERT_EQ(result.status, REMINDER_SUCCESS);
    ids.push_back(result.reminder_id);
  }
  
  // Delete even indices (0, 2, 4)
  ReminderDeleteInput del0 = {ids[0]};
  ReminderDeleteInput del2 = {ids[2]};
  ReminderDeleteInput del4 = {ids[4]};
  
  delete_reminder_from_input(&del0);
  delete_reminder_from_input(&del2);
  delete_reminder_from_input(&del4);
  
  // Verify 3 remain
  EXPECT_EQ(get_reminder_count(), 3);
  
  // Verify remaining are 1, 3, 5
  char desc[50];
  get_reminder_by_index(0, NULL, desc, sizeof(desc), NULL);
  EXPECT_STREQ(desc, "Item1");
  get_reminder_by_index(1, NULL, desc, sizeof(desc), NULL);
  EXPECT_STREQ(desc, "Item3");
  get_reminder_by_index(2, NULL, desc, sizeof(desc), NULL);
  EXPECT_STREQ(desc, "Item5");
}

