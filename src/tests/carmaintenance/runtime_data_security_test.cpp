/**
 * @file runtime_data_security_test.cpp
 * @brief Runtime Data Security Module Tests
 * 
 * Tests for runtime_data_security.cpp covering:
 * - secure_memset()
 * - platform_secure_zero()
 * - secure_wipe()
 * - secure_clear_string()
 * - verify_secure_wipe()
 * - SecureString class
 * - secure_input()
 * - Test functions
 * 
 * @date 03 Kasım 2025
 */

#include "gtest/gtest.h"
#include "../../carmaintenance/header/runtime_data_security.h"
#include <string>
#include <cstring>
#include <vector>
#include <cstdio>

// =============================================================================
// TEST FIXTURE
// =============================================================================

class RuntimeDataSecurityTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Initialize test data
        test_strings = {
            "password123",
            "sensitive data",
            "credit card: 4111-1111-1111-1111",
            "verylongstringwithmanycharacterstotest",
            "special!@#$%",
            "",
            "single"
        };
        
        test_sizes = {1, 8, 16, 32, 64, 128, 256, 1024};
    }
    
    std::vector<std::string> test_strings;
    std::vector<size_t> test_sizes;
    
    // Helper: Check if buffer is all zeros
    bool isAllZeros(const void* ptr, size_t size) {
        const unsigned char* bytes = (const unsigned char*)ptr;
        for (size_t i = 0; i < size; i++) {
            if (bytes[i] != 0) return false;
        }
        return true;
    }
    
    // Helper: Check if buffer contains specific value
    bool isAllValue(const void* ptr, size_t size, unsigned char value) {
        const unsigned char* bytes = (const unsigned char*)ptr;
        for (size_t i = 0; i < size; i++) {
            if (bytes[i] != value) return false;
        }
        return true;
    }
};

// =============================================================================
// 1. SECURE MEMSET TESTS
// =============================================================================

TEST_F(RuntimeDataSecurityTest, SecureMemset_BasicFunctionality) {
    // SCENARIO: Test basic secure memset operation
    char buffer[64];
    memset(buffer, 0xAA, sizeof(buffer)); // Fill with non-zero
    
    void* result = secure_memset(buffer, 0, sizeof(buffer));
    
    EXPECT_EQ(result, buffer) << "Should return original pointer";
    EXPECT_TRUE(isAllZeros(buffer, sizeof(buffer))) << "Buffer should be zeroed";
}

TEST_F(RuntimeDataSecurityTest, SecureMemset_DifferentValues) {
    // SCENARIO: Test memset with different values
    std::vector<int> values = {0, 0x55, 0xAA, 0xFF, 42};
    
    for (int value : values) {
        char buffer[32];
        memset(buffer, 0, sizeof(buffer)); // Initialize
        
        secure_memset(buffer, value, sizeof(buffer));
        
        EXPECT_TRUE(isAllValue(buffer, sizeof(buffer), (unsigned char)value))
            << "Buffer should be filled with value " << value;
    }
}

TEST_F(RuntimeDataSecurityTest, SecureMemset_DifferentSizes) {
    // SCENARIO: Test with different buffer sizes
    for (size_t size : test_sizes) {
        char* buffer = new char[size];
        memset(buffer, 0xCC, size); // Fill with pattern
        
        secure_memset(buffer, 0, size);
        
        EXPECT_TRUE(isAllZeros(buffer, size)) << "Buffer of size " << size << " should be zeroed";
        
        delete[] buffer;
    }
}

TEST_F(RuntimeDataSecurityTest, SecureMemset_NullPointer) {
    // SCENARIO: Test null pointer handling
    void* result = secure_memset(nullptr, 0, 10);
    
    // Should handle gracefully (implementation dependent)
    // Most implementations return the original pointer
    EXPECT_EQ(result, nullptr);
}

// =============================================================================
// 2. PLATFORM SECURE ZERO TESTS
// =============================================================================

TEST_F(RuntimeDataSecurityTest, PlatformSecureZero_BasicFunctionality) {
    // SCENARIO: Test platform-specific secure zeroing
    char buffer[64];
    memset(buffer, 0xBB, sizeof(buffer)); // Fill with pattern
    
    platform_secure_zero(buffer, sizeof(buffer));
    
    EXPECT_TRUE(isAllZeros(buffer, sizeof(buffer))) << "Buffer should be securely zeroed";
}

TEST_F(RuntimeDataSecurityTest, PlatformSecureZero_DifferentSizes) {
    // SCENARIO: Test with different sizes
    for (size_t size : test_sizes) {
        char* buffer = new char[size];
        memset(buffer, 0xDD, size); // Fill with pattern
        
        platform_secure_zero(buffer, size);
        
        EXPECT_TRUE(isAllZeros(buffer, size)) 
            << "Buffer of size " << size << " should be securely zeroed";
        
        delete[] buffer;
    }
}

// =============================================================================
// 3. SECURE WIPE TESTS
// =============================================================================

TEST_F(RuntimeDataSecurityTest, SecureWipe_BasicFunctionality) {
    // SCENARIO: Test secure wipe operation
    char buffer[64];
    strcpy(buffer, "sensitive data to be wiped");
    
    secure_wipe(buffer, sizeof(buffer));
    
    EXPECT_TRUE(isAllZeros(buffer, sizeof(buffer))) << "Buffer should be securely wiped";
}

TEST_F(RuntimeDataSecurityTest, SecureWipe_AllTestSizes) {
    // SCENARIO: Test secure wipe with all test sizes
    for (size_t size : test_sizes) {
        char* buffer = new char[size];
        memset(buffer, 0xEE, size); // Fill with pattern
        
        secure_wipe(buffer, size);
        
        EXPECT_TRUE(isAllZeros(buffer, size)) 
            << "Buffer of size " << size << " should be securely wiped";
        
        delete[] buffer;
    }
}

TEST_F(RuntimeDataSecurityTest, SecureWipe_SensitiveData) {
    // SCENARIO: Test wiping actual sensitive data
    for (const std::string& sensitive : test_strings) {
        char* buffer = new char[sensitive.length() + 1];
        strcpy(buffer, sensitive.c_str());
        
        secure_wipe(buffer, sensitive.length() + 1);
        
        EXPECT_TRUE(isAllZeros(buffer, sensitive.length() + 1))
            << "Sensitive data should be wiped: " << sensitive;
        
        delete[] buffer;
    }
}

// =============================================================================
// 4. SECURE CLEAR STRING TESTS
// =============================================================================

TEST_F(RuntimeDataSecurityTest, SecureClearString_BasicFunctionality) {
    // SCENARIO: Test secure string clearing
    std::string test_string = "sensitive password";
    
    secure_clear_string(test_string);
    
    EXPECT_TRUE(test_string.empty()) << "String should be empty after clearing";
}

TEST_F(RuntimeDataSecurityTest, SecureClearString_AllTestStrings) {
    // SCENARIO: Test clearing all test strings
    for (const std::string& original : test_strings) {
        std::string test_string = original;
        
        secure_clear_string(test_string);
        
        EXPECT_TRUE(test_string.empty()) << "String should be empty: " << original;
    }
}

TEST_F(RuntimeDataSecurityTest, SecureClearString_EmptyString) {
    // SCENARIO: Test clearing empty string
    std::string empty_string;
    
    secure_clear_string(empty_string);
    
    EXPECT_TRUE(empty_string.empty()) << "Empty string should remain empty";
}

// =============================================================================
// 5. VERIFY SECURE WIPE TESTS
// =============================================================================

TEST_F(RuntimeDataSecurityTest, VerifySecureWipe_ZeroedBuffer) {
    // SCENARIO: Verify that zeroed buffer passes verification
    char buffer[64];
    memset(buffer, 0, sizeof(buffer));
    
    bool result = verify_secure_wipe(buffer, sizeof(buffer));
    
    EXPECT_TRUE(result) << "Zeroed buffer should pass verification";
}

TEST_F(RuntimeDataSecurityTest, VerifySecureWipe_NonZeroBuffer) {
    // SCENARIO: Verify that non-zero buffer fails verification
    char buffer[64];
    memset(buffer, 0xAA, sizeof(buffer));
    
    bool result = verify_secure_wipe(buffer, sizeof(buffer));
    
    EXPECT_FALSE(result) << "Non-zero buffer should fail verification";
}

TEST_F(RuntimeDataSecurityTest, VerifySecureWipe_PartiallyZeroed) {
    // SCENARIO: Buffer with some non-zero bytes should fail
    char buffer[64];
    memset(buffer, 0, sizeof(buffer));
    buffer[32] = 0x01; // One non-zero byte
    
    bool result = verify_secure_wipe(buffer, sizeof(buffer));
    
    EXPECT_FALSE(result) << "Partially zeroed buffer should fail verification";
}

// =============================================================================
// 6. SECURE STRING CLASS TESTS
// =============================================================================

TEST_F(RuntimeDataSecurityTest, SecureString_DefaultConstructor) {
    // SCENARIO: Test default constructor
    SecureString secure_str;
    
    EXPECT_EQ(secure_str.length(), 0) << "Default constructed string should be empty";
    EXPECT_TRUE(secure_str.empty()) << "Default constructed string should be empty";
}

TEST_F(RuntimeDataSecurityTest, SecureString_ConstructorWithString) {
    // SCENARIO: Test constructor with string
    const char* test_str = "test string";
    SecureString secure_str(test_str);
    
    EXPECT_EQ(secure_str.length(), strlen(test_str)) << "Length should match";
    EXPECT_STREQ(secure_str.c_str(), test_str) << "Content should match";
}

TEST_F(RuntimeDataSecurityTest, SecureString_Assignment) {
    // SCENARIO: Test string assignment
    SecureString secure_str;
    const char* test_str = "assigned string";
    
    secure_str.assign(test_str);
    
    EXPECT_EQ(secure_str.length(), strlen(test_str)) << "Length should match after assignment";
    EXPECT_STREQ(secure_str.c_str(), test_str) << "Content should match after assignment";
}

TEST_F(RuntimeDataSecurityTest, SecureString_Append) {
    // SCENARIO: Test string append
    SecureString secure_str("hello");
    
    secure_str.append(" world");
    
    EXPECT_STREQ(secure_str.c_str(), "hello world") << "Append should work correctly";
    EXPECT_EQ(secure_str.length(), 11) << "Length should be correct after append";
}

TEST_F(RuntimeDataSecurityTest, SecureString_Clear) {
    // SCENARIO: Test string clear
    SecureString secure_str("sensitive data");
    
    secure_str.clear();
    
    EXPECT_EQ(secure_str.length(), 0) << "String should be empty after clear";
    EXPECT_TRUE(secure_str.empty()) << "String should be empty after clear";
}

TEST_F(RuntimeDataSecurityTest, SecureString_CopySemantics) {
    // SCENARIO: Test copy semantics (SecureString doesn't support copy constructor)
    SecureString original("original string");
    
    // Create another string with same content instead of copy
    SecureString similar("original string");
    
    EXPECT_EQ(similar.length(), original.length()) << "Similar string should have same length";
    EXPECT_STREQ(similar.c_str(), original.c_str()) << "Similar string should have same content";
}

TEST_F(RuntimeDataSecurityTest, SecureString_AllTestStrings) {
    // SCENARIO: Test SecureString with all test strings
    for (const std::string& test_str : test_strings) {
        SecureString secure_str(test_str.c_str());
        
        EXPECT_EQ(secure_str.length(), test_str.length()) 
            << "Length should match for: " << test_str;
        EXPECT_STREQ(secure_str.c_str(), test_str.c_str()) 
            << "Content should match for: " << test_str;
    }
}

// =============================================================================
// 7. SECURE INPUT TESTS (Limited testing due to user interaction)
// =============================================================================

TEST_F(RuntimeDataSecurityTest, SecureInput_NullInputs) {
    // SCENARIO: Test null input handling
    char buffer[64];
    
    EXPECT_FALSE(secure_input(nullptr, buffer, sizeof(buffer), false));
    EXPECT_FALSE(secure_input("prompt", nullptr, sizeof(buffer), false));
    EXPECT_FALSE(secure_input("prompt", buffer, 0, false));
}

// =============================================================================
// 8. TEST FUNCTIONS VERIFICATION
// =============================================================================

TEST_F(RuntimeDataSecurityTest, TestFunctions_ExecuteWithoutCrash) {
    // SCENARIO: Verify test functions can execute without crashing
    // Note: Test functions may not be publicly exposed in header
    
    // Test our own implementations instead
    char buffer[64];
    strcpy(buffer, "test data");
    secure_wipe(buffer, sizeof(buffer));
    EXPECT_TRUE(verify_secure_wipe(buffer, sizeof(buffer)));
    
    SecureString test_str("test");
    test_str.clear();
    EXPECT_TRUE(test_str.empty());
}

// =============================================================================
// 9. INTEGRATION TESTS
// =============================================================================

TEST_F(RuntimeDataSecurityTest, Integration_SecureWipeWorkflow) {
    // SCENARIO: Complete secure wipe workflow
    const char* sensitive_data = "very sensitive password";
    size_t data_size = strlen(sensitive_data) + 1;
    
    char* buffer = new char[data_size];
    strcpy(buffer, sensitive_data);
    
    // Step 1: Verify data is there
    EXPECT_STREQ(buffer, sensitive_data);
    
    // Step 2: Secure wipe
    secure_wipe(buffer, data_size);
    
    // Step 3: Verify wipe
    EXPECT_TRUE(verify_secure_wipe(buffer, data_size));
    EXPECT_TRUE(isAllZeros(buffer, data_size));
    
    delete[] buffer;
}

TEST_F(RuntimeDataSecurityTest, Integration_SecureStringLifecycle) {
    // SCENARIO: Complete SecureString lifecycle
    const char* original = "lifecycle test string";
    
    // Create and initialize
    SecureString secure_str(original);
    EXPECT_STREQ(secure_str.c_str(), original);
    
    // Append data
    secure_str.append(" appended");
    EXPECT_STREQ(secure_str.c_str(), "lifecycle test string appended");
    
    // Clear and verify
    secure_str.clear();
    EXPECT_TRUE(secure_str.empty());
    EXPECT_EQ(secure_str.length(), 0);
}

// =============================================================================
// 10. ACTUAL FUNCTION TESTS - Call implementation functions for coverage
// =============================================================================

TEST_F(RuntimeDataSecurityTest, ActualFunction_SecureMemset) {
    // SCENARIO: Call secure_memset() function directly
    char buffer[32];
    memset(buffer, 0xFF, sizeof(buffer));
    
    void* result = secure_memset(buffer, 0, sizeof(buffer));
    EXPECT_EQ(result, buffer);
    EXPECT_TRUE(isAllZeros(buffer, sizeof(buffer)));
}

TEST_F(RuntimeDataSecurityTest, ActualFunction_PlatformSecureZero) {
    // SCENARIO: Call platform_secure_zero() function directly
    char buffer[64];
    memset(buffer, 0xAA, sizeof(buffer));
    
    platform_secure_zero(buffer, sizeof(buffer));
    EXPECT_TRUE(isAllZeros(buffer, sizeof(buffer)));
}

TEST_F(RuntimeDataSecurityTest, ActualFunction_SecureWipe) {
    // SCENARIO: Call secure_wipe() function directly
    char buffer[128];
    strcpy(buffer, "data to wipe");
    
    secure_wipe(buffer, sizeof(buffer));
    EXPECT_TRUE(isAllZeros(buffer, sizeof(buffer)));
}

TEST_F(RuntimeDataSecurityTest, ActualFunction_SecureClearString) {
    // SCENARIO: Call secure_clear_string() function directly
    std::string test_str = "string to clear";
    
    secure_clear_string(test_str);
    EXPECT_TRUE(test_str.empty());
}

TEST_F(RuntimeDataSecurityTest, ActualFunction_VerifySecureWipe) {
    // SCENARIO: Call verify_secure_wipe() function directly
    char buffer[32];
    memset(buffer, 0, sizeof(buffer));
    
    bool result = verify_secure_wipe(buffer, sizeof(buffer));
    EXPECT_TRUE(result);
    
    buffer[0] = 1;
    bool result2 = verify_secure_wipe(buffer, sizeof(buffer));
    EXPECT_FALSE(result2);
}

TEST_F(RuntimeDataSecurityTest, ActualFunction_SecureStringOperations) {
    // SCENARIO: Call SecureString methods directly
    SecureString str1;
    EXPECT_TRUE(str1.empty());
    
    SecureString str2("test");
    EXPECT_EQ(str2.length(), 4);
    EXPECT_STREQ(str2.c_str(), "test");
    
    str2.append(" string");
    EXPECT_STREQ(str2.c_str(), "test string");
    
    str2.clear();
    EXPECT_TRUE(str2.empty());
}

TEST_F(RuntimeDataSecurityTest, ActualFunction_CallAllFunctionsForCoverage) {
    // SCENARIO: Call all runtime data security functions to ensure coverage
    
    // Test 1: Memory operations
    char buffer[256];
    memset(buffer, 0xFF, sizeof(buffer));
    
    secure_memset(buffer, 0, sizeof(buffer));
    EXPECT_TRUE(isAllZeros(buffer, sizeof(buffer)));
    
    memset(buffer, 0xAA, sizeof(buffer));
    platform_secure_zero(buffer, sizeof(buffer));
    EXPECT_TRUE(isAllZeros(buffer, sizeof(buffer)));
    
    strcpy(buffer, "sensitive data");
    secure_wipe(buffer, sizeof(buffer));
    EXPECT_TRUE(verify_secure_wipe(buffer, sizeof(buffer)));
    
    // Test 2: String operations
    std::string test_string = "test string for clearing";
    secure_clear_string(test_string);
    EXPECT_TRUE(test_string.empty());
    
    // Test 3: SecureString class
    SecureString secure_str("initial");
    EXPECT_STREQ(secure_str.c_str(), "initial");
    
    secure_str.append(" appended");
    EXPECT_STREQ(secure_str.c_str(), "initial appended");
    
    // Create another string with same content instead of copy
    SecureString similar_str("initial appended");
    EXPECT_STREQ(similar_str.c_str(), secure_str.c_str());
    
    secure_str.clear();
    EXPECT_TRUE(secure_str.empty());
    
    // Test 4: Execute secure operations
    char test_buffer[128];
    strcpy(test_buffer, "test data for verification");
    secure_wipe(test_buffer, sizeof(test_buffer));
    EXPECT_TRUE(verify_secure_wipe(test_buffer, sizeof(test_buffer)));
}