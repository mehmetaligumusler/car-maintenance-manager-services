/**
 * @file carmaintenancemenu_simple.cpp
 * @brief Simplified menu implementation - keeps all menu structure intact
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "carmaintenance_simple.h"

int currentUserID = -1;

/**
 * @brief Clears the screen based on the operating system
 */
void clear_screen()
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

/**
 * @brief Clears input buffer to prevent scanf issues
 */
void clear_input_buffer()
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}

/**
 * @brief Pauses the screen and waits for user input
 */
void pause_screen()
{
    printf("\nPress Enter to continue...");
    clear_input_buffer();
    getchar();
}

/**
 * @brief Prints a centered title with a thin frame
 */
void print_centered_frame(const char *title)
{
    clear_screen();
    int width = 80;
    int len = strlen(title);
    int padding = (width - len - 2) / 2;

    for (int i = 0; i < 5; i++)
        printf("\n");
    printf("\n");

    for (int i = 0; i < width; i++)
        printf("-");
    printf("\n");
    printf("|%*s%*s|\n", width - 2, "", 0, "");
    printf("|%*s%s%*s|\n", padding, "", title, width - len - padding - 2, "");
    printf("|%*s%*s|\n", width - 2, "", 0, "");

    for (int i = 0; i < width; i++)
        printf("-");
    printf("\n");
}

/**
 * @brief Prints a centered menu option
 */
void print_centered_option(const char *option)
{
    int width = 80;
    int len = strlen(option);
    int padding = (width - len) / 2;
    printf("%*s\n", padding + len, option);
}

/**
 * @brief Displays the main menu
 */
void main_menu()
{
    char choice[10];

    while (1)
    {
        print_centered_frame("Main Menu");

        if (currentUserID == -1)
        {
            print_centered_option("1. User Authentication");
            print_centered_option("0. Exit");
            printf("\nPlease select an option: ");
            scanf("%9s", choice);
            clear_input_buffer();

            if (strcmp(choice, "1") == 0)
            {
                user_authentication_menu();
            }
            else if (strcmp(choice, "0") == 0)
            {
                printf("Exiting...\n");
                pause_screen();
                break;
            }
            else
            {
                printf("Invalid option, please try again.\n");
                pause_screen();
            }
        }
        else
        {
            print_centered_option("2. Service History Tracking");
            print_centered_option("3. Maintenance Reminders");
            print_centered_option("4. Expense Logging");
            print_centered_option("5. Fuel Efficiency Reports");
            print_centered_option("6. Diagnostic Tools");
            print_centered_option("7. Component Status");
            print_centered_option("8. Logout");
            print_centered_option("0. Exit");
            printf("\nPlease select an option: ");
            scanf("%9s", choice);
            clear_input_buffer();

            if (strcmp(choice, "2") == 0)
            {
                service_history_menu();
            }
            else if (strcmp(choice, "3") == 0)
            {
                maintenance_reminders_menu();
            }
            else if (strcmp(choice, "4") == 0)
            {
                expense_logging_menu();
            }
            else if (strcmp(choice, "5") == 0)
            {
                fuel_efficiency_menu();
            }
            else if (strcmp(choice, "6") == 0)
            {
                diagnostic_tools_menu();
            }
            else if (strcmp(choice, "7") == 0)
            {
                component_status_menu();
            }
            else if (strcmp(choice, "8") == 0)
            {
                currentUserID = -1;
                printf("Logged out successfully.\n");
                pause_screen();
            }
            else if (strcmp(choice, "0") == 0)
            {
                printf("Exiting...\n");
                pause_screen();
                break;
            }
            else
            {
                printf("Invalid option, please try again.\n");
                pause_screen();
            }
        }
    }
}

/**
 * @brief User authentication menu
 */
void user_authentication_menu()
{
    clear_screen();
    char choice[10];
    print_centered_frame("User Authentication");
    print_centered_option("1. Login");
    print_centered_option("2. Register");
    print_centered_option("3. Guest Mode");
    print_centered_option("0. Back to Main Menu");
    printf("\nPlease select an option: ");
    scanf("%9s", choice);
    clear_input_buffer();

    if (strcmp(choice, "1") == 0)
    {
        login();
        pause_screen();
    }
    else if (strcmp(choice, "2") == 0)
    {
        register_user();
        pause_screen();
    }
    else if (strcmp(choice, "3") == 0)
    {
        guest_mode();
        pause_screen();
    }
    else if (strcmp(choice, "0") == 0)
    {
        return;
    }
    else
    {
        printf("Invalid option.\n");
        pause_screen();
    }
}

/**
 * @brief Service history menu
 */
void service_history_menu()
{
    clear_screen();
    char choice[10];

    if (currentUserID == -1)
    {
        printf("Please log in first.\n");
        pause_screen();
        return;
    }

    print_centered_frame("Service History Tracking");
    print_centered_option("1. Log Service");
    print_centered_option("2. View Service History");
    print_centered_option("3. Edit Service Entry");
    print_centered_option("4. Delete Service Entry");
    print_centered_option("0. Back to Main Menu");
    printf("\nPlease select an option: ");
    scanf("%9s", choice);
    clear_input_buffer();

    if (strcmp(choice, "1") == 0)
    {
        log_service();
    }
    else if (strcmp(choice, "2") == 0)
    {
        view_service_history();
    }
    else if (strcmp(choice, "3") == 0)
    {
        edit_service_entry();
    }
    else if (strcmp(choice, "4") == 0)
    {
        delete_service_entry();
    }
    else if (strcmp(choice, "0") == 0)
    {
        return;
    }
    else
    {
        printf("Invalid option.\n");
    }

    pause_screen();
}

/**
 * @brief Maintenance reminders menu
 */
void maintenance_reminders_menu()
{
    clear_screen();
    char choice[10];

    if (currentUserID == -1)
    {
        printf("Please log in first.\n");
        pause_screen();
        return;
    }

    print_centered_frame("Maintenance Reminders");
    print_centered_option("1. Set Reminder");
    print_centered_option("2. View Reminders");
    print_centered_option("3. Edit Reminder");
    print_centered_option("4. Delete Reminder");
    print_centered_option("0. Back to Main Menu");
    printf("\nPlease select an option: ");
    scanf("%9s", choice);
    clear_input_buffer();

    if (strcmp(choice, "1") == 0)
    {
        add_reminder();
    }
    else if (strcmp(choice, "2") == 0)
    {
        view_reminders();
    }
    else if (strcmp(choice, "3") == 0)
    {
        edit_reminder();
    }
    else if (strcmp(choice, "4") == 0)
    {
        delete_reminder();
    }
    else if (strcmp(choice, "0") == 0)
    {
        return;
    }
    else
    {
        printf("Invalid option.\n");
    }

    pause_screen();
}

/**
 * @brief Expense logging menu
 */
void expense_logging_menu()
{
    clear_screen();
    char choice[10];

    if (currentUserID == -1)
    {
        printf("Please log in first.\n");
        pause_screen();
        return;
    }

    print_centered_frame("Expense Logging");
    print_centered_option("1. Log Expense");
    print_centered_option("2. View Expenses");
    print_centered_option("3. Generate Expense Report");
    print_centered_option("0. Back to Main Menu");
    printf("\nPlease select an option: ");
    scanf("%9s", choice);
    clear_input_buffer();

    if (strcmp(choice, "1") == 0)
    {
        log_expense();
    }
    else if (strcmp(choice, "2") == 0)
    {
        view_expenses();
    }
    else if (strcmp(choice, "3") == 0)
    {
        generate_expense_report();
    }
    else if (strcmp(choice, "0") == 0)
    {
        return;
    }
    else
    {
        printf("Invalid option.\n");
    }

    pause_screen();
}

/**
 * @brief Fuel efficiency menu
 */
void fuel_efficiency_menu()
{
    clear_screen();
    char choice[10];

    if (currentUserID == -1)
    {
        printf("Please log in first.\n");
        pause_screen();
        return;
    }

    print_centered_frame("Fuel Efficiency Reports");
    print_centered_option("1. Add Fuel Record");
    print_centered_option("2. Generate Fuel Efficiency Report");
    print_centered_option("0. Back to Main Menu");
    printf("\nPlease select an option: ");
    scanf("%9s", choice);
    clear_input_buffer();

    if (strcmp(choice, "1") == 0)
    {
        add_fuel_record();
    }
    else if (strcmp(choice, "2") == 0)
    {
        generate_fuel_efficiency_report();
    }
    else if (strcmp(choice, "0") == 0)
    {
        return;
    }
    else
    {
        printf("Invalid option.\n");
    }

    pause_screen();
}

/**
 * @brief Diagnostic tools menu
 */
void diagnostic_tools_menu()
{
    clear_screen();
    char choice[10];

    if (currentUserID == -1)
    {
        printf("Please log in first.\n");
        pause_screen();
        return;
    }

    print_centered_frame("Diagnostic Tools");
    print_centered_option("1. Add Diagnostic Entry");
    print_centered_option("2. Scan Performance");
    print_centered_option("3. Show Error Codes");
    print_centered_option("4. Clear Diagnostic Logs");
    print_centered_option("0. Back to Main Menu");
    printf("\nPlease select an option: ");
    scanf("%9s", choice);
    clear_input_buffer();

    if (strcmp(choice, "1") == 0)
    {
        add_diagnostic_for_the_car();
    }
    else if (strcmp(choice, "2") == 0)
    {
        scan_performance_to_car();
    }
    else if (strcmp(choice, "3") == 0)
    {
        show_error_the_car();
    }
    else if (strcmp(choice, "4") == 0)
    {
        clear_log_the_car();
    }
    else if (strcmp(choice, "0") == 0)
    {
        return;
    }
    else
    {
        printf("Invalid option.\n");
    }

    pause_screen();
}

/**
 * @brief Component status menu
 */
void component_status_menu()
{
    clear_screen();
    char choice[10];

    if (currentUserID == -1)
    {
        printf("Please log in first.\n");
        pause_screen();
        return;
    }

    print_centered_frame("Component Status");
    print_centered_option("1. Add Component Status");
    print_centered_option("2. View Component Status");
    print_centered_option("3. Update Component Status");
    print_centered_option("4. Delete Component Status");
    print_centered_option("0. Back to Main Menu");
    printf("\nPlease select an option: ");
    scanf("%9s", choice);
    clear_input_buffer();

    if (strcmp(choice, "1") == 0)
    {
        add_component_status();
    }
    else if (strcmp(choice, "2") == 0)
    {
        view_component_status();
    }
    else if (strcmp(choice, "3") == 0)
    {
        update_component_status();
    }
    else if (strcmp(choice, "4") == 0)
    {
        delete_component_status();
    }
    else if (strcmp(choice, "0") == 0)
    {
        return;
    }
    else
    {
        printf("Invalid option.\n");
    }

    pause_screen();
}
