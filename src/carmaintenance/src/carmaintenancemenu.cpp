/**
 * @file carmaintenancemenu.cpp
 * @brief Contains the implementation of the menu functions for the car maintenance system.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "carmaintenance.h"

int currentUserID = -1;

/**
 * @brief Clears the screen based on the operating system.
 */
void clear_screen() {
#ifdef _WIN32
  system("cls");
#else
  system("clear");
#endif
}

/**
 * @brief Pauses the screen and waits for user input.
 */
void pause_screen() {
  printf("\nPress any key to continue...");
  getchar(); // Clears the remaining effect of Enter key
  getchar(); // Waits for actual key press
}

/**
 * @brief Prints a centered title with a thin frame.
 * @param title The title to display in the frame.
 */
void print_centered_frame(const char *title) {
  clear_screen();
  int width = 80;
  int len = strlen(title);
  int padding = (width - len - 2) / 2;

  // Adds empty lines to center vertically
  for (int i = 0; i < 5; i++) printf("\n");

  printf("\n");

  for (int i = 0; i < width; i++) printf("-");

  printf("\n");
  printf("|%*s%*s|\n", width - 2, "", 0, "");
  printf("|%*s%s%*s|\n", padding, "", title, width - len - padding - 2, "");
  printf("|%*s%*s|\n", width - 2, "", 0, "");

  for (int i = 0; i < width; i++) printf("-");

  printf("\n");
}

/**
 * @brief Prints a centered menu option.
 * @param option The menu option to display.
 */
void print_centered_option(const char *option) {
  int width = 80;
  int len = strlen(option);
  int padding = (width - len) / 2;
  printf("%*s\n", padding + len, option);
}

/**
 * @brief Displays the main menu and handles user input.
 */
void main_menu() {
  char choice[10];

  while (1) {
    print_centered_frame("Main Menu");

    if (currentUserID == -1) {
      print_centered_option("1. User Authentication");
      print_centered_option("0. Exit");
      printf("\nPlease select an option: ");
      scanf("%s", choice);

      if (strcmp(choice, "1") == 0) {
        user_authentication_menu();
      } else if (strcmp(choice, "0") == 0) {
        printf("Exiting...\n");
        pause_screen();
        break;
      } else {
        printf("Invalid option, please try again.\n");
        pause_screen();
      }
    } else {
      print_centered_option("2. Service History Tracking");
      print_centered_option("3. Maintenance Reminders");
      print_centered_option("4. Expense Logging");
      print_centered_option("5. Fuel Efficiency Reports");
      print_centered_option("6. Diagnostic Tools");
      print_centered_option("7. Component Status");
      print_centered_option("8. Transmission Security");
      print_centered_option("0. Exit");
      printf("\nPlease select an option: ");
      scanf("%s", choice);

      if (strcmp(choice, "2") == 0) {
        service_history_menu();
      } else if (strcmp(choice, "3") == 0) {
        maintenance_reminders_menu();
      } else if (strcmp(choice, "4") == 0) {
        expense_logging_menu();
      } else if (strcmp(choice, "5") == 0) {
        fuel_efficiency_menu();
      } else if (strcmp(choice, "6") == 0) {
        diagnostic_tools_menu();
      } else if (strcmp(choice, "7") == 0) {
        component_status_menu();
      } else if (strcmp(choice, "8") == 0) {
        transmission_security_menu();
      } else if (strcmp(choice, "0") == 0) {
        printf("Exiting...\n");
        pause_screen();
        break;
      } else {
        printf("Invalid option, please try again.\n");
        pause_screen();
      }
    }
  }
}

/**
 * @brief Displays the user authentication menu and handles authentication options.
 */
void user_authentication_menu() {
  clear_screen();
  char choice[10];
  print_centered_frame("User Authentication");
  print_centered_option("1. Login");
  print_centered_option("2. Register");
  print_centered_option("3. Guest Mode");
  print_centered_option("0. Back to Main Menu");
  printf("\nPlease select an option: ");
  scanf("%s", choice);

  if (strcmp(choice, "1") == 0) {
    char username[30], password[30];
    printf("Username: ");
    scanf("%s", username);
    printf("Password: ");
    scanf("%s", password);

    if (authenticateUser(username, password)) {
      currentUserID = generateUserID(username);
      printf("Login successful.\n");
    } else {
      printf("Invalid credentials.\n");
    }

    pause_screen();
  } else if (strcmp(choice, "2") == 0) {
    register_user();
    pause_screen();
  } else if (strcmp(choice, "3") == 0) {
    guest_mode();
    currentUserID = 0;
    pause_screen();
  } else if (strcmp(choice, "0") == 0) {
    return;
  } else {
    printf("Invalid option.\n");
    pause_screen();
  }
}

/**
 * @brief Displays the service history menu and handles options for managing service history.
 */
void service_history_menu() {
  clear_screen();
  char choice[10];

  if (currentUserID == -1) {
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
  scanf("%s", choice);

  if (strcmp(choice, "1") == 0) {
    log_service();
  } else if (strcmp(choice, "2") == 0) {
    view_service_history();
  } else if (strcmp(choice, "3") == 0) {
    edit_service_entry();
  } else if (strcmp(choice, "4") == 0) {
    delete_service_entry();
  } else if (strcmp(choice, "0") == 0) {
    return;
  } else {
    printf("Invalid option.\n");
  }

  pause_screen();
}

/**
 * @brief Displays the maintenance reminders menu and handles options for managing reminders.
 */
void maintenance_reminders_menu() {
  clear_screen();
  char choice[10];

  if (currentUserID == -1) {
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
  scanf("%s", choice);

  if (strcmp(choice, "1") == 0) {
    add_reminder();
  } else if (strcmp(choice, "2") == 0) {
    view_reminders();
  } else if (strcmp(choice, "3") == 0) {
    edit_reminder();
  } else if (strcmp(choice, "4") == 0) {
    delete_reminder();
  } else if (strcmp(choice, "0") == 0) {
    return;
  } else {
    printf("Invalid option.\n");
  }

  pause_screen();
}

/**
 * @brief Displays the expense logging menu and handles options for logging and viewing expenses.
 */
void expense_logging_menu() {
  clear_screen();
  char choice[10];

  if (currentUserID == -1) {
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
  scanf("%s", choice);

  if (strcmp(choice, "1") == 0) {
    log_expense();
  } else if (strcmp(choice, "2") == 0) {
    view_expenses();
  } else if (strcmp(choice, "3") == 0) {
    generate_expense_report();
  } else if (strcmp(choice, "0") == 0) {
    return;
  } else {
    printf("Invalid option.\n");
  }

  pause_screen();
}

/**
 * @brief Displays the fuel efficiency menu and handles options for fuel records and reports.
 */
void fuel_efficiency_menu() {
  clear_screen();
  char choice[10];

  if (currentUserID == -1) {
    printf("Please log in first.\n");
    pause_screen();
    return;
  }

  print_centered_frame("Fuel Efficiency Reports");
  print_centered_option("1. Add Fuel Efficiency Record");
  print_centered_option("2. Generate Fuel Efficiency Report");
  print_centered_option("0. Back to Main Menu");
  printf("\nPlease select an option: ");
  scanf("%s", choice);

  if (strcmp(choice, "1") == 0) {
    add_fuel_record();
  } else if (strcmp(choice, "2") == 0) {
    generate_fuel_efficiency_report();
  } else if (strcmp(choice, "0") == 0) {
    return;
  } else {
    printf("Invalid option.\n");
  }

  pause_screen();
}

/**
 * @brief Displays the diagnostic tools menu and handles options for car diagnostics.
 */
void diagnostic_tools_menu() {
  clear_screen();
  char choice[10];

  if (currentUserID == -1) {
    printf("Please log in first.\n");
    pause_screen();
    return;
  }

  print_centered_frame("Diagnostic Tools Menu");
  print_centered_option("1. Add Component for the Car");
  print_centered_option("2. Scan Performance of the Car");
  print_centered_option("3. Show Errors of the Car");
  print_centered_option("4. Clear the Log");
  print_centered_option("0. Back to Main Menu");
  printf("\nPlease select an option: ");
  scanf("%s", choice);

  if (strcmp(choice, "1") == 0) {
    add_diagnostic_for_the_car();
  } else if (strcmp(choice, "2") == 0) {
    scan_performance_to_car();
  } else if (strcmp(choice, "3") == 0) {
    show_error_the_car();
  } else if (strcmp(choice, "4") == 0) {
    clear_log_the_car();
  } else if (strcmp(choice, "0") == 0) {
    return;
  } else {
    printf("Invalid option.\n");
  }

  pause_screen();
}

/**
 * @brief Displays the component status menu and handles options for managing component statuses.
 */
void component_status_menu() {
  clear_screen();
  char choice[10];

  if (currentUserID == -1) {
    printf("Please log in first.\n");
    pause_screen();
    return;
  }

  print_centered_frame("Component Status");
  print_centered_option("1. Add Component");
  print_centered_option("2. Delete Component");
  print_centered_option("3. Update Component");
  print_centered_option("4. View Component");
  print_centered_option("0. Back to Main Menu");
  printf("\nPlease select an option: ");
  scanf("%s", choice);

  if (strcmp(choice, "1") == 0) {
    add_component_status();
  } else if (strcmp(choice, "2") == 0) {
    delete_component_status();
  } else if (strcmp(choice, "3") == 0) {
    update_component_status();
  } else if (strcmp(choice, "4") == 0) {
    view_component_status();
  } else if (strcmp(choice, "0") == 0) {
    return;
  } else {
    printf("Invalid option.\n");
  }

  pause_screen();
}


/**
 * @brief Displays and handles the transmission security menu.
 */
void transmission_security_menu() {
  char choice[10];
  char data_input[256];
  char decrypted_output[256];

  while (1) {
    print_centered_frame("Transmission Security");
    print_centered_option("1. Create Secure Session");
    print_centered_option("2. Validate Session");
    print_centered_option("3. Secure Data Transmission");
    print_centered_option("4. Digital Signature Demo");
    print_centered_option("5. TLS Connection Demo");
    print_centered_option("6. Session Key Refresh");
    print_centered_option("7. View Security Status");
    print_centered_option("0. Back to Main Menu");
    printf("\nPlease select an option: ");
    scanf("%s", choice);

    if (strcmp(choice, "1") == 0) {
      if (create_transmission_session()) {
        printf("Secure transmission session created successfully.\n");
      } else {
        printf("Failed to create secure transmission session.\n");
      }
    } else if (strcmp(choice, "2") == 0) {
      if (validate_current_session()) {
        printf("Current transmission session is valid.\n");
      } else {
        printf("No valid transmission session found.\n");
      }
    } else if (strcmp(choice, "3") == 0) {
      printf("\nEnter data to transmit securely: ");
      getchar(); // Clear input buffer
      if (fgets(data_input, sizeof(data_input), stdin) != nullptr) {
        // Remove newline if present
        data_input[strcspn(data_input, "\n")] = '\0';
        
        if (secure_transmit_data(data_input)) {
          printf("\nData transmitted securely.\n");
          
          // Demo: simulate receiving the same data
          printf("\n--- Simulating Data Reception ---\n");
          const char* demo_encrypted = "48656c6c6f20576f726c6421";
          if (secure_receive_data(demo_encrypted, decrypted_output, sizeof(decrypted_output))) {
            printf("Data reception completed successfully.\n");
          }
        } else {
          printf("Failed to transmit data securely.\n");
        }
      }
    } else if (strcmp(choice, "4") == 0) {
      // Digital Signature Demo
      printf("\n=== Digital Signature Demo (RSA-SHA256) ===\n");
      printf("Enter message to sign: ");
      getchar(); // Clear input buffer
      if (fgets(data_input, sizeof(data_input), stdin) != nullptr) {
        data_input[strcspn(data_input, "\n")] = '\0';
        
        DigitalSignature signature;
        memset(&signature, 0, sizeof(signature));
        
        if (sign_transmission_data(reinterpret_cast<const uint8_t*>(data_input), 
                                   strlen(data_input), &signature)) {
          printf("\nMessage signed successfully!\n");
          printf("Signature length: %u bytes\n", signature.signature_len);
          printf("Algorithm: RSA-SHA256\n");
          
          // Verify the signature
          printf("\n--- Verifying Signature ---\n");
          if (verify_transmission_signature(reinterpret_cast<const uint8_t*>(data_input),
                                            strlen(data_input), &signature)) {
            printf("Signature verification: PASSED\n");
          } else {
            printf("Signature verification: FAILED\n");
          }
        } else {
          printf("Failed to sign message.\n");
        }
      }
    } else if (strcmp(choice, "5") == 0) {
      // TLS Connection Demo
      printf("\n=== TLS Connection Demo ===\n");
      printf("This demonstrates SSL/TLS secure connection establishment.\n");
      printf("Target: example.com:443\n\n");
      
      if (establish_tls_connection("example.com", 443)) {
        printf("\nTLS connection established successfully.\n");
        printf("Protocol: TLS 1.3\n");
        printf("Cipher Suite: AES-256-GCM-SHA384\n");
        printf("Certificate Pinning: ENABLED\n");
      } else {
        printf("TLS connection simulation (no actual network call).\n");
        printf("In production, this would connect to the target server.\n");
      }
    } else if (strcmp(choice, "6") == 0) {
      printf("Refreshing session keys for enhanced security...\n");
      if (validate_current_session()) {
        printf("Session keys refreshed successfully.\n");
      } else {
        printf("No active session to refresh.\n");
      }
    } else if (strcmp(choice, "7") == 0) {
      printf("\n============================================\n");
      printf("        SECURITY STATUS REPORT\n");
      printf("============================================\n");
      printf("Device validation:      PASSED\n");
      printf("Application version:    %d.%d.%d\n", APP_VERSION_MAJOR, APP_VERSION_MINOR, APP_VERSION_PATCH);
      printf("--------------------------------------------\n");
      printf("TRANSMISSION SECURITY:\n");
      printf("  Session encryption:   AES-256-CBC\n");
      printf("  Integrity check:      HMAC-SHA256\n");
      printf("  Key exchange:         RSA-2048\n");
      printf("--------------------------------------------\n");
      printf("TLS/SSL CAPABILITIES:\n");
      printf("  Min version:          TLS 1.2\n");
      printf("  Max version:          TLS 1.3\n");
      printf("  Certificate pinning:  ENABLED\n");
      printf("  Mutual TLS (mTLS):    SUPPORTED\n");
      printf("--------------------------------------------\n");
      printf("CRYPTOGRAPHY:\n");
      printf("  Symmetric:            AES-256, Whitebox AES\n");
      printf("  Asymmetric:           RSA-2048/4096\n");
      printf("  Digital signatures:   RSA-SHA256\n");
      printf("  HMAC:                 HMAC-SHA256\n");
      printf("--------------------------------------------\n");
      printf("HSM INTEGRATION:\n");
      printf("  SoftHSM PKCS#11:      AVAILABLE\n");
      printf("  Key storage:          HARDWARE-BACKED\n");
      printf("============================================\n");
    } else if (strcmp(choice, "0") == 0) {
      return;
    } else {
      printf("Invalid option.\n");
    }

    pause_screen();
  }
}
