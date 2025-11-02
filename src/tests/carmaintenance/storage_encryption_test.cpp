/**
 * @file storage_encryption_test.cpp
 * @brief Storage Encryption Module Tests
 * 
 * Tests for storage_encryption.cpp covering:
 * - hash_password_secure()
 * - verify_password_secure()
 * - encrypt_sensitive_field()
 * - decrypt_sensitive_field()
 * - derive_table_key()
 * 
 * @date 03 Kasım 2025
 */

#include "gtest/gtest.h"
#include "../../carmaintenance/header/storage_encryption.h"
#include "../../carmaintenance/header/transport_security.h"
#include "../../carmaintenance/header/runtime_data_security.h"
#include <string>
#include <cstring>
#include <vector>
#include <cstdlib>

// =============================================================================
// TEST FIXTURE
// =============================================================================

class StorageEncryptionTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Initialize test data
        test_passwords = {
            "password123",
            "very_secure_password!@#",
            "short",
            "verylongpasswordwithmanycharacterstotest",
            "P@ssw0rd!",
            "123456",
            ""  // empty password test
        };
        
        test_plaintexts = {
            "sensitive data",
            "credit card: 4111-1111-1111-1111",
            "SSN: 123-45-6789",
            "Secret information",
            "Very long sensitive text with many characters that should be encrypted properly",
            "Special chars: !@#$%^&*()",
            "Unicode: üñîçödé",
            ""  // empty text
        };
    }
    
    std::vector<std::string> test_passwords;
    std::vector<std::string> test_plaintexts;
    
    // Helper: Check if string is valid hex
    bool isValidHex(const char* str, size_t expected_len = 0) {
        if (!str) return false;
        
        size_t len = strlen(str);
        if (expected_len > 0 && len != expected_len) return false;
        
        for (size_t i = 0; i < len; i++) {
            char c = str[i];
            if (!((c >= '0' && c <= '9') || (c >= 'a' && c <= 'f') || (c >= 'A' && c <= 'F'))) {
                return false;
            }
        }
        return true;
    }
};

// =============================================================================
// 1. PASSWORD HASHING TESTS
// =============================================================================

TEST_F(StorageEncryptionTest, HashPasswordSecure_BasicFunctionality) {
    // SCENARIO: Test basic password hashing
    const char* password = "testpassword";
    char hash_output[65];
    char salt_output[SALT_SIZE * 2 + 1];
    
    bool result = hash_password_secure(password, hash_output, salt_output);
    
    EXPECT_TRUE(result) << "Password hashing should succeed";
    EXPECT_TRUE(isValidHex(hash_output, 64)) << "Hash should be valid hex (64 chars)";
    EXPECT_TRUE(isValidHex(salt_output, SALT_SIZE * 2)) << "Salt should be valid hex";
    EXPECT_NE(std::string(hash_output), std::string(password)) << "Hash should differ from password";
}

TEST_F(StorageEncryptionTest, HashPasswordSecure_DifferentSalts) {
    // SCENARIO: Same password should generate different salts and hashes
    const char* password = "samepassword";
    char hash1[65], salt1[SALT_SIZE * 2 + 1];
    char hash2[65], salt2[SALT_SIZE * 2 + 1];
    
    EXPECT_TRUE(hash_password_secure(password, hash1, salt1));
    EXPECT_TRUE(hash_password_secure(password, hash2, salt2));
    
    EXPECT_STRNE(salt1, salt2) << "Different calls should generate different salts";
    EXPECT_STRNE(hash1, hash2) << "Different salts should produce different hashes";
}

TEST_F(StorageEncryptionTest, HashPasswordSecure_AllTestPasswords) {
    // SCENARIO: Hash all test passwords
    for (const std::string& password : test_passwords) {
        char hash_output[65];
        char salt_output[SALT_SIZE * 2 + 1];
        
        bool result = hash_password_secure(password.c_str(), hash_output, salt_output);
        
        if (password.empty()) {
            EXPECT_TRUE(result) << "Empty password should be handled";
        } else {
            EXPECT_TRUE(result) << "Password hashing should succeed for: " << password;
            EXPECT_TRUE(isValidHex(hash_output, 64));
            EXPECT_TRUE(isValidHex(salt_output, SALT_SIZE * 2));
        }
    }
}

TEST_F(StorageEncryptionTest, HashPasswordSecure_NullInputs) {
    // SCENARIO: Test null input handling
    char hash_output[65];
    char salt_output[SALT_SIZE * 2 + 1];
    
    EXPECT_FALSE(hash_password_secure(nullptr, hash_output, salt_output));
    EXPECT_FALSE(hash_password_secure("password", nullptr, salt_output));
    EXPECT_FALSE(hash_password_secure("password", hash_output, nullptr));
}

// =============================================================================
// 2. PASSWORD VERIFICATION TESTS
// =============================================================================

TEST_F(StorageEncryptionTest, VerifyPasswordSecure_CorrectPassword) {
    // SCENARIO: Verify correct password
    const char* password = "testpassword";
    char hash_output[65];
    char salt_output[SALT_SIZE * 2 + 1];
    
    ASSERT_TRUE(hash_password_secure(password, hash_output, salt_output));
    
    bool result = verify_password_secure(password, hash_output, salt_output);
    EXPECT_TRUE(result) << "Correct password should verify";
}

TEST_F(StorageEncryptionTest, VerifyPasswordSecure_WrongPassword) {
    // SCENARIO: Verify wrong password
    const char* correct_password = "correctpassword";
    const char* wrong_password = "wrongpassword";
    char hash_output[65];
    char salt_output[SALT_SIZE * 2 + 1];
    
    ASSERT_TRUE(hash_password_secure(correct_password, hash_output, salt_output));
    
    bool result = verify_password_secure(wrong_password, hash_output, salt_output);
    EXPECT_FALSE(result) << "Wrong password should not verify";
}

TEST_F(StorageEncryptionTest, VerifyPasswordSecure_AllTestPasswords) {
    // SCENARIO: Hash and verify all test passwords
    for (const std::string& password : test_passwords) {
        char hash_output[65];
        char salt_output[SALT_SIZE * 2 + 1];
        
        if (hash_password_secure(password.c_str(), hash_output, salt_output)) {
            bool verify_result = verify_password_secure(password.c_str(), hash_output, salt_output);
            EXPECT_TRUE(verify_result) << "Password should verify: " << password;
            
            // Test wrong password if not empty
            if (!password.empty()) {
                std::string wrong_password = password + "wrong";
                bool wrong_result = verify_password_secure(wrong_password.c_str(), hash_output, salt_output);
                EXPECT_FALSE(wrong_result) << "Wrong password should not verify for: " << password;
            }
        }
    }
}

TEST_F(StorageEncryptionTest, VerifyPasswordSecure_NullInputs) {
    // SCENARIO: Test null input handling
    char hash_output[65] = "dummy_hash";
    char salt_output[SALT_SIZE * 2 + 1] = "dummy_salt";
    
    EXPECT_FALSE(verify_password_secure(nullptr, hash_output, salt_output));
    EXPECT_FALSE(verify_password_secure("password", nullptr, salt_output));
    EXPECT_FALSE(verify_password_secure("password", hash_output, nullptr));
}

// =============================================================================
// 3. FIELD ENCRYPTION TESTS
// =============================================================================

TEST_F(StorageEncryptionTest, EncryptSensitiveField_BasicFunctionality) {
    // SCENARIO: Test basic field encryption
    const char* plaintext = "sensitive data";
    char ciphertext_hex[1000];
    char iv_hex[33];
    
    bool result = encrypt_sensitive_field(plaintext, ciphertext_hex, iv_hex);
    
    EXPECT_TRUE(result) << "Field encryption should succeed";
    EXPECT_TRUE(isValidHex(ciphertext_hex)) << "Ciphertext should be valid hex";
    EXPECT_TRUE(isValidHex(iv_hex, 32)) << "IV should be valid hex (32 chars)";
    EXPECT_NE(std::string(ciphertext_hex), std::string(plaintext)) << "Ciphertext should differ from plaintext";
}

TEST_F(StorageEncryptionTest, EncryptSensitiveField_DifferentIVs) {
    // SCENARIO: Same plaintext should generate different IVs and ciphertexts
    const char* plaintext = "same data";
    char ciphertext1[1000], iv1[33];
    char ciphertext2[1000], iv2[33];
    
    EXPECT_TRUE(encrypt_sensitive_field(plaintext, ciphertext1, iv1));
    EXPECT_TRUE(encrypt_sensitive_field(plaintext, ciphertext2, iv2));
    
    EXPECT_STRNE(iv1, iv2) << "Different calls should generate different IVs";
    EXPECT_STRNE(ciphertext1, ciphertext2) << "Different IVs should produce different ciphertexts";
}

TEST_F(StorageEncryptionTest, EncryptSensitiveField_AllTestPlaintexts) {
    // SCENARIO: Encrypt all test plaintexts
    for (const std::string& plaintext : test_plaintexts) {
        char ciphertext_hex[2000];
        char iv_hex[33];
        
        bool result = encrypt_sensitive_field(plaintext.c_str(), ciphertext_hex, iv_hex);
        
        EXPECT_TRUE(result) << "Encryption should succeed for: " << plaintext;
        EXPECT_TRUE(isValidHex(ciphertext_hex)) << "Ciphertext should be valid hex";
        EXPECT_TRUE(isValidHex(iv_hex, 32)) << "IV should be valid hex";
    }
}

TEST_F(StorageEncryptionTest, EncryptSensitiveField_NullInputs) {
    // SCENARIO: Test null input handling
    char ciphertext_hex[1000];
    char iv_hex[33];
    
    EXPECT_FALSE(encrypt_sensitive_field(nullptr, ciphertext_hex, iv_hex));
    EXPECT_FALSE(encrypt_sensitive_field("data", nullptr, iv_hex));
    EXPECT_FALSE(encrypt_sensitive_field("data", ciphertext_hex, nullptr));
}

// =============================================================================
// 4. FIELD DECRYPTION TESTS
// =============================================================================

TEST_F(StorageEncryptionTest, DecryptSensitiveField_BasicFunctionality) {
    // SCENARIO: Test basic field decryption
    const char* original_plaintext = "sensitive data";
    char ciphertext_hex[1000];
    char iv_hex[33];
    char decrypted_plaintext[1000];
    
    ASSERT_TRUE(encrypt_sensitive_field(original_plaintext, ciphertext_hex, iv_hex));
    
    bool result = decrypt_sensitive_field(ciphertext_hex, iv_hex, decrypted_plaintext);
    
    EXPECT_TRUE(result) << "Field decryption should succeed";
    EXPECT_STREQ(original_plaintext, decrypted_plaintext) << "Decrypted text should match original";
}

TEST_F(StorageEncryptionTest, DecryptSensitiveField_AllTestPlaintexts) {
    // SCENARIO: Encrypt and decrypt all test plaintexts
    for (const std::string& original : test_plaintexts) {
        char ciphertext_hex[2000];
        char iv_hex[33];
        char decrypted[2000];
        
        ASSERT_TRUE(encrypt_sensitive_field(original.c_str(), ciphertext_hex, iv_hex))
            << "Encryption should succeed for: " << original;
        
        bool result = decrypt_sensitive_field(ciphertext_hex, iv_hex, decrypted);
        
        EXPECT_TRUE(result) << "Decryption should succeed for: " << original;
        EXPECT_STREQ(original.c_str(), decrypted) << "Decrypted should match original: " << original;
    }
}

TEST_F(StorageEncryptionTest, DecryptSensitiveField_WrongIV) {
    // SCENARIO: Decryption with wrong IV should fail gracefully
    const char* plaintext = "test data";
    char ciphertext_hex[1000];
    char correct_iv[33];
    char wrong_iv[33] = "1234567890abcdef1234567890abcdef";
    char decrypted[1000];
    
    ASSERT_TRUE(encrypt_sensitive_field(plaintext, ciphertext_hex, correct_iv));
    
    bool result = decrypt_sensitive_field(ciphertext_hex, wrong_iv, decrypted);
    
    // Should not crash, but decrypted data will be garbage
    EXPECT_TRUE(result) << "Decryption should not crash with wrong IV";
    EXPECT_STRNE(plaintext, decrypted) << "Wrong IV should produce different result";
}

TEST_F(StorageEncryptionTest, DecryptSensitiveField_NullInputs) {
    // SCENARIO: Test null input handling
    char decrypted[1000];
    
    EXPECT_FALSE(decrypt_sensitive_field(nullptr, "iv", decrypted));
    EXPECT_FALSE(decrypt_sensitive_field("ciphertext", nullptr, decrypted));
    EXPECT_FALSE(decrypt_sensitive_field("ciphertext", "iv", nullptr));
}

// =============================================================================
// 5. KEY DERIVATION TESTS
// =============================================================================

TEST_F(StorageEncryptionTest, DeriveTableKey_BasicFunctionality) {
    // SCENARIO: Test basic key derivation
    unsigned char master_key[32];
    unsigned char derived_key[32];
    const char* context = "test_table";
    
    // Initialize master key (in production, this comes from secure source)
    for (int i = 0; i < 32; i++) {
        master_key[i] = (unsigned char)(i * 7 + 13); // Pseudo-random data
    }
    
    bool result = derive_table_key(master_key, context, derived_key);
    
    EXPECT_TRUE(result) << "Key derivation should succeed";
    
    // Derived key should be different from master key
    bool keys_different = false;
    for (int i = 0; i < 32; i++) {
        if (master_key[i] != derived_key[i]) {
            keys_different = true;
            break;
        }
    }
    EXPECT_TRUE(keys_different) << "Derived key should differ from master key";
}

TEST_F(StorageEncryptionTest, DeriveTableKey_DifferentContexts) {
    // SCENARIO: Different contexts should produce different keys
    unsigned char master_key[32];
    unsigned char key1[32], key2[32];
    
    // Initialize master key
    for (int i = 0; i < 32; i++) {
        master_key[i] = (unsigned char)(i * 11 + 7);
    }
    
    EXPECT_TRUE(derive_table_key(master_key, "context1", key1));
    EXPECT_TRUE(derive_table_key(master_key, "context2", key2));
    
    // Keys should be different
    EXPECT_NE(0, memcmp(key1, key2, 32)) << "Different contexts should produce different keys";
}

TEST_F(StorageEncryptionTest, DeriveTableKey_Consistency) {
    // SCENARIO: Same inputs should produce same output
    unsigned char master_key[32];
    unsigned char key1[32], key2[32];
    const char* context = "consistent_context";
    
    // Initialize master key
    for (int i = 0; i < 32; i++) {
        master_key[i] = (unsigned char)(i * 3 + 5);
    }
    
    EXPECT_TRUE(derive_table_key(master_key, context, key1));
    EXPECT_TRUE(derive_table_key(master_key, context, key2));
    
    EXPECT_EQ(0, memcmp(key1, key2, 32)) << "Same inputs should produce same key";
}

TEST_F(StorageEncryptionTest, DeriveTableKey_NullInputs) {
    // SCENARIO: Test null input handling
    unsigned char master_key[32];
    unsigned char derived_key[32];
    
    EXPECT_FALSE(derive_table_key(nullptr, "context", derived_key));
    EXPECT_FALSE(derive_table_key(master_key, nullptr, derived_key));
    EXPECT_FALSE(derive_table_key(master_key, "context", nullptr));
}

// =============================================================================
// 6. INTEGRATION TESTS
// =============================================================================

TEST_F(StorageEncryptionTest, Integration_PasswordWorkflow) {
    // SCENARIO: Complete password workflow
    const char* password = "integration_test_password";
    char hash[65], salt[SALT_SIZE * 2 + 1];
    
    // Step 1: Hash password
    ASSERT_TRUE(hash_password_secure(password, hash, salt));
    
    // Step 2: Verify correct password
    EXPECT_TRUE(verify_password_secure(password, hash, salt));
    
    // Step 3: Verify wrong password
    EXPECT_FALSE(verify_password_secure("wrong_password", hash, salt));
    
    // Step 4: Verify with modified hash (should fail)
    char modified_hash[65];
    strcpy(modified_hash, hash);
    modified_hash[0] = (modified_hash[0] == '0') ? '1' : '0'; // Flip one bit
    EXPECT_FALSE(verify_password_secure(password, modified_hash, salt));
}

TEST_F(StorageEncryptionTest, Integration_FieldEncryptionWorkflow) {
    // SCENARIO: Complete field encryption workflow
    const char* sensitive_data = "Credit Card: 4111-1111-1111-1111";
    char ciphertext[2000], iv[33];
    char decrypted[2000];
    
    // Step 1: Encrypt field
    ASSERT_TRUE(encrypt_sensitive_field(sensitive_data, ciphertext, iv));
    
    // Step 2: Decrypt field
    ASSERT_TRUE(decrypt_sensitive_field(ciphertext, iv, decrypted));
    
    // Step 3: Verify data integrity
    EXPECT_STREQ(sensitive_data, decrypted);
}

// =============================================================================
// 7. ACTUAL FUNCTION TESTS - Call implementation functions for coverage
// =============================================================================

TEST_F(StorageEncryptionTest, ActualFunction_HashPasswordSecure) {
    // SCENARIO: Call hash_password_secure() function directly
    const char* password = "actualtest";
    char hash[65], salt[SALT_SIZE * 2 + 1];
    
    bool result = hash_password_secure(password, hash, salt);
    EXPECT_TRUE(result);
    EXPECT_TRUE(isValidHex(hash, 64));
    EXPECT_TRUE(isValidHex(salt));
}

TEST_F(StorageEncryptionTest, ActualFunction_VerifyPasswordSecure) {
    // SCENARIO: Call verify_password_secure() function directly
    const char* password = "verifytest";
    char hash[65], salt[SALT_SIZE * 2 + 1];
    
    ASSERT_TRUE(hash_password_secure(password, hash, salt));
    
    bool correct = verify_password_secure(password, hash, salt);
    EXPECT_TRUE(correct);
    
    bool wrong = verify_password_secure("wrongpassword", hash, salt);
    EXPECT_FALSE(wrong);
}

TEST_F(StorageEncryptionTest, ActualFunction_EncryptSensitiveField) {
    // SCENARIO: Call encrypt_sensitive_field() function directly
    const char* plaintext = "encryption test data";
    char ciphertext[1000], iv[33];
    
    bool result = encrypt_sensitive_field(plaintext, ciphertext, iv);
    EXPECT_TRUE(result);
    EXPECT_TRUE(isValidHex(ciphertext));
    EXPECT_TRUE(isValidHex(iv, 32));
}

TEST_F(StorageEncryptionTest, ActualFunction_DecryptSensitiveField) {
    // SCENARIO: Call decrypt_sensitive_field() function directly
    const char* original = "decryption test data";
    char ciphertext[1000], iv[33], decrypted[1000];
    
    ASSERT_TRUE(encrypt_sensitive_field(original, ciphertext, iv));
    
    bool result = decrypt_sensitive_field(ciphertext, iv, decrypted);
    EXPECT_TRUE(result);
    EXPECT_STREQ(original, decrypted);
}

TEST_F(StorageEncryptionTest, ActualFunction_DeriveTableKey) {
    // SCENARIO: Call derive_table_key() function directly
    unsigned char master_key[32];
    unsigned char derived_key[32];
    
    // Initialize master key
    for (int i = 0; i < 32; i++) {
        master_key[i] = (unsigned char)(i + 100);
    }
    
    bool result = derive_table_key(master_key, "test_context", derived_key);
    EXPECT_TRUE(result);
}

TEST_F(StorageEncryptionTest, ActualFunction_CallAllFunctionsForCoverage) {
    // SCENARIO: Call all storage encryption functions to ensure coverage
    
    // Test 1: Password hashing and verification
    const char* password = "coverage_password";
    char hash[65], salt[SALT_SIZE * 2 + 1];
    
    EXPECT_TRUE(hash_password_secure(password, hash, salt));
    EXPECT_TRUE(verify_password_secure(password, hash, salt));
    EXPECT_FALSE(verify_password_secure("wrong", hash, salt));
    
    // Test 2: Field encryption and decryption
    const char* sensitive = "coverage_sensitive_data";
    char ciphertext[1000], iv[33], decrypted[1000];
    
    EXPECT_TRUE(encrypt_sensitive_field(sensitive, ciphertext, iv));
    EXPECT_TRUE(decrypt_sensitive_field(ciphertext, iv, decrypted));
    EXPECT_STREQ(sensitive, decrypted);
    
    // Test 3: Key derivation
    unsigned char master[32], derived[32];
    for (int i = 0; i < 32; i++) master[i] = (unsigned char)i;
    
    EXPECT_TRUE(derive_table_key(master, "coverage_context", derived));
    
    // Test 4: Multiple contexts
    unsigned char derived2[32];
    EXPECT_TRUE(derive_table_key(master, "different_context", derived2));
    EXPECT_NE(0, memcmp(derived, derived2, 32));
}