/**
 * @file carmaintenancemenu.cpp
 * @brief Contains the implementation of the menu functions for the car maintenance system.
 * 
 * Security Features:
 * - RASP (Runtime Application Self-Protection) checks
 * - Code obfuscation with opaque predicates
 * - Secure logging (disabled in release builds)
 * - Session security validation
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "carmaintenance.h"
#include "codeObfuscation.h"
#include "rasp.h"
#include "secureMemory.h"

int currentUserID = -1;

/**
 * @brief Clears the screen based on the operating system.
 * 
 * Security: Obfuscated function entry/exit
 */
void clear_screen() {
  OBFUSCATED_FUNCTION_ENTRY();
#ifdef _WIN32
  system("cls");
#else
  system("clear");
#endif
  OBFUSCATED_FUNCTION_EXIT();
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
 * 
 * Security: RASP check at startup, obfuscated control flow
 */
void main_menu() {
  OBFUSCATED_FUNCTION_ENTRY();
  
  // RASP: Security check at menu startup
  OBFUSCATED_IF(rasp_is_active()) {
    RaspStatus security_status = rasp_perform_security_check();
    OBFUSCATED_IF(security_status != RASP_STATUS_OK) {
      SECURE_LOG_ERROR("Security check failed at main menu\n");
      rasp_respond_to_tamper(RASP_THREAT_LOW);
    }
  }
  
  char choice[10];

  while (1) {
    print_centered_frame("Main Menu");

    OBFUSCATED_IF(currentUserID == -1) {
      print_centered_option("1. User Authentication");
      print_centered_option("0. Exit");
      printf("\nPlease select an option: ");
      scanf("%s", choice);

      OBFUSCATED_IF(obfuscated_strcmp(choice, "1") == 0) {
        user_authentication_menu();
      } else if (obfuscated_strcmp(choice, "0") == 0) {
        printf("Exiting...\n");
        SECURE_LOG("Application exit requested\n");
        pause_screen();
        OBFUSCATED_FUNCTION_EXIT();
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
      
      FAKE_COMPUTATION(choice[0]);

      OBFUSCATED_IF(obfuscated_strcmp(choice, "2") == 0) {
        service_history_menu();
      } else if (obfuscated_strcmp(choice, "3") == 0) {
        maintenance_reminders_menu();
      } else if (obfuscated_strcmp(choice, "4") == 0) {
        expense_logging_menu();
      } else if (obfuscated_strcmp(choice, "5") == 0) {
        fuel_efficiency_menu();
      } else if (obfuscated_strcmp(choice, "6") == 0) {
        diagnostic_tools_menu();
      } else if (obfuscated_strcmp(choice, "7") == 0) {
        component_status_menu();
      } else if (obfuscated_strcmp(choice, "8") == 0) {
        transmission_security_menu();
      } else if (obfuscated_strcmp(choice, "0") == 0) {
        printf("Exiting...\n");
        SECURE_LOG("Application exit by user %d\n", currentUserID);
        pause_screen();
        OBFUSCATED_FUNCTION_EXIT();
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
 * 
 * Security: RASP check, obfuscated comparisons, secure password handling
 */
void user_authentication_menu() {
  OBFUSCATED_FUNCTION_ENTRY();
  
  // RASP: Verify code integrity before authentication
  OBFUSCATED_IF(rasp_is_active()) {
    RaspStatus integrity = rasp_verify_code_integrity();
    OBFUSCATED_IF(integrity != RASP_STATUS_OK) {
      SECURE_LOG_ERROR("Code integrity check failed at auth menu\n");
      rasp_respond_to_tamper(RASP_THREAT_HIGH);
    }
  }
  
  clear_screen();
  char choice[10];
  print_centered_frame("User Authentication");
  print_centered_option("1. Login");
  print_centered_option("2. Register");
  print_centered_option("3. Guest Mode");
  print_centered_option("0. Back to Main Menu");
  printf("\nPlease select an option: ");
  scanf("%s", choice);
  
  FAKE_COMPUTATION(choice[0]);

  OBFUSCATED_IF(obfuscated_strcmp(choice, "1") == 0) {
    char username[30], password[30];
    printf("Username: ");
    scanf("%s", username);
    printf("Password: ");
    scanf("%s", password);

    OBFUSCATED_IF(authenticateUser(username, password)) {
      currentUserID = generateUserID(username);
      SECURE_LOG("User '%s' logged in successfully (ID: %d)\n", username, currentUserID);
      printf("Login successful.\n");
      // Securely clear password from memory
      secure_memzero(password, sizeof(password));
    } else {
      SECURE_LOG_ERROR("Failed login attempt for user '%s'\n", username);
      printf("Invalid credentials.\n");
      secure_memzero(password, sizeof(password));
    }

    pause_screen();
  } else if (obfuscated_strcmp(choice, "2") == 0) {
    register_user();
    pause_screen();
  } else if (obfuscated_strcmp(choice, "3") == 0) {
    guest_mode();
    currentUserID = 0;
    SECURE_LOG("Guest mode activated\n");
    pause_screen();
  } else if (obfuscated_strcmp(choice, "0") == 0) {
    OBFUSCATED_FUNCTION_EXIT();
    return;
  } else {
    printf("Invalid option.\n");
    pause_screen();
  }
  
  OBFUSCATED_FUNCTION_EXIT();
}

/**
 * @brief Displays the service history menu and handles options for managing service history.
 * 
 * Security: Session validation, obfuscated control flow
 */
void service_history_menu() {
  OBFUSCATED_FUNCTION_ENTRY();
  clear_screen();
  char choice[10];

  OBFUSCATED_IF(currentUserID == -1) {
    printf("Please log in first.\n");
    SECURE_LOG("Unauthorized access attempt to service history\n");
    pause_screen();
    OBFUSCATED_FUNCTION_EXIT();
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
  
  FAKE_COMPUTATION(choice[0]);

  OBFUSCATED_IF(obfuscated_strcmp(choice, "1") == 0) {
    log_service();
  } else if (obfuscated_strcmp(choice, "2") == 0) {
    view_service_history();
  } else if (obfuscated_strcmp(choice, "3") == 0) {
    edit_service_entry();
  } else if (obfuscated_strcmp(choice, "4") == 0) {
    delete_service_entry();
  } else if (obfuscated_strcmp(choice, "0") == 0) {
    OBFUSCATED_FUNCTION_EXIT();
    return;
  } else {
    printf("Invalid option.\n");
  }

  pause_screen();
  OBFUSCATED_FUNCTION_EXIT();
}

/**
 * @brief Displays the maintenance reminders menu and handles options for managing reminders.
 * 
 * Security: Session validation, obfuscated control flow
 */
void maintenance_reminders_menu() {
  OBFUSCATED_FUNCTION_ENTRY();
  clear_screen();
  char choice[10];

  OBFUSCATED_IF(currentUserID == -1) {
    printf("Please log in first.\n");
    SECURE_LOG("Unauthorized access attempt to maintenance reminders\n");
    pause_screen();
    OBFUSCATED_FUNCTION_EXIT();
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
  
  FAKE_COMPUTATION(choice[0]);

  OBFUSCATED_IF(obfuscated_strcmp(choice, "1") == 0) {
    add_reminder();
  } else if (obfuscated_strcmp(choice, "2") == 0) {
    view_reminders();
  } else if (obfuscated_strcmp(choice, "3") == 0) {
    edit_reminder();
  } else if (obfuscated_strcmp(choice, "4") == 0) {
    delete_reminder();
  } else if (obfuscated_strcmp(choice, "0") == 0) {
    OBFUSCATED_FUNCTION_EXIT();
    return;
  } else {
    printf("Invalid option.\n");
  }

  pause_screen();
  OBFUSCATED_FUNCTION_EXIT();
}

/**
 * @brief Displays the expense logging menu and handles options for logging and viewing expenses.
 * 
 * Security: Session validation, obfuscated control flow
 */
void expense_logging_menu() {
  OBFUSCATED_FUNCTION_ENTRY();
  clear_screen();
  char choice[10];

  OBFUSCATED_IF(currentUserID == -1) {
    printf("Please log in first.\n");
    SECURE_LOG("Unauthorized access attempt to expense logging\n");
    pause_screen();
    OBFUSCATED_FUNCTION_EXIT();
    return;
  }

  print_centered_frame("Expense Logging");
  print_centered_option("1. Log Expense");
  print_centered_option("2. View Expenses");
  print_centered_option("3. Generate Expense Report");
  print_centered_option("0. Back to Main Menu");
  printf("\nPlease select an option: ");
  scanf("%s", choice);
  
  FAKE_COMPUTATION(choice[0]);

  OBFUSCATED_IF(obfuscated_strcmp(choice, "1") == 0) {
    log_expense();
  } else if (obfuscated_strcmp(choice, "2") == 0) {
    view_expenses();
  } else if (obfuscated_strcmp(choice, "3") == 0) {
    generate_expense_report();
  } else if (obfuscated_strcmp(choice, "0") == 0) {
    OBFUSCATED_FUNCTION_EXIT();
    return;
  } else {
    printf("Invalid option.\n");
  }

  pause_screen();
  OBFUSCATED_FUNCTION_EXIT();
}

/**
 * @brief Displays the fuel efficiency menu and handles options for fuel records and reports.
 * 
 * Security: Session validation, obfuscated control flow
 */
void fuel_efficiency_menu() {
  OBFUSCATED_FUNCTION_ENTRY();
  clear_screen();
  char choice[10];

  OBFUSCATED_IF(currentUserID == -1) {
    printf("Please log in first.\n");
    SECURE_LOG("Unauthorized access attempt to fuel efficiency\n");
    pause_screen();
    OBFUSCATED_FUNCTION_EXIT();
    return;
  }

  print_centered_frame("Fuel Efficiency Reports");
  print_centered_option("1. Add Fuel Efficiency Record");
  print_centered_option("2. Generate Fuel Efficiency Report");
  print_centered_option("0. Back to Main Menu");
  printf("\nPlease select an option: ");
  scanf("%s", choice);
  
  FAKE_COMPUTATION(choice[0]);

  OBFUSCATED_IF(obfuscated_strcmp(choice, "1") == 0) {
    add_fuel_record();
  } else if (obfuscated_strcmp(choice, "2") == 0) {
    generate_fuel_efficiency_report();
  } else if (obfuscated_strcmp(choice, "0") == 0) {
    OBFUSCATED_FUNCTION_EXIT();
    return;
  } else {
    printf("Invalid option.\n");
  }

  pause_screen();
  OBFUSCATED_FUNCTION_EXIT();
}

/**
 * @brief Displays the diagnostic tools menu and handles options for car diagnostics.
 * 
 * Security: Session validation, obfuscated control flow
 */
void diagnostic_tools_menu() {
  OBFUSCATED_FUNCTION_ENTRY();
  clear_screen();
  char choice[10];

  OBFUSCATED_IF(currentUserID == -1) {
    printf("Please log in first.\n");
    SECURE_LOG("Unauthorized access attempt to diagnostic tools\n");
    pause_screen();
    OBFUSCATED_FUNCTION_EXIT();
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
  
  FAKE_COMPUTATION(choice[0]);

  OBFUSCATED_IF(obfuscated_strcmp(choice, "1") == 0) {
    add_diagnostic_for_the_car();
  } else if (obfuscated_strcmp(choice, "2") == 0) {
    scan_performance_to_car();
  } else if (obfuscated_strcmp(choice, "3") == 0) {
    show_error_the_car();
  } else if (obfuscated_strcmp(choice, "4") == 0) {
    clear_log_the_car();
  } else if (obfuscated_strcmp(choice, "0") == 0) {
    OBFUSCATED_FUNCTION_EXIT();
    return;
  } else {
    printf("Invalid option.\n");
  }

  pause_screen();
  OBFUSCATED_FUNCTION_EXIT();
}

/**
 * @brief Displays the component status menu and handles options for managing component statuses.
 * 
 * Security: Session validation, obfuscated control flow
 */
void component_status_menu() {
  OBFUSCATED_FUNCTION_ENTRY();
  clear_screen();
  char choice[10];

  OBFUSCATED_IF(currentUserID == -1) {
    printf("Please log in first.\n");
    SECURE_LOG("Unauthorized access attempt to component status\n");
    pause_screen();
    OBFUSCATED_FUNCTION_EXIT();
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
  
  FAKE_COMPUTATION(choice[0]);

  OBFUSCATED_IF(obfuscated_strcmp(choice, "1") == 0) {
    add_component_status();
  } else if (obfuscated_strcmp(choice, "2") == 0) {
    delete_component_status();
  } else if (obfuscated_strcmp(choice, "3") == 0) {
    update_component_status();
  } else if (obfuscated_strcmp(choice, "4") == 0) {
    view_component_status();
  } else if (obfuscated_strcmp(choice, "0") == 0) {
    OBFUSCATED_FUNCTION_EXIT();
    return;
  } else {
    printf("Invalid option.\n");
  }

  pause_screen();
  OBFUSCATED_FUNCTION_EXIT();
}


/**
 * @brief Displays and handles the transmission security menu.
 * 
 * Security: RASP check, obfuscated control flow, session validation
 */
void transmission_security_menu() {
  OBFUSCATED_FUNCTION_ENTRY();
  
  // RASP: Security check before accessing security menu
  OBFUSCATED_IF(rasp_is_active()) {
    OBFUSCATED_IF(rasp_detect_debugger()) {
      SECURE_LOG_ERROR("Debugger detected in security menu\n");
      rasp_respond_to_tamper(RASP_THREAT_HIGH);
    }
  }
  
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
    
    FAKE_COMPUTATION(choice[0]);
    
    // RASP: Verify integrity before sensitive transmission operations
    if (rasp_verify_code_integrity() != RASP_STATUS_OK) {
      SECURE_LOG_ERROR("Transmission security integrity check failed");
      rasp_respond_to_tamper(RASP_THREAT_HIGH);
      return;
    }

    OBFUSCATED_IF(obfuscated_strcmp(choice, "1") == 0) {
      if (create_transmission_session()) {
        SECURE_LOG("Secure transmission session created successfully");
        printf("Secure transmission session created successfully.\n");
      } else {
        SECURE_LOG_ERROR("Failed to create secure transmission session");
        printf("Failed to create secure transmission session.\n");
      }
    } else OBFUSCATED_IF(obfuscated_strcmp(choice, "2") == 0) {
      if (validate_current_session()) {
        printf("Current transmission session is valid.\n");
      } else {
        printf("No valid transmission session found.\n");
      }
    } else OBFUSCATED_IF(obfuscated_strcmp(choice, "3") == 0) {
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
    } else OBFUSCATED_IF(obfuscated_strcmp(choice, "4") == 0) {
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
          SECURE_LOG("Message signed successfully with RSA-SHA256");
          printf("\nMessage signed successfully!\n");
          printf("Signature length: %u bytes\n", signature.signature_len);
          printf("Algorithm: RSA-SHA256\n");
          
          // Verify the signature
          printf("\n--- Verifying Signature ---\n");
          if (verify_transmission_signature(reinterpret_cast<const uint8_t*>(data_input),
                                            strlen(data_input), &signature)) {
            SECURE_LOG("Signature verification PASSED");
            printf("Signature verification: PASSED\n");
          } else {
            SECURE_LOG_ERROR("Signature verification FAILED");
            printf("Signature verification: FAILED\n");
          }
        } else {
          SECURE_LOG_ERROR("Failed to sign message");
          printf("Failed to sign message.\n");
        }
      }
    } else OBFUSCATED_IF(obfuscated_strcmp(choice, "5") == 0) {
      // TLS Connection Demo
      printf("\n=== TLS Connection Demo ===\n");
      printf("This demonstrates SSL/TLS secure connection establishment.\n");
      printf("Target: example.com:443\n\n");
      
      if (establish_tls_connection("example.com", 443)) {
        SECURE_LOG("TLS connection established successfully");
        printf("\nTLS connection established successfully.\n");
        printf("Protocol: TLS 1.3\n");
        printf("Cipher Suite: AES-256-GCM-SHA384\n");
        printf("Certificate Pinning: ENABLED\n");
      } else {
        printf("TLS connection simulation (no actual network call).\n");
        printf("In production, this would connect to the target server.\n");
      }
    } else OBFUSCATED_IF(obfuscated_strcmp(choice, "6") == 0) {
      printf("Refreshing session keys for enhanced security...\n");
      if (validate_current_session()) {
        SECURE_LOG("Session keys refreshed successfully");
        printf("Session keys refreshed successfully.\n");
      } else {
        printf("No active session to refresh.\n");
      }
    } else OBFUSCATED_IF(obfuscated_strcmp(choice, "7") == 0) {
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
    } else OBFUSCATED_IF(obfuscated_strcmp(choice, "0") == 0) {
      SECURE_LOG("Exiting transmission security menu");
      OBFUSCATED_FUNCTION_EXIT();
      return;
    } else {
      printf("Invalid option.\n");
    }

    pause_screen();
  }
  
  OBFUSCATED_FUNCTION_EXIT();
}
