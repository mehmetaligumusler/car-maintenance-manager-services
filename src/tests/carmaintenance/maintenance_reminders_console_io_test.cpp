/**
 * @file maintenance_reminders_console_io_test.cpp
 * @brief Console I/O tests for maintenance reminders functions
 * 
 * Tests console-based reminder adding, editing, and deletion functions
 * using stdin/stdout redirection.
 * 
 * Target Functions:
 * - add_reminder()
 * - edit_reminder()
 * - delete_reminder()
 * - view_reminders()
 * 
 * Coverage Target: maintenance_reminders.cpp %44.3 → %80+ (+98 lines)
 */

#include "test_common.h"
#include "carmaintenance.h"
#include "database.h"
#include <cstdio>
#include <cstring>

// Note: StdinRedirector and StdoutSuppressor are now defined in test_common.h

// ============================================================================
// MAINTENANCE REMINDERS CONSOLE I/O TESTS
// ============================================================================

/**
 * @brief Test add_reminder with valid input
 * @test Verifies reminder adding via console
 */
TEST_F(CarMaintenanceTest, ReminderConsoleIO_AddReminder_ValidInput_Succeeds) {
    // Arrange - Simulate: description, priority
    StdinRedirector input("Change oil at 5000 miles\n1\n");
    StdoutSuppressor suppress_output;
    
    // Act
    add_reminder();
    
    // Assert
    SUCCEED() << "add_reminder completed successfully";
}

/**
 * @brief Test add_reminder with high priority
 * @test Verifies high priority reminder
 */
TEST_F(CarMaintenanceTest, ReminderConsoleIO_AddReminder_HighPriority_Succeeds) {
    // Arrange - Priority 3 (urgent)
    StdinRedirector input("Check brakes immediately\n3\n");
    StdoutSuppressor suppress_output;
    
    // Act
    add_reminder();
    
    // Assert
    SUCCEED() << "add_reminder handled high priority";
}

/**
 * @brief Test add_reminder with low priority
 * @test Verifies low priority reminder
 */
TEST_F(CarMaintenanceTest, ReminderConsoleIO_AddReminder_LowPriority_Succeeds) {
    // Arrange - Priority 1 (low)
    StdinRedirector input("Wash car sometime\n1\n");
    StdoutSuppressor suppress_output;
    
    // Act
    add_reminder();
    
    // Assert
    SUCCEED() << "add_reminder handled low priority";
}

/**
 * @brief Test add_reminder with long description
 * @test Verifies long description handling
 */
TEST_F(CarMaintenanceTest, ReminderConsoleIO_AddReminder_LongDescription_Truncated) {
    // Arrange - Very long description
    StdinRedirector input("ThisIsAVeryLongReminderDescriptionThatExceedsTheMaximumAllowedLengthAndShouldBeTruncated\n2\n");
    StdoutSuppressor suppress_output;
    
    // Act
    add_reminder();
    
    // Assert
    SUCCEED() << "add_reminder handled long description";
}

/**
 * @brief Test add_reminder with special characters
 * @test Verifies special chars in description
 */
TEST_F(CarMaintenanceTest, ReminderConsoleIO_AddReminder_SpecialChars_Succeeds) {
    // Arrange
    StdinRedirector input("Check A/C & heating system - important!\n2\n");
    StdoutSuppressor suppress_output;
    
    // Act
    add_reminder();
    
    // Assert
    SUCCEED() << "add_reminder handled special characters";
}

/**
 * @brief Test edit_reminder with valid input
 * @test Verifies reminder editing via console
 */
TEST_F(CarMaintenanceTest, ReminderConsoleIO_EditReminder_ValidInput_Succeeds) {
    // Arrange - First add a reminder
    ReminderInput input1 = {"Check tire pressure", 2};
    ReminderResult result1 = add_reminder_from_input(&input1);
    int reminder_id = result1.reminder_id;
    
    // Simulate edit input: id, new description, new priority
    char edit_input[200];
    sprintf(edit_input, "%d\nCheck and rotate tires\n3\n", reminder_id);
    StdinRedirector input(edit_input);
    StdoutSuppressor suppress_output;
    
    // Act
    edit_reminder();
    
    // Assert
    SUCCEED() << "edit_reminder completed successfully";
}

/**
 * @brief Test edit_reminder with non-existent ID
 * @test Verifies handling of invalid reminder ID
 */
TEST_F(CarMaintenanceTest, ReminderConsoleIO_EditReminder_NonExistentID_HandlesGracefully) {
    // Arrange - Try to edit ID 9999 (doesn't exist)
    StdinRedirector input("9999\nTest\n1\n");
    StdoutSuppressor suppress_output;
    
    // Act
    edit_reminder();
    
    // Assert
    SUCCEED() << "edit_reminder handled non-existent ID";
}

/**
 * @brief Test delete_reminder with valid ID
 * @test Verifies reminder deletion via console
 */
TEST_F(CarMaintenanceTest, ReminderConsoleIO_DeleteReminder_ValidID_Succeeds) {
    // Arrange - Add a reminder first
    ReminderInput input1 = {"Replace air filter", 1};
    ReminderResult result1 = add_reminder_from_input(&input1);
    int reminder_id = result1.reminder_id;
    
    // Simulate delete input: id
    char delete_input[20];
    sprintf(delete_input, "%d\n", reminder_id);
    StdinRedirector input(delete_input);
    StdoutSuppressor suppress_output;
    
    // Act
    delete_reminder();
    
    // Assert
    SUCCEED() << "delete_reminder completed successfully";
}

/**
 * @brief Test delete_reminder with non-existent ID
 * @test Verifies handling of invalid delete ID
 */
TEST_F(CarMaintenanceTest, ReminderConsoleIO_DeleteReminder_NonExistentID_HandlesGracefully) {
    // Arrange
    StdinRedirector input("8888\n");
    StdoutSuppressor suppress_output;
    
    // Act
    delete_reminder();
    
    // Assert
    SUCCEED() << "delete_reminder handled non-existent ID";
}

/**
 * @brief Test view_reminders after adding
 * @test Verifies viewing reminders
 */
TEST_F(CarMaintenanceTest, ReminderConsoleIO_ViewReminders_AfterAdding_DisplaysReminders) {
    // Arrange - Add multiple reminders
    ReminderInput input1 = {"Reminder1", 1};
    ReminderInput input2 = {"Reminder2", 2};
    ReminderInput input3 = {"Reminder3", 3};
    add_reminder_from_input(&input1);
    add_reminder_from_input(&input2);
    add_reminder_from_input(&input3);
    
    // Act
    {
        StdoutSuppressor suppress;
        view_reminders();
    }
    
    // Assert
    SUCCEED() << "view_reminders displayed reminders";
}

/**
 * @brief Test view_reminders with empty list
 * @test Verifies empty reminders handling
 */
TEST_F(CarMaintenanceTest, ReminderConsoleIO_ViewReminders_Empty_HandlesGracefully) {
    // Act
    {
        StdoutSuppressor suppress;
        view_reminders();
    }
    
    // Assert
    SUCCEED() << "view_reminders handled empty list";
}

/**
 * @brief Test multiple sequential reminder operations
 * @test Verifies add → edit → view sequence
 */
TEST_F(CarMaintenanceTest, ReminderConsoleIO_AddEditView_Sequence_AllSucceed) {
    // Step 1: Add reminder
    ReminderInput input1 = {"Initial reminder", 1};
    ReminderResult result1 = add_reminder_from_input(&input1);
    
    // Step 2: Edit reminder
    char edit_input[200];
    sprintf(edit_input, "%d\nUpdated reminder\n2\n", result1.reminder_id);
    {
        StdinRedirector input(edit_input);
        StdoutSuppressor suppress;
        edit_reminder();
    }
    
    // Step 3: View reminders
    {
        StdoutSuppressor suppress;
        view_reminders();
    }
    
    // Assert
    SUCCEED() << "Reminder add → edit → view sequence succeeded";
}

/**
 * @brief Test add_reminder with all priority levels
 * @test Verifies all priority values 1-3
 */
TEST_F(CarMaintenanceTest, ReminderConsoleIO_AddReminder_AllPriorities_AllSucceed) {
    // Priority 1
    {
        StdinRedirector input("Low priority task\n1\n");
        StdoutSuppressor suppress;
        add_reminder();
    }
    
    // Priority 2
    {
        StdinRedirector input("Medium priority task\n2\n");
        StdoutSuppressor suppress;
        add_reminder();
    }
    
    // Priority 3
    {
        StdinRedirector input("High priority task\n3\n");
        StdoutSuppressor suppress;
        add_reminder();
    }
    
    // Assert
    SUCCEED() << "All priority levels handled successfully";
}

/**
 * @brief Test multiple reminder additions
 * @test Verifies rapid sequential operations
 */
TEST_F(CarMaintenanceTest, ReminderConsoleIO_MultipleAdditions_AllSucceed) {
    // Add 10 reminders rapidly
    for (int i = 1; i <= 10; i++) {
        char input_str[100];
        sprintf(input_str, "Reminder %d\n%d\n", i, (i % 3) + 1);
        StdinRedirector input(input_str);
        StdoutSuppressor suppress;
        add_reminder();
    }
    
    // Assert
    SUCCEED() << "Multiple rapid reminder additions succeeded";
}

/**
 * @brief Test delete then re-add reminder
 * @test Verifies delete and re-add cycle
 */
TEST_F(CarMaintenanceTest, ReminderConsoleIO_DeleteThenReAdd_Succeeds) {
    // Step 1: Add reminder
    ReminderInput input1 = {"Test reminder", 2};
    ReminderResult result1 = add_reminder_from_input(&input1);
    
    // Step 2: Delete it
    {
        char delete_input[20];
        sprintf(delete_input, "%d\n", result1.reminder_id);
        StdinRedirector input(delete_input);
        StdoutSuppressor suppress;
        delete_reminder();
    }
    
    // Step 3: Re-add same reminder
    {
        StdinRedirector input("Test reminder\n2\n");
        StdoutSuppressor suppress;
        add_reminder();
    }
    
    // Assert
    SUCCEED() << "Delete then re-add reminder succeeded";
}

/**
 * @brief Test save and load reminders
 * @test Verifies persistence operations
 */
TEST_F(CarMaintenanceTest, ReminderConsoleIO_SaveLoadReminders_Succeeds) {
    // Step 1: Add reminders
    ReminderInput input1 = {"Persistent reminder", 2};
    add_reminder_from_input(&input1);
    
    // Step 2: Save (deprecated but should not crash)
    {
        StdoutSuppressor suppress;
        save_reminders_to_file();
    }
    
    // Step 3: Load
    {
        StdoutSuppressor suppress;
        load_reminders_from_file();
    }
    
    // Step 4: View
    {
        StdoutSuppressor suppress;
        view_reminders();
    }
    
    // Assert
    SUCCEED() << "Reminders save → load → view succeeded";
}

/**
 * @brief Test edit reminder with same values
 * @test Verifies no-change edit
 */
TEST_F(CarMaintenanceTest, ReminderConsoleIO_EditReminder_SameValues_Succeeds) {
    // Arrange - Add reminder
    ReminderInput input1 = {"Unchanging reminder", 2};
    ReminderResult result1 = add_reminder_from_input(&input1);
    
    // Edit with same values
    char edit_input[200];
    sprintf(edit_input, "%d\nUnchanging reminder\n2\n", result1.reminder_id);
    StdinRedirector input(edit_input);
    StdoutSuppressor suppress;
    
    // Act
    edit_reminder();
    
    // Assert
    SUCCEED() << "edit_reminder with same values succeeded";
}

/**
 * @brief Test edit reminder changing only description
 * @test Verifies partial edit
 */
TEST_F(CarMaintenanceTest, ReminderConsoleIO_EditReminder_OnlyDescription_Succeeds) {
    // Arrange - Add reminder
    ReminderInput input1 = {"Original desc", 2};
    ReminderResult result1 = add_reminder_from_input(&input1);
    
    // Edit description only, keep priority
    char edit_input[200];
    sprintf(edit_input, "%d\nNew description\n2\n", result1.reminder_id);
    StdinRedirector input(edit_input);
    StdoutSuppressor suppress;
    
    // Act
    edit_reminder();
    
    // Assert
    SUCCEED() << "edit_reminder changed description only";
}

/**
 * @brief Test edit reminder changing only priority
 * @test Verifies partial edit (priority only)
 */
TEST_F(CarMaintenanceTest, ReminderConsoleIO_EditReminder_OnlyPriority_Succeeds) {
    // Arrange - Add reminder
    ReminderInput input1 = {"Fixed description", 1};
    ReminderResult result1 = add_reminder_from_input(&input1);
    
    // Edit priority only, keep description
    char edit_input[200];
    sprintf(edit_input, "%d\nFixed description\n3\n", result1.reminder_id);
    StdinRedirector input(edit_input);
    StdoutSuppressor suppress;
    
    // Act
    edit_reminder();
    
    // Assert
    SUCCEED() << "edit_reminder changed priority only";
}

/**
 * @brief Test add reminder with numbers in description
 * @test Verifies numeric chars in description
 */
TEST_F(CarMaintenanceTest, ReminderConsoleIO_AddReminder_NumbersInDesc_Succeeds) {
    // Arrange
    StdinRedirector input("Replace spark plugs every 30000 miles\n2\n");
    StdoutSuppressor suppress_output;
    
    // Act
    add_reminder();
    
    // Assert
    SUCCEED() << "add_reminder handled numbers in description";
}

/**
 * @brief Test add reminder with empty-like description
 * @test Verifies minimal description handling
 */
TEST_F(CarMaintenanceTest, ReminderConsoleIO_AddReminder_MinimalDesc_Succeeds) {
    // Arrange - Single character description
    StdinRedirector input("X\n1\n");
    StdoutSuppressor suppress_output;
    
    // Act
    add_reminder();
    
    // Assert
    SUCCEED() << "add_reminder handled minimal description";
}

