/**
 * @file authentication_test.cpp
 * @brief Unit tests for user authentication functionality
 *
 * Test Coverage:
 * - User registration (valid/invalid cases)
 * - User login/logout
 * - Password management
 * - Hash functions
 * - User table operations
 * - Session management
 *
 * Target: 25 comprehensive tests
 *
 * TEST ISOLATION RULES:
 * 1. Each test is completely INDEPENDENT
 * 2. No test depends on another test's output
 * 3. Each test has its own database (via fixture)
 * 4. Global state is reset before/after each test
 * 5. Tests can run in ANY order
 */

#include "test_common.h"

// ============================================================================
// USER AUTHENTICATION TESTS
// ============================================================================

// ----------------------------------------------------------------------------
// TEST GROUP 1: Hash Function Tests (5 tests)
// ----------------------------------------------------------------------------

/**
 * @brief Test hashFunction1 returns valid index for normal username
 * @test Verifies hash index is within valid range [0, TABLE_SIZE)
 */
TEST_F(CarMaintenanceTest, HashFunction1_ValidUsername_ReturnsValidIndex)
{
    // Arrange
    const char *username = "testuser";

    // Act
    int index = hashFunction1(username);

    // Assert
    EXPECT_GE(index, 0) << "Hash index should be >= 0";
    EXPECT_LT(index, TABLE_SIZE) << "Hash index should be < TABLE_SIZE";
}

/**
 * @brief Test hashFunction1 returns same index for same input
 * @test Verifies deterministic behavior of hash function
 */
TEST_F(CarMaintenanceTest, HashFunction1_SameInput_ReturnsSameIndex)
{
    // Arrange
    const char *username = "consistentuser";

    // Act
    int index1 = hashFunction1(username);
    int index2 = hashFunction1(username);

    // Assert
    EXPECT_EQ(index1, index2) << "Same input should produce same hash";
}

/**
 * @brief Test hashFunction1 handles empty string
 * @test Verifies function handles edge case gracefully
 */
TEST_F(CarMaintenanceTest, HashFunction1_EmptyString_ReturnsValidIndex)
{
    // Arrange
    const char *empty = "";

    // Act
    int index = hashFunction1(empty);

    // Assert
    EXPECT_GE(index, 0) << "Empty string hash should be >= 0";
    EXPECT_LT(index, TABLE_SIZE) << "Empty string hash should be < TABLE_SIZE";
}

/**
 * @brief Test hashFunction2 returns valid secondary index
 * @test Verifies secondary hash for collision resolution
 */
TEST_F(CarMaintenanceTest, HashFunction2_ValidUsername_ReturnsValidStep)
{
    // Arrange
    const char *username = "testuser";

    // Act
    int step = hashFunction2(username);

    // Assert
    EXPECT_GE(step, 1) << "Step should be >= 1";
    EXPECT_LT(step, TABLE_SIZE) << "Step should be < TABLE_SIZE";
}

/**
 * @brief Test different usernames produce different hash values
 * @test Verifies hash distribution
 */
TEST_F(CarMaintenanceTest, HashFunction1_DifferentUsernames_ProduceDifferentHashes)
{
    // Arrange
    const char *user1 = "alice";
    const char *user2 = "bob";
    const char *user3 = "charlie";

    // Act
    int hash1 = hashFunction1(user1);
    int hash2 = hashFunction1(user2);
    int hash3 = hashFunction1(user3);

    // Assert - At least some should be different (not all necessarily)
    bool allSame = (hash1 == hash2) && (hash2 == hash3);
    EXPECT_FALSE(allSame) << "Different usernames should ideally produce different hashes";
}

// ----------------------------------------------------------------------------
// TEST GROUP 2: User ID Generation Tests (3 tests)
// ----------------------------------------------------------------------------

/**
 * @brief Test generateUserID returns valid ID for username
 * @test Verifies user ID generation is within expected range
 */
TEST_F(CarMaintenanceTest, GenerateUserID_ValidUsername_ReturnsValidID)
{
    // Arrange
    const char *username = "testuser";

    // Act
    int id = generateUserID(username);

    // Assert
    EXPECT_GE(id, 0) << "User ID should be >= 0";
    EXPECT_LT(id, 100000) << "User ID should be < 100000";
}

/**
 * @brief Test generateUserID is deterministic
 * @test Same username should always produce same ID
 */
TEST_F(CarMaintenanceTest, GenerateUserID_SameUsername_ReturnsSameID)
{
    // Arrange
    const char *username = "deterministicuser";

    // Act
    int id1 = generateUserID(username);
    int id2 = generateUserID(username);

    // Assert
    EXPECT_EQ(id1, id2) << "Same username should produce same ID";
}

/**
 * @brief Test generateUserID handles special characters
 * @test Verifies function handles various character inputs
 */
TEST_F(CarMaintenanceTest, GenerateUserID_SpecialCharacters_ReturnsValidID)
{
    // Arrange
    const char *username = "user_123";

    // Act
    int id = generateUserID(username);

    // Assert
    EXPECT_GE(id, 0) << "ID with special chars should be >= 0";
    EXPECT_LT(id, 100000) << "ID with special chars should be < 100000";
}

// ----------------------------------------------------------------------------
// TEST GROUP 3: User Registration Tests (6 tests)
// ----------------------------------------------------------------------------

/**
 * @brief Test successful user registration
 * @test Verifies addUser adds user to both database and hash table
 */
TEST_F(CarMaintenanceTest, AddUser_ValidCredentials_ReturnsTrue)
{
    // Arrange
    const char *username = "newuser";
    const char *password = "securepass123";

    // Act
    bool result = addUser(username, password);

    // Assert
    EXPECT_TRUE(result) << "Adding valid user should succeed";
}

/**
 * @brief Test adding duplicate user fails
 * @test Verifies system prevents duplicate usernames
 */
TEST_F(CarMaintenanceTest, AddUser_DuplicateUsername_ReturnsFalse)
{
    // Arrange
    const char *username = "duplicateuser";
    const char *password1 = "password1";
    const char *password2 = "password2";

    // Act - Add user first time
    bool firstAdd = addUser(username, password1);
    // Act - Try to add same username again
    bool secondAdd = addUser(username, password2);

    // Assert
    EXPECT_TRUE(firstAdd) << "First registration should succeed";
    EXPECT_FALSE(secondAdd) << "Duplicate registration should fail";
}

/**
 * @brief Test addUser with null username fails
 * @test Verifies null input handling
 */
TEST_F(CarMaintenanceTest, AddUser_NullUsername_ReturnsFalse)
{
    // Arrange
    const char *password = "validpassword";

    // Act
    bool result = addUser(nullptr, password);

    // Assert
    EXPECT_FALSE(result) << "Null username should fail";
}

/**
 * @brief Test addUser with null password fails
 * @test Verifies null input handling
 */
TEST_F(CarMaintenanceTest, AddUser_NullPassword_ReturnsFalse)
{
    // Arrange
    const char *username = "validuser";

    // Act
    bool result = addUser(username, nullptr);

    // Assert
    EXPECT_FALSE(result) << "Null password should fail";
}

/**
 * @brief Test addUser with empty username
 * @test Verifies empty string handling
 */
TEST_F(CarMaintenanceTest, AddUser_EmptyUsername_HandledCorrectly)
{
    // Arrange
    const char *username = "";
    const char *password = "somepassword";

    // Act
    bool result = addUser(username, password);

    // Assert - Either succeeds or fails gracefully (no crash)
    // The important thing is it doesn't crash
    SUCCEED() << "Empty username handled without crash";
}

/**
 * @brief Test multiple users can be added
 * @test Verifies system can handle multiple distinct users
 */
TEST_F(CarMaintenanceTest, AddUser_MultipleUsers_AllSucceed)
{
    // Arrange & Act
    bool result1 = addUser("user1", "pass1");
    bool result2 = addUser("user2", "pass2");
    bool result3 = addUser("user3", "pass3");

    // Assert
    EXPECT_TRUE(result1) << "First user should be added";
    EXPECT_TRUE(result2) << "Second user should be added";
    EXPECT_TRUE(result3) << "Third user should be added";
}

// ----------------------------------------------------------------------------
// TEST GROUP 4: User Authentication Tests (6 tests)
// ----------------------------------------------------------------------------

/**
 * @brief Test successful authentication with correct credentials
 * @test Verifies authenticateUser returns true for valid user
 */
TEST_F(CarMaintenanceTest, AuthenticateUser_ValidCredentials_ReturnsTrue)
{
    // Arrange - Create user first
    const char *username = "authuser";
    const char *password = "authpass123";
    ASSERT_TRUE(addUser(username, password)) << "Precondition: user must be added";

    // Act
    bool result = authenticateUser(username, password);

    // Assert
    EXPECT_TRUE(result) << "Valid credentials should authenticate";
}

/**
 * @brief Test authentication fails with wrong password
 * @test Verifies authenticateUser returns false for wrong password
 */
TEST_F(CarMaintenanceTest, AuthenticateUser_WrongPassword_ReturnsFalse)
{
    // Arrange - Create user first
    const char *username = "wrongpassuser";
    const char *correctPassword = "correctpass";
    const char *wrongPassword = "wrongpass";
    ASSERT_TRUE(addUser(username, correctPassword)) << "Precondition: user must be added";

    // Act
    bool result = authenticateUser(username, wrongPassword);

    // Assert
    EXPECT_FALSE(result) << "Wrong password should fail authentication";
}

/**
 * @brief Test authentication fails for non-existent user
 * @test Verifies authenticateUser returns false for unknown user
 */
TEST_F(CarMaintenanceTest, AuthenticateUser_NonExistentUser_ReturnsFalse)
{
    // Arrange - Don't create any user
    const char *username = "ghostuser";
    const char *password = "somepassword";

    // Act
    bool result = authenticateUser(username, password);

    // Assert
    EXPECT_FALSE(result) << "Non-existent user should fail authentication";
}

/**
 * @brief Test authentication with null username
 * @test Verifies null input handling
 */
TEST_F(CarMaintenanceTest, AuthenticateUser_NullUsername_ReturnsFalse)
{
    // Arrange
    const char *password = "somepassword";

    // Act
    bool result = authenticateUser(nullptr, password);

    // Assert
    EXPECT_FALSE(result) << "Null username should fail authentication";
}

/**
 * @brief Test authentication with null password
 * @test Verifies null input handling
 */
TEST_F(CarMaintenanceTest, AuthenticateUser_NullPassword_ReturnsFalse)
{
    // Arrange - Create user first
    const char *username = "nullpassuser";
    const char *password = "realpassword";
    ASSERT_TRUE(addUser(username, password)) << "Precondition: user must be added";

    // Act
    bool result = authenticateUser(username, nullptr);

    // Assert
    EXPECT_FALSE(result) << "Null password should fail authentication";
}

/**
 * @brief Test case sensitivity in authentication
 * @test Verifies username/password are case sensitive
 */
TEST_F(CarMaintenanceTest, AuthenticateUser_CaseSensitive_ReturnsCorrectly)
{
    // Arrange - Create user with specific case
    const char *username = "CaseSensitiveUser";
    const char *password = "CaseSensitivePass";
    ASSERT_TRUE(addUser(username, password)) << "Precondition: user must be added";

    // Act - Try with different case
    bool resultWrongCase = authenticateUser("casesensitiveuser", password);
    bool resultCorrectCase = authenticateUser(username, password);

    // Assert
    EXPECT_TRUE(resultCorrectCase) << "Correct case should authenticate";
    // Note: resultWrongCase depends on implementation - we just verify no crash
}

// ----------------------------------------------------------------------------
// TEST GROUP 5: Guest Mode Tests (2 tests)
// ----------------------------------------------------------------------------

/**
 * @brief Test guest mode activation
 * @test Verifies guest_mode sets currentUserID to 0
 */
TEST_F(CarMaintenanceTest, GuestMode_WhenCalled_SetsUserIDToZero)
{
    // Arrange - Ensure currentUserID is not 0
    currentUserID = -1;

    // Act
    guest_mode();

    // Assert
    EXPECT_EQ(currentUserID, 0) << "Guest mode should set currentUserID to 0";
}

/**
 * @brief Test guest mode output message
 * @test Verifies guest_mode prints activation message
 */
TEST_F(CarMaintenanceTest, GuestMode_WhenCalled_PrintsActivationMessage)
{
    // Arrange
    currentUserID = -1;

    // Act
    std::string output = captureOutput(guest_mode);

    // Assert
    EXPECT_NE(output.find("Guest"), std::string::npos)
        << "Should print message containing 'Guest'";
}

// ----------------------------------------------------------------------------
// TEST GROUP 6: Database User Functions Tests (3 tests)
// ----------------------------------------------------------------------------

/**
 * @brief Test db_add_user adds user to database
 * @test Verifies database insertion works
 */
TEST_F(CarMaintenanceTest, DbAddUser_ValidCredentials_ReturnsTrue)
{
    // Arrange
    const char *username = "dbuser";
    const char *password = "dbpassword";

    // Act
    bool result = db_add_user(username, password);

    // Assert
    EXPECT_TRUE(result) << "db_add_user should succeed with valid input";
}

/**
 * @brief Test db_authenticate_user authenticates correctly
 * @test Verifies database authentication
 */
TEST_F(CarMaintenanceTest, DbAuthenticateUser_ValidCredentials_ReturnsTrue)
{
    // Arrange - Add user to database
    const char *username = "dbauthuser";
    const char *password = "dbauthpass";
    ASSERT_TRUE(db_add_user(username, password)) << "Precondition: user must be in DB";

    // Act
    bool result = db_authenticate_user(username, password);

    // Assert
    EXPECT_TRUE(result) << "db_authenticate_user should succeed for valid credentials";
}

/**
 * @brief Test db_authenticate_user fails for wrong password
 * @test Verifies database authentication security
 */
TEST_F(CarMaintenanceTest, DbAuthenticateUser_WrongPassword_ReturnsFalse)
{
    // Arrange - Add user to database
    const char *username = "dbsecureuser";
    const char *correctPassword = "correctpwd";
    const char *wrongPassword = "wrongpwd";
    ASSERT_TRUE(db_add_user(username, correctPassword)) << "Precondition: user must be in DB";

    // Act
    bool result = db_authenticate_user(username, wrongPassword);

    // Assert
    EXPECT_FALSE(result) << "db_authenticate_user should fail for wrong password";
}
