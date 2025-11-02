/**
 * @file password_utils_test.cpp
 * @brief Password Utilities Module Tests
 * 
 * Tests for password_utils.cpp covering:
 * - simple_hash()
 * - verify_password()
 * 
 * @date 03 Kasım 2025
 */

#include "gtest/gtest.h"
#include "../../carmaintenance/header/password_utils.h"
#include <string>
#include <vector>

// =============================================================================
// TEST FIXTURE
// =============================================================================

class PasswordUtilsTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Setup test data
        test_passwords = {
            "password123",
            "secretpassword",
            "myP@ssw0rd!",
            "verylongpasswordwithmanycharacters",
            "short",
            "1234567890",
            "SpecialChars!@#$%^&*()",
            ""  // empty string test
        };
    }
    
    std::vector<std::string> test_passwords;
};

// =============================================================================
// 1. SIMPLE HASH FUNCTION TESTS
// =============================================================================

TEST_F(PasswordUtilsTest, SimpleHash_BasicFunctionality) {
    // SCENARIO: Test basic hash functionality
    std::string password = "testpassword";
    std::string hash = simple_hash(password);
    
    EXPECT_FALSE(hash.empty()) << "Hash should not be empty";
    EXPECT_NE(hash, password) << "Hash should be different from original password";
    EXPECT_EQ(hash.length(), 16) << "Hash should be 16 characters (hex format)";
}

TEST_F(PasswordUtilsTest, SimpleHash_Consistency) {
    // SCENARIO: Same password should always produce same hash
    std::string password = "consistent_password";
    
    std::string hash1 = simple_hash(password);
    std::string hash2 = simple_hash(password);
    std::string hash3 = simple_hash(password);
    
    EXPECT_EQ(hash1, hash2) << "Hash should be consistent";
    EXPECT_EQ(hash2, hash3) << "Hash should be consistent";
    EXPECT_EQ(hash1, hash3) << "Hash should be consistent";
}

TEST_F(PasswordUtilsTest, SimpleHash_DifferentPasswords) {
    // SCENARIO: Different passwords should produce different hashes
    std::string password1 = "password1";
    std::string password2 = "password2";
    
    std::string hash1 = simple_hash(password1);
    std::string hash2 = simple_hash(password2);
    
    EXPECT_NE(hash1, hash2) << "Different passwords should have different hashes";
}

TEST_F(PasswordUtilsTest, SimpleHash_CaseSensitive) {
    // SCENARIO: Case sensitivity test
    std::string lowercase = "password";
    std::string uppercase = "PASSWORD";
    std::string mixed = "Password";
    
    std::string hash_lower = simple_hash(lowercase);
    std::string hash_upper = simple_hash(uppercase);
    std::string hash_mixed = simple_hash(mixed);
    
    EXPECT_NE(hash_lower, hash_upper) << "Case should affect hash";
    EXPECT_NE(hash_lower, hash_mixed) << "Case should affect hash";
    EXPECT_NE(hash_upper, hash_mixed) << "Case should affect hash";
}

TEST_F(PasswordUtilsTest, SimpleHash_EmptyString) {
    // SCENARIO: Test empty string hashing
    std::string empty_password = "";
    std::string hash = simple_hash(empty_password);
    
    EXPECT_FALSE(hash.empty()) << "Hash of empty string should not be empty";
    EXPECT_EQ(hash.length(), 16) << "Hash should be 16 characters";
}

TEST_F(PasswordUtilsTest, SimpleHash_SpecialCharacters) {
    // SCENARIO: Test special characters
    std::string special_password = "!@#$%^&*()_+-=[]{}|;:'\",.<>?/~`";
    std::string hash = simple_hash(special_password);
    
    EXPECT_FALSE(hash.empty()) << "Hash should handle special characters";
    EXPECT_EQ(hash.length(), 16) << "Hash should be 16 characters";
}

TEST_F(PasswordUtilsTest, SimpleHash_LongPassword) {
    // SCENARIO: Test very long password
    std::string long_password(1000, 'a'); // 1000 'a' characters
    std::string hash = simple_hash(long_password);
    
    EXPECT_FALSE(hash.empty()) << "Hash should handle long passwords";
    EXPECT_EQ(hash.length(), 16) << "Hash should be 16 characters";
}

TEST_F(PasswordUtilsTest, SimpleHash_HexFormat) {
    // SCENARIO: Verify hash is in hex format
    std::string password = "testpassword";
    std::string hash = simple_hash(password);
    
    // Check if all characters are valid hex characters
    for (char c : hash) {
        EXPECT_TRUE((c >= '0' && c <= '9') || (c >= 'a' && c <= 'f')) 
            << "Hash should contain only hex characters";
    }
}

// =============================================================================
// 2. VERIFY PASSWORD FUNCTION TESTS
// =============================================================================

TEST_F(PasswordUtilsTest, VerifyPassword_CorrectPassword) {
    // SCENARIO: Verify correct password
    std::string password = "correctpassword";
    std::string hash = simple_hash(password);
    
    bool result = verify_password(password, hash);
    EXPECT_TRUE(result) << "Correct password should verify successfully";
}

TEST_F(PasswordUtilsTest, VerifyPassword_WrongPassword) {
    // SCENARIO: Verify wrong password
    std::string correct_password = "correctpassword";
    std::string wrong_password = "wrongpassword";
    std::string hash = simple_hash(correct_password);
    
    bool result = verify_password(wrong_password, hash);
    EXPECT_FALSE(result) << "Wrong password should fail verification";
}

TEST_F(PasswordUtilsTest, VerifyPassword_EmptyPassword) {
    // SCENARIO: Verify empty password
    std::string empty_password = "";
    std::string hash = simple_hash(empty_password);
    
    bool result = verify_password(empty_password, hash);
    EXPECT_TRUE(result) << "Empty password should verify if hash matches";
    
    // Test wrong empty password
    bool wrong_result = verify_password("nonempty", hash);
    EXPECT_FALSE(wrong_result) << "Non-empty password should not match empty hash";
}

TEST_F(PasswordUtilsTest, VerifyPassword_CaseSensitive) {
    // SCENARIO: Case sensitivity in verification
    std::string password = "CaseSensitive";
    std::string hash = simple_hash(password);
    
    EXPECT_TRUE(verify_password("CaseSensitive", hash));
    EXPECT_FALSE(verify_password("casesensitive", hash));
    EXPECT_FALSE(verify_password("CASESENSITIVE", hash));
}

TEST_F(PasswordUtilsTest, VerifyPassword_InvalidHash) {
    // SCENARIO: Test with invalid hash
    std::string password = "testpassword";
    std::string invalid_hash = "invalidhash";
    
    bool result = verify_password(password, invalid_hash);
    EXPECT_FALSE(result) << "Invalid hash should fail verification";
}

// =============================================================================
// 3. INTEGRATION TESTS
// =============================================================================

TEST_F(PasswordUtilsTest, Integration_HashAndVerify) {
    // SCENARIO: Complete hash and verify workflow
    for (const std::string& password : test_passwords) {
        std::string hash = simple_hash(password);
        
        // Correct password should verify
        EXPECT_TRUE(verify_password(password, hash)) 
            << "Password '" << password << "' should verify against its hash";
        
        // Wrong password should not verify (except for edge cases)
        if (!password.empty()) {
            std::string wrong_password = password + "wrong";
            EXPECT_FALSE(verify_password(wrong_password, hash))
                << "Wrong password should not verify for '" << password << "'";
        }
    }
}

TEST_F(PasswordUtilsTest, Integration_MultiplePasswords) {
    // SCENARIO: Hash multiple passwords and verify each
    std::vector<std::string> hashes;
    
    // Hash all test passwords
    for (const std::string& password : test_passwords) {
        std::string hash = simple_hash(password);
        hashes.push_back(hash);
    }
    
    // Verify each password with its corresponding hash
    for (size_t i = 0; i < test_passwords.size(); ++i) {
        EXPECT_TRUE(verify_password(test_passwords[i], hashes[i]))
            << "Password " << i << " should verify";
    }
    
    // Cross-verify (wrong combinations should fail)
    for (size_t i = 0; i < test_passwords.size(); ++i) {
        for (size_t j = 0; j < hashes.size(); ++j) {
            if (i != j && !test_passwords[i].empty() && !test_passwords[j].empty()) {
                EXPECT_FALSE(verify_password(test_passwords[i], hashes[j]))
                    << "Password " << i << " should not verify with hash " << j;
            }
        }
    }
}

// =============================================================================
// 4. ACTUAL FUNCTION TESTS - Call implementation functions for coverage
// =============================================================================

TEST_F(PasswordUtilsTest, ActualFunction_SimpleHash) {
    // SCENARIO: Call simple_hash() function directly
    std::string password = "actualfunctiontest";
    std::string hash = simple_hash(password);
    
    EXPECT_FALSE(hash.empty());
    EXPECT_EQ(hash.length(), 16);
    EXPECT_NE(hash, password);
    
    // Test consistency
    std::string hash2 = simple_hash(password);
    EXPECT_EQ(hash, hash2);
}

TEST_F(PasswordUtilsTest, ActualFunction_VerifyPassword) {
    // SCENARIO: Call verify_password() function directly
    std::string password = "verifytest";
    std::string hash = simple_hash(password);
    
    bool correct_result = verify_password(password, hash);
    EXPECT_TRUE(correct_result);
    
    bool wrong_result = verify_password("wrongpassword", hash);
    EXPECT_FALSE(wrong_result);
}

TEST_F(PasswordUtilsTest, ActualFunction_CallAllFunctionsForCoverage) {
    // SCENARIO: Call all password utility functions to ensure coverage
    std::vector<std::string> test_cases = {
        "coverage1",
        "coverage2", 
        "coverage3",
        "UPPERCASE",
        "lowercase",
        "MiXeD",
        "123456",
        "special!@#",
        ""
    };
    
    for (const std::string& password : test_cases) {
        // Call simple_hash
        std::string hash = simple_hash(password);
        EXPECT_FALSE(hash.empty()) << "Hash should not be empty for: " << password;
        
        // Call verify_password with correct password
        bool verify_correct = verify_password(password, hash);
        EXPECT_TRUE(verify_correct) << "Verification should succeed for: " << password;
        
        // Call verify_password with wrong password (if not empty)
        if (!password.empty()) {
            bool verify_wrong = verify_password(password + "wrong", hash);
            EXPECT_FALSE(verify_wrong) << "Verification should fail for wrong password: " << password;
        }
    }
}

// =============================================================================
// 5. EDGE CASE TESTS
// =============================================================================

TEST_F(PasswordUtilsTest, EdgeCase_Unicode) {
    // SCENARIO: Test unicode characters (if supported)
    std::string unicode_password = "üñîçödé";
    std::string hash = simple_hash(unicode_password);
    
    EXPECT_FALSE(hash.empty());
    EXPECT_TRUE(verify_password(unicode_password, hash));
}

TEST_F(PasswordUtilsTest, EdgeCase_WhitespacePasswords) {
    // SCENARIO: Test passwords with whitespace
    std::vector<std::string> whitespace_passwords = {
        " ",
        "  ",
        "\t",
        "\n",
        " password ",
        "pass word",
        "\tpassword\n"
    };
    
    for (const std::string& password : whitespace_passwords) {
        std::string hash = simple_hash(password);
        EXPECT_FALSE(hash.empty()) << "Hash should not be empty for whitespace password";
        EXPECT_TRUE(verify_password(password, hash)) 
            << "Verification should work for whitespace password";
    }
}

TEST_F(PasswordUtilsTest, EdgeCase_BinaryData) {
    // SCENARIO: Test binary-like data
    std::string binary_password;
    for (int i = 0; i < 256; ++i) {
        binary_password += char(i);
    }
    
    std::string hash = simple_hash(binary_password);
    EXPECT_FALSE(hash.empty());
    EXPECT_TRUE(verify_password(binary_password, hash));
}

// =============================================================================
// 6. PERFORMANCE TESTS (Basic)
// =============================================================================

TEST_F(PasswordUtilsTest, Performance_ManyHashOperations) {
    // SCENARIO: Test performance with many operations
    const int num_operations = 1000;
    std::vector<std::string> hashes;
    
    // Hash many passwords
    for (int i = 0; i < num_operations; ++i) {
        std::string password = "password" + std::to_string(i);
        std::string hash = simple_hash(password);
        hashes.push_back(hash);
        
        ASSERT_FALSE(hash.empty()) << "Hash " << i << " should not be empty";
    }
    
    // Verify all passwords
    for (int i = 0; i < num_operations; ++i) {
        std::string password = "password" + std::to_string(i);
        ASSERT_TRUE(verify_password(password, hashes[i])) 
            << "Verification " << i << " should succeed";
    }
}