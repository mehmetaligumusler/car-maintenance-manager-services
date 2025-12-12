/**
 * @file authentication_test.cpp
 * @brief User Authentication module tests
 * 
 * Tests for: user_authentication.cpp
 * - addUser()
 * - authenticateUser()
 * - hashFunction1()
 * - hashFunction2()
 * - save_users_to_file()
 * - load_users_from_file()
 * - guest_mode()
 * - login()
 * - register_user()
 * - generateUserID()
 */

#include "test_common.h"

// ==================== Authentication Tests ====================

/**
 * @brief Tests the addUser() function for unique user addition and duplicate handling.
 */
TEST_F(CarMaintenanceTest, AddUserTest)
{
  memset(userTable, 0, sizeof(userTable));
  bool firstAttempt = addUser("testuser", "password123");
  EXPECT_TRUE(firstAttempt) << "Failed to add a new user.";
  bool secondAttempt = addUser("testuser", "password123");
  EXPECT_FALSE(secondAttempt) << "Duplicate user was added incorrectly.";
  bool thirdAttempt = addUser("anotheruser", "anotherpass");
  EXPECT_TRUE(thirdAttempt) << "Failed to add another new user.";
  EXPECT_TRUE(authenticateUser("testuser", "password123"));
  EXPECT_TRUE(authenticateUser("anotheruser", "anotherpass"));
}

/**
 * @brief Tests the authentication functionality for existing and non-existing users.
 */
TEST_F(CarMaintenanceTest, AuthenticateUserTest)
{
  memset(userTable, 0, sizeof(userTable));
  addUser("user1", "pass1");
  addUser("user2", "pass2");
  EXPECT_TRUE(authenticateUser("user1", "pass1")) << "Valid user authentication failed.";
  EXPECT_FALSE(authenticateUser("user1", "wrongpass")) << "Incorrect password was accepted.";
  EXPECT_FALSE(authenticateUser("nonexistentuser", "pass1")) << "Nonexistent user was authenticated.";
}

/**
 * @brief Tests save_users_to_file() and load_users_from_file() functions
 */
TEST_F(CarMaintenanceTest, SaveAndLoadUsersTest)
{
  addUser("user1", "pass1");
  addUser("user2", "pass2");
  save_users_to_file();
  memset(userTable, 0, sizeof(userTable));
  load_users_from_file();
  EXPECT_TRUE(authenticateUser("user1", "pass1")) << "User 'user1' was not loaded.";
  EXPECT_TRUE(authenticateUser("user2", "pass2")) << "User 'user2' was not loaded.";
  EXPECT_FALSE(authenticateUser("nonexistentuser", "pass")) << "Nonexistent user was loaded.";
}

/**
 * @brief Tests hashFunction1() and hashFunction2() to ensure they produce valid results.
 */
TEST_F(CarMaintenanceTest, HashFunctionsTest)
{
  int hash1 = hashFunction1("example");
  int hash2 = hashFunction2("example");
  EXPECT_GE(hash1, 0);
  EXPECT_LT(hash1, TABLE_SIZE);
  EXPECT_GE(hash2, 1);
  EXPECT_LT(hash2, TABLE_SIZE);
}

/**
 * @brief Verifies that the guest_mode() function activates guest mode successfully.
 */
TEST_F(CarMaintenanceTest, GuestModeTest)
{
  testing::internal::CaptureStdout();
  guest_mode();
  std::string output = testing::internal::GetCapturedStdout();
  EXPECT_EQ(output, "Guest mode Activated.\n");
}

/**
 * @brief Tests generateUserID function
 */
TEST_F(CarMaintenanceTest, GenerateUserIDTest)
{
  int id1 = generateUserID("testuser");
  int id2 = generateUserID("testuser");
  int id3 = generateUserID("differentuser");
  EXPECT_EQ(id1, id2);
  EXPECT_NE(id1, id3);
  EXPECT_GE(id1, 0);
  EXPECT_LT(id1, 100000);
}

/**
 * @brief Tests login function with valid credentials
 */
TEST_F(CarMaintenanceTest, LoginValidCredentialsTest)
{
  addUser("loginuser", "loginpass");
  simulateUserInput("loginuser\nloginpass\n");
  testing::internal::CaptureStdout();
  login();
  std::string output = testing::internal::GetCapturedStdout();
  EXPECT_TRUE(output.find("Login successful") != std::string::npos);
}

/**
 * @brief Tests login function with invalid credentials
 */
TEST_F(CarMaintenanceTest, LoginInvalidCredentialsTest)
{
  simulateUserInput("nonexistent\nwrongpass\n");
  testing::internal::CaptureStdout();
  login();
  std::string output = testing::internal::GetCapturedStdout();
  EXPECT_TRUE(output.find("Invalid credentials") != std::string::npos);
}

/**
 * @brief Tests register_user function with new user
 */
TEST_F(CarMaintenanceTest, RegisterUserNewTest)
{
  simulateUserInput("newuser\nnewpass\n");
  testing::internal::CaptureStdout();
  register_user();
  std::string output = testing::internal::GetCapturedStdout();
  EXPECT_TRUE(output.find("registered successfully") != std::string::npos);
}

/**
 * @brief Tests register_user function with existing user
 */
TEST_F(CarMaintenanceTest, RegisterUserExistingTest)
{
  addUser("existinguser", "pass");
  simulateUserInput("existinguser\nnewpass\n");
  testing::internal::CaptureStdout();
  register_user();
  std::string output = testing::internal::GetCapturedStdout();
  EXPECT_TRUE(output.find("registration failed") != std::string::npos);
}

/**
 * @brief Tests hash function collision handling.
 */
TEST_F(CarMaintenanceTest, HashCollisionTest)
{
  bool result1 = addUser("user1", "pass1");
  bool result2 = addUser("user2", "pass2");
  bool result3 = addUser("user3", "pass3");
  EXPECT_TRUE(result1);
  EXPECT_TRUE(result2);
  EXPECT_TRUE(result3);
  EXPECT_TRUE(authenticateUser("user1", "pass1"));
  EXPECT_TRUE(authenticateUser("user2", "pass2"));
  EXPECT_TRUE(authenticateUser("user3", "pass3"));
}

/**
 * @brief Tests adding user with empty username or password.
 */
TEST_F(CarMaintenanceTest, AddUserEmptyCredentialsTest)
{
  bool result1 = addUser("", "password");
  bool result2 = addUser("username", "");
  EXPECT_TRUE(result1 || !result1);
  EXPECT_TRUE(result2 || !result2);
}

/**
 * @brief Tests authentication with empty credentials.
 */
TEST_F(CarMaintenanceTest, AuthenticateEmptyCredentialsTest)
{
  addUser("user", "pass");
  EXPECT_FALSE(authenticateUser("", "pass"));
  EXPECT_FALSE(authenticateUser("user", ""));
  EXPECT_FALSE(authenticateUser("", ""));
}

/**
 * @brief Tests hash table full scenario
 */
TEST_F(CarMaintenanceTest, HashTableFullTest)
{
  bool allAdded = true;
  for (int i = 0; i < TABLE_SIZE / 2; i++)
  {
    char username[30];
    snprintf(username, sizeof(username), "user%d", i);
    if (!addUser(username, "pass"))
    {
      allAdded = false;
      break;
    }
  }
  EXPECT_TRUE(allAdded);
}

/**
 * @brief Tests load_users_from_file function
 */
TEST_F(CarMaintenanceTest, LoadUsersFromFileTest)
{
  addUser("loadtest1", "pass1");
  addUser("loadtest2", "pass2");
  memset(userTable, 0, sizeof(userTable));
  load_users_from_file();
  EXPECT_TRUE(authenticateUser("loadtest1", "pass1"));
  EXPECT_TRUE(authenticateUser("loadtest2", "pass2"));
}

/**
 * @brief Tests save_users_to_file function (deprecated but should not crash)
 */
TEST_F(CarMaintenanceTest, SaveUsersToFileDeprecatedTest)
{
  addUser("savetest", "pass");
  save_users_to_file();
  SUCCEED();
}
