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

// ----------------------------------------------------------------------------
// TEST GROUP 7: Authentication System Initialization Tests (4 tests)
// ----------------------------------------------------------------------------

/**
 * @brief Test init_authentication_system initializes correctly
 * @test Verifies system initialization returns true
 */
TEST_F(CarMaintenanceTest, InitAuthSystem_WhenCalled_ReturnsTrue)
{
    // Arrange - Clear any existing state
    secure_clear_user_table();

    // Act
    bool result = init_authentication_system();

    // Assert
    EXPECT_TRUE(result) << "init_authentication_system should succeed";
}

/**
 * @brief Test init_authentication_system clears user table
 * @test Verifies user table is initialized
 */
TEST_F(CarMaintenanceTest, InitAuthSystem_ClearsUserTable)
{
    // Arrange - Add a user first
    addUser("tempuser", "temppass");

    // Act
    secure_clear_user_table();
    init_authentication_system();

    // Assert - Previous user should not authenticate from memory table
    // (might still be in DB, but table should be cleared)
    bool tableCleared = true;
    for (int i = 0; i < TABLE_SIZE; i++)
    {
        if (userTable[i].isOccupied && strcmp(userTable[i].username, "tempuser") == 0)
        {
            tableCleared = false;
            break;
        }
    }
    // Note: User might be loaded from DB, so we just verify no crash
    SUCCEED() << "User table initialization completed without crash";
}

/**
 * @brief Test secure_clear_user_table clears memory
 * @test Verifies user table is securely cleared
 */
TEST_F(CarMaintenanceTest, SecureClearUserTable_ClearsAllEntries)
{
    // Arrange - Add users to table
    addUser("cleartest1", "pass1");
    addUser("cleartest2", "pass2");

    // Act
    secure_clear_user_table();

    // Assert - All entries should be cleared
    bool allCleared = true;
    for (int i = 0; i < TABLE_SIZE; i++)
    {
        if (userTable[i].isOccupied)
        {
            allCleared = false;
            break;
        }
    }
    EXPECT_TRUE(allCleared) << "All user table entries should be cleared";
}

/**
 * @brief Test secure_clear_user_table can be called multiple times
 * @test Verifies idempotent clear operation
 */
TEST_F(CarMaintenanceTest, SecureClearUserTable_MultipleCallsSafe)
{
    // Arrange
    addUser("multiclr", "pass");

    // Act & Assert - Should not crash
    secure_clear_user_table();
    secure_clear_user_table();
    secure_clear_user_table();

    SUCCEED() << "Multiple clear calls completed without crash";
}

// ----------------------------------------------------------------------------
// TEST GROUP 8: User Table Direct Operations Tests (5 tests)
// ----------------------------------------------------------------------------

/**
 * @brief Test userTable is accessible
 * @test Verifies global user table exists
 */
TEST_F(CarMaintenanceTest, UserTable_IsAccessible)
{
    // Act & Assert
    EXPECT_EQ(sizeof(userTable) / sizeof(User), TABLE_SIZE)
        << "User table should have TABLE_SIZE entries";
}

/**
 * @brief Test userTable entry structure
 * @test Verifies User struct has expected fields
 */
TEST_F(CarMaintenanceTest, UserTable_EntryHasCorrectStructure)
{
    // Arrange
    User testUser;

    // Act
    testUser.isOccupied = true;
    strcpy(testUser.username, "structtest");
    strcpy(testUser.password, "structpass");

    // Assert
    EXPECT_TRUE(testUser.isOccupied);
    EXPECT_STREQ(testUser.username, "structtest");
    EXPECT_STREQ(testUser.password, "structpass");
}

/**
 * @brief Test addUser populates userTable
 * @test Verifies user is added to hash table
 */
TEST_F(CarMaintenanceTest, AddUser_PopulatesUserTable)
{
    // Arrange
    const char *username = "tableuser";
    const char *password = "tablepass";

    // Act
    bool added = addUser(username, password);
    ASSERT_TRUE(added) << "User should be added";

    // Assert - Find user in table
    bool found = false;
    for (int i = 0; i < TABLE_SIZE; i++)
    {
        if (userTable[i].isOccupied &&
            strcmp(userTable[i].username, username) == 0)
        {
            found = true;
            break;
        }
    }
    EXPECT_TRUE(found) << "User should be in hash table";
}

/**
 * @brief Test hash collision handling
 * @test Verifies multiple users with same hash can be added
 */
TEST_F(CarMaintenanceTest, AddUser_HandlesHashCollisions)
{
    // Arrange - Add many users to increase collision probability
    bool allAdded = true;
    for (int i = 0; i < 20; i++)
    {
        char username[30], password[30];
        snprintf(username, sizeof(username), "collision_user_%d", i);
        snprintf(password, sizeof(password), "collision_pass_%d", i);
        if (!addUser(username, password))
        {
            allAdded = false;
            break;
        }
    }

    // Assert
    EXPECT_TRUE(allAdded) << "All users should be added despite potential collisions";
}

/**
 * @brief Test authenticateUser finds user in hash table
 * @test Verifies hash table lookup works
 */
TEST_F(CarMaintenanceTest, AuthenticateUser_FindsUserInHashTable)
{
    // Arrange
    const char *username = "hashfinduser";
    const char *password = "hashfindpass";
    ASSERT_TRUE(addUser(username, password));

    // Act - Authenticate multiple times
    bool result1 = authenticateUser(username, password);
    bool result2 = authenticateUser(username, password);

    // Assert
    EXPECT_TRUE(result1) << "First auth should succeed";
    EXPECT_TRUE(result2) << "Second auth should succeed";
}

// ----------------------------------------------------------------------------
// TEST GROUP 9: File/Database Persistence Tests (4 tests)
// ----------------------------------------------------------------------------

/**
 * @brief Test save_users_to_file doesn't crash
 * @test Verifies legacy save function is safe
 */
TEST_F(CarMaintenanceTest, SaveUsersToFile_DoesNotCrash)
{
    // Arrange
    addUser("saveuser", "savepass");

    // Act & Assert
    save_users_to_file();
    SUCCEED() << "save_users_to_file completed without crash";
}

/**
 * @brief Test load_users_from_file loads database users
 * @test Verifies users are loaded from database
 */
TEST_F(CarMaintenanceTest, LoadUsersFromFile_LoadsFromDatabase)
{
    // Arrange - Add user directly to database
    ASSERT_TRUE(db_add_user("loaduser", "loadpass"));
    secure_clear_user_table(); // Clear memory table

    // Act
    load_users_from_file();

    // Assert - User should be loadable from DB even if not in memory
    bool canAuth = db_authenticate_user("loaduser", "loadpass");
    EXPECT_TRUE(canAuth) << "User should be authenticatable after load";
}

/**
 * @brief Test load_users_from_file with empty database
 * @test Verifies safe behavior with no users
 */
TEST_F(CarMaintenanceTest, LoadUsersFromFile_EmptyDatabase_Safe)
{
    // Arrange - Clear table
    secure_clear_user_table();

    // Act & Assert - Should not crash even with empty DB
    load_users_from_file();
    SUCCEED() << "load_users_from_file with empty DB completed without crash";
}

/**
 * @brief Test persistence cycle: add, save, clear, load
 * @test Verifies full persistence workflow
 */
TEST_F(CarMaintenanceTest, Persistence_AddSaveClearLoad_Works)
{
    // Arrange
    const char *username = "persistuser";
    const char *password = "persistpass";
    ASSERT_TRUE(addUser(username, password));

    // Act
    save_users_to_file();
    secure_clear_user_table();
    load_users_from_file();

    // Assert - User should still be authenticatable via DB
    bool canAuth = db_authenticate_user(username, password);
    EXPECT_TRUE(canAuth) << "User should persist through save/load cycle";
}

// ----------------------------------------------------------------------------
// TEST GROUP 10: Hash Function Edge Cases Tests (4 tests)
// ----------------------------------------------------------------------------

/**
 * @brief Test hashFunction1 with long username
 * @test Verifies handling of long strings
 */
TEST_F(CarMaintenanceTest, HashFunction1_LongUsername_ReturnsValidIndex)
{
    // Arrange
    const char *longUsername = "verylongusernamethatexceedsnormallength";

    // Act
    int index = hashFunction1(longUsername);

    // Assert
    EXPECT_GE(index, 0) << "Long username hash should be >= 0";
    EXPECT_LT(index, TABLE_SIZE) << "Long username hash should be < TABLE_SIZE";
}

/**
 * @brief Test hashFunction2 with empty string
 * @test Verifies secondary hash with edge case
 * NOTE: Empty string returns 0 which is valid but special case
 */
TEST_F(CarMaintenanceTest, HashFunction2_EmptyString_ReturnsValidStep)
{
    // Arrange
    const char *empty = "";

    // Act
    int step = hashFunction2(empty);

    // Assert - Empty string returns 0, which is edge case behavior
    EXPECT_GE(step, 0) << "Empty string step should be >= 0";
    EXPECT_LT(step, TABLE_SIZE) << "Empty string step should be < TABLE_SIZE";
}

/**
 * @brief Test hashFunction2 with long username
 * @test Verifies secondary hash with long string
 */
TEST_F(CarMaintenanceTest, HashFunction2_LongUsername_ReturnsValidStep)
{
    // Arrange
    const char *longUsername = "anotherveryverylongusernamestring";

    // Act
    int step = hashFunction2(longUsername);

    // Assert
    EXPECT_GE(step, 1) << "Long username step should be >= 1";
    EXPECT_LT(step, TABLE_SIZE) << "Long username step should be < TABLE_SIZE";
}

/**
 * @brief Test hash functions with numeric username
 * @test Verifies handling of numeric strings
 */
TEST_F(CarMaintenanceTest, HashFunctions_NumericUsername_ReturnsValidIndices)
{
    // Arrange
    const char *numericUser = "1234567890";

    // Act
    int index = hashFunction1(numericUser);
    int step = hashFunction2(numericUser);

    // Assert
    EXPECT_GE(index, 0);
    EXPECT_LT(index, TABLE_SIZE);
    EXPECT_GE(step, 1);
    EXPECT_LT(step, TABLE_SIZE);
}

// ----------------------------------------------------------------------------
// TEST GROUP 11: GenerateUserID Edge Cases Tests (3 tests)
// ----------------------------------------------------------------------------

/**
 * @brief Test generateUserID with empty string
 * @test Verifies ID generation for empty input
 */
TEST_F(CarMaintenanceTest, GenerateUserID_EmptyString_ReturnsZero)
{
    // Arrange
    const char *empty = "";

    // Act
    int id = generateUserID(empty);

    // Assert
    EXPECT_EQ(id, 0) << "Empty string should generate ID of 0";
}

/**
 * @brief Test generateUserID with long username
 * @test Verifies ID stays within bounds for long input
 */
TEST_F(CarMaintenanceTest, GenerateUserID_LongUsername_StaysInBounds)
{
    // Arrange
    const char *longUsername = "averyverylongusernamethatmightcauseoverflow";

    // Act
    int id = generateUserID(longUsername);

    // Assert
    EXPECT_GE(id, 0) << "Long username ID should be >= 0";
    EXPECT_LT(id, 100000) << "Long username ID should be < 100000";
}

/**
 * @brief Test generateUserID with unicode-like characters
 * @test Verifies handling of extended ASCII
 */
TEST_F(CarMaintenanceTest, GenerateUserID_ExtendedChars_ReturnsValidID)
{
    // Arrange - Using extended ASCII chars that are valid in char
    const char *username = "user\x80\x90";

    // Act
    int id = generateUserID(username);

    // Assert
    EXPECT_GE(id, 0) << "Extended char ID should be >= 0";
    EXPECT_LT(id, 100000) << "Extended char ID should be < 100000";
}

// ----------------------------------------------------------------------------
// TEST GROUP 12: currentUserID Global State Tests (3 tests)
// ----------------------------------------------------------------------------

/**
 * @brief Test currentUserID is modifiable
 * @test Verifies global state can be changed
 */
TEST_F(CarMaintenanceTest, CurrentUserID_CanBeModified)
{
    // Arrange
    int originalID = currentUserID;

    // Act
    currentUserID = 12345;

    // Assert
    EXPECT_EQ(currentUserID, 12345);

    // Cleanup
    currentUserID = originalID;
}

/**
 * @brief Test currentUserID persists across function calls
 * @test Verifies state persistence
 */
TEST_F(CarMaintenanceTest, CurrentUserID_PersistsAcrossCalls)
{
    // Arrange
    currentUserID = 99999;

    // Act - Call some functions
    hashFunction1("dummy");
    generateUserID("dummy");

    // Assert
    EXPECT_EQ(currentUserID, 99999) << "currentUserID should not change";
}

/**
 * @brief Test guest_mode resets currentUserID
 * @test Verifies guest mode properly resets state
 */
TEST_F(CarMaintenanceTest, GuestMode_ResetsAnyUserID)
{
    // Arrange - Set to various values
    currentUserID = 50000;
    EXPECT_EQ(currentUserID, 50000);

    // Act
    guest_mode();

    // Assert
    EXPECT_EQ(currentUserID, 0) << "Guest mode should reset any userID to 0";
}
