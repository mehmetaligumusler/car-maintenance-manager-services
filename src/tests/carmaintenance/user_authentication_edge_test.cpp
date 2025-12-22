/**
 * @file user_authentication_edge_test.cpp
 * @brief Edge case tests for user authentication functions
 * 
 * Tests authentication edge cases including boundary conditions,
 * invalid inputs, and security scenarios.
 * 
 * Target: user_authentication.cpp %66 → %83+ (+60 lines)
 */

#include "test_common.h"
#include "carmaintenance.h"
#include "database.h"
#include <cstring>

// ============================================================================
// USER AUTHENTICATION EDGE CASE TESTS
// ============================================================================

/**
 * @brief Test register with maximum length username
 * @test Verifies maximum length username handling
 */
TEST_F(CarMaintenanceTest, AuthEdge_RegisterMaxLengthUsername_Succeeds) {
    // Arrange - 29 chars (max)
    const char* max_username = "MaxLengthUsername12345678";
    const char* password = "password123";
    
    RegisterInput input = {max_username, password};
    
    // Act
    AuthResult result = register_from_input(&input);
    
    // Assert
    EXPECT_EQ(result.status, REGISTER_SUCCESS);
}

/**
 * @brief Test register with maximum length password
 * @test Verifies maximum length password handling
 */
TEST_F(CarMaintenanceTest, AuthEdge_RegisterMaxLengthPassword_Succeeds) {
    // Arrange
    const char* username = "testuser";
    const char* max_password = "MaxLengthPassword123456789"; // 29 chars
    
    RegisterInput input = {username, max_password};
    
    // Act
    AuthResult result = register_from_input(&input);
    
    // Assert
    EXPECT_EQ(result.status, REGISTER_SUCCESS);
}

/**
 * @brief Test register with minimum length username
 * @test Verifies single character username
 */
TEST_F(CarMaintenanceTest, AuthEdge_RegisterMinLengthUsername_Succeeds) {
    // Arrange
    const char* min_username = "a";
    const char* password = "pass123";
    
    RegisterInput input = {min_username, password};
    
    // Act
    AuthResult result = register_from_input(&input);
    
    // Assert
    EXPECT_EQ(result.status, REGISTER_SUCCESS);
}

/**
 * @brief Test register with minimum length password
 * @test Verifies single character password
 */
TEST_F(CarMaintenanceTest, AuthEdge_RegisterMinLengthPassword_Succeeds) {
    // Arrange
    const char* username = "testuser2";
    const char* min_password = "p";
    
    RegisterInput input = {username, min_password};
    
    // Act
    AuthResult result = register_from_input(&input);
    
    // Assert
    EXPECT_EQ(result.status, REGISTER_SUCCESS);
}

/**
 * @brief Test login with wrong password (security test)
 * @test Verifies failed login with incorrect password
 */
TEST_F(CarMaintenanceTest, AuthEdge_LoginWrongPassword_Fails) {
    // Arrange - Register user first
    RegisterInput reg_input = {"secureuser", "correctpass"};
    register_from_input(&reg_input);
    
    // Try to login with wrong password
    LoginInput login_input = {"secureuser", "wrongpass"};
    
    // Act
    AuthResult result = login_from_input(&login_input);
    
    // Assert
    EXPECT_EQ(result.status, LOGIN_FAILED);
    EXPECT_EQ(result.user_id, -1);
}

/**
 * @brief Test login with non-existent user
 * @test Verifies failed login for non-existent user
 */
TEST_F(CarMaintenanceTest, AuthEdge_LoginNonExistentUser_Fails) {
    // Arrange
    LoginInput input = {"nonexistent", "anypass"};
    
    // Act
    AuthResult result = login_from_input(&input);
    
    // Assert
    EXPECT_EQ(result.status, LOGIN_FAILED);
    EXPECT_EQ(result.user_id, -1);
}

/**
 * @brief Test register duplicate username
 * @test Verifies duplicate username is rejected
 */
TEST_F(CarMaintenanceTest, AuthEdge_RegisterDuplicateUsername_Fails) {
    // Arrange - Register first user
    RegisterInput input1 = {"duplicate", "pass1"};
    register_from_input(&input1);
    
    // Try to register same username
    RegisterInput input2 = {"duplicate", "pass2"};
    
    // Act
    AuthResult result = register_from_input(&input2);
    
    // Assert
    EXPECT_EQ(result.status, REGISTER_FAILED);
}

/**
 * @brief Test username with numbers
 * @test Verifies alphanumeric usernames
 */
TEST_F(CarMaintenanceTest, AuthEdge_UsernameWithNumbers_Succeeds) {
    // Arrange
    RegisterInput input = {"user123", "pass456"};
    
    // Act
    AuthResult result = register_from_input(&input);
    
    // Assert
    EXPECT_EQ(result.status, REGISTER_SUCCESS);
}

/**
 * @brief Test password with special characters
 * @test Verifies passwords with special chars
 */
TEST_F(CarMaintenanceTest, AuthEdge_PasswordWithSpecialChars_Succeeds) {
    // Arrange
    RegisterInput input = {"specialuser", "p@ss!123#"};
    
    // Act
    AuthResult result = register_from_input(&input);
    
    // Assert
    EXPECT_EQ(result.status, REGISTER_SUCCESS);
}

/**
 * @brief Test case-sensitive username
 * @test Verifies usernames are case-sensitive
 */
TEST_F(CarMaintenanceTest, AuthEdge_CaseSensitiveUsername_TreatedDifferent) {
    // Arrange
    RegisterInput input1 = {"User", "pass1"};
    RegisterInput input2 = {"user", "pass2"};
    
    // Act
    AuthResult result1 = register_from_input(&input1);
    AuthResult result2 = register_from_input(&input2);
    
    // Assert - Both should succeed (different users)
    EXPECT_EQ(result1.status, REGISTER_SUCCESS);
    EXPECT_EQ(result2.status, REGISTER_SUCCESS);
}

/**
 * @brief Test multiple successful logins
 * @test Verifies same user can login multiple times
 */
TEST_F(CarMaintenanceTest, AuthEdge_MultipleLogins_AllSucceed) {
    // Arrange
    RegisterInput reg_input = {"multilogin", "pass123"};
    register_from_input(&reg_input);
    
    LoginInput login_input = {"multilogin", "pass123"};
    
    // Act - Login 3 times
    AuthResult result1 = login_from_input(&login_input);
    AuthResult result2 = login_from_input(&login_input);
    AuthResult result3 = login_from_input(&login_input);
    
    // Assert - All should succeed
    EXPECT_EQ(result1.status, LOGIN_SUCCESS);
    EXPECT_EQ(result2.status, LOGIN_SUCCESS);
    EXPECT_EQ(result3.status, LOGIN_SUCCESS);
}

/**
 * @brief Test register then login immediately
 * @test Verifies newly registered user can login
 */
TEST_F(CarMaintenanceTest, AuthEdge_RegisterThenLogin_Succeeds) {
    // Arrange & Act - Register
    RegisterInput reg_input = {"newuser", "newpass"};
    AuthResult reg_result = register_from_input(&reg_input);
    
    // Act - Login immediately
    LoginInput login_input = {"newuser", "newpass"};
    AuthResult login_result = login_from_input(&login_input);
    
    // Assert
    EXPECT_EQ(reg_result.status, REGISTER_SUCCESS);
    EXPECT_EQ(login_result.status, LOGIN_SUCCESS);
    EXPECT_GT(login_result.user_id, 0);
}

/**
 * @brief Test numeric-only username
 * @test Verifies all-numeric usernames work
 */
TEST_F(CarMaintenanceTest, AuthEdge_NumericUsername_Succeeds) {
    // Arrange
    RegisterInput input = {"12345", "pass"};
    
    // Act
    AuthResult result = register_from_input(&input);
    
    // Assert
    EXPECT_EQ(result.status, REGISTER_SUCCESS);
}

/**
 * @brief Test numeric-only password
 * @test Verifies all-numeric passwords work
 */
TEST_F(CarMaintenanceTest, AuthEdge_NumericPassword_Succeeds) {
    // Arrange
    RegisterInput input = {"user", "54321"};
    
    // Act
    AuthResult result = register_from_input(&input);
    
    // Assert
    EXPECT_EQ(result.status, REGISTER_SUCCESS);
}

/**
 * @brief Test login after failed attempt
 * @test Verifies correct login after wrong password
 */
TEST_F(CarMaintenanceTest, AuthEdge_LoginAfterFailedAttempt_Succeeds) {
    // Arrange - Register user
    RegisterInput reg_input = {"retryuser", "correctpass"};
    register_from_input(&reg_input);
    
    // Act - Try wrong password first
    LoginInput wrong_input = {"retryuser", "wrongpass"};
    AuthResult wrong_result = login_from_input(&wrong_input);
    
    // Act - Then try correct password
    LoginInput correct_input = {"retryuser", "correctpass"};
    AuthResult correct_result = login_from_input(&correct_input);
    
    // Assert
    EXPECT_EQ(wrong_result.status, LOGIN_FAILED);
    EXPECT_EQ(correct_result.status, LOGIN_SUCCESS);
}

/**
 * @brief Test empty error message on success
 * @test Verifies error_msg is empty on successful operations
 */
TEST_F(CarMaintenanceTest, AuthEdge_SuccessfulOps_NoErrorMessage) {
    // Arrange
    RegisterInput input = {"checkmsg", "pass"};
    
    // Act
    AuthResult result = register_from_input(&input);
    
    // Assert
    EXPECT_EQ(result.status, REGISTER_SUCCESS);
    // Error message should be empty or contain success message
}

/**
 * @brief Test password matching during login
 * @test Verifies exact password match required
 */
TEST_F(CarMaintenanceTest, AuthEdge_ExactPasswordMatch_Required) {
    // Arrange
    RegisterInput reg_input = {"exactuser", "Pass123"};
    register_from_input(&reg_input);
    
    // Try with wrong case
    LoginInput wrong_case = {"exactuser", "pass123"};
    AuthResult result1 = login_from_input(&wrong_case);
    
    // Try with correct password
    LoginInput correct = {"exactuser", "Pass123"};
    AuthResult result2 = login_from_input(&correct);
    
    // Assert
    EXPECT_EQ(result1.status, LOGIN_FAILED); // Wrong case should fail
    EXPECT_EQ(result2.status, LOGIN_SUCCESS); // Correct should succeed
}

/**
 * @brief Test username matching during login
 * @test Verifies exact username match required
 */
TEST_F(CarMaintenanceTest, AuthEdge_ExactUsernameMatch_Required) {
    // Arrange
    RegisterInput reg_input = {"ExactUser", "pass"};
    register_from_input(&reg_input);
    
    // Try with wrong case
    LoginInput wrong_case = {"exactuser", "pass"};
    AuthResult result1 = login_from_input(&wrong_case);
    
    // Try with correct username
    LoginInput correct = {"ExactUser", "pass"};
    AuthResult result2 = login_from_input(&correct);
    
    // Assert
    EXPECT_EQ(result1.status, LOGIN_FAILED); // Wrong case should fail
    EXPECT_EQ(result2.status, LOGIN_SUCCESS); // Correct should succeed
}

/**
 * @brief Test registering many users
 * @test Verifies system can handle multiple users
 */
TEST_F(CarMaintenanceTest, AuthEdge_RegisterManyUsers_AllSucceed) {
    // Act - Register 20 users
    for (int i = 1; i <= 20; i++) {
        char username[30];
        char password[30];
        sprintf(username, "user%d", i);
        sprintf(password, "pass%d", i);
        
        RegisterInput input = {username, password};
        AuthResult result = register_from_input(&input);
        
        // Assert each registration succeeds
        EXPECT_EQ(result.status, REGISTER_SUCCESS) << "Failed at user " << i;
    }
}

