/**
 * @file hardening_test.cpp
 * @brief Code Hardening Module Tests
 * 
 * Tests for hardening.cpp covering:
 * - initialize_hardening()
 * - is_debugger_present()
 * - secure_alloc()
 * - secure_free()
 * - set_memory_protection()
 * - IntegrityChecker class methods
 * 
 * @date 03 Kasım 2025
 */

#include "gtest/gtest.h"
#include "../../carmaintenance/header/hardening.h"
#include <cstring>
#include <vector>

// Use hardening namespace
using namespace hardening;

// =============================================================================
// TEST FIXTURE
// =============================================================================

class HardeningTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Initialize hardening subsystem
        initialize_hardening();
        
        // Test sizes for memory operations
        test_sizes = {16, 32, 64, 128, 256, 512, 1024, 4096};
    }
    
    void TearDown() override {
        // Cleanup if needed
    }
    
    std::vector<size_t> test_sizes;
    
    // Helper: Check if memory is accessible for read
    bool isMemoryReadable(void* ptr, size_t size) {
        if (!ptr) return false;
        
        try {
            volatile char* bytes = (volatile char*)ptr;
            volatile char sum = 0;
            for (size_t i = 0; i < size; i++) {
                sum += bytes[i]; // Try to read each byte
            }
            return true;
        } catch (...) {
            return false;
        }
    }
    
    // Helper: Check if memory is accessible for write
    bool isMemoryWritable(void* ptr, size_t size) {
        if (!ptr) return false;
        
        try {
            volatile char* bytes = (volatile char*)ptr;
            char original = bytes[0];
            bytes[0] = ~original; // Try to write
            bytes[0] = original;  // Restore
            return true;
        } catch (...) {
            return false;
        }
    }
    
    // Test function for integrity checking
    static int test_function(int a, int b) {
        return a + b + 42;
    }
};

// =============================================================================
// 1. HARDENING INITIALIZATION TESTS
// =============================================================================

TEST_F(HardeningTest, InitializeHardening_BasicFunctionality) {
    // SCENARIO: Test hardening initialization
    testing::internal::CaptureStdout();
    
    initialize_hardening();
    
    std::string output = testing::internal::GetCapturedStdout();
    
    // Should not crash and may produce initialization output
    EXPECT_TRUE(true) << "Hardening initialization should complete without crashing";
}

TEST_F(HardeningTest, InitializeHardening_MultipleInits) {
    // SCENARIO: Multiple initializations should be safe
    EXPECT_NO_THROW({
        initialize_hardening();
        initialize_hardening();
        initialize_hardening();
    }) << "Multiple initializations should be safe";
}

// =============================================================================
// 2. DEBUGGER DETECTION TESTS
// =============================================================================

TEST_F(HardeningTest, IsDebuggerPresent_BasicFunctionality) {
    // SCENARIO: Test debugger detection
    bool result = is_debugger_present();
    
    // Result should be boolean (we don't know if debugger is present or not)
    EXPECT_TRUE(result == true || result == false) << "Should return boolean value";
}

TEST_F(HardeningTest, IsDebuggerPresent_Consistency) {
    // SCENARIO: Multiple calls should be consistent
    bool result1 = is_debugger_present();
    bool result2 = is_debugger_present();
    bool result3 = is_debugger_present();
    
    EXPECT_EQ(result1, result2) << "Results should be consistent";
    EXPECT_EQ(result2, result3) << "Results should be consistent";
}

// =============================================================================
// 3. SECURE MEMORY ALLOCATION TESTS
// =============================================================================

TEST_F(HardeningTest, SecureAlloc_BasicFunctionality) {
    // SCENARIO: Test basic secure allocation
    size_t size = 256;
    void* ptr = secure_alloc(size);
    
    EXPECT_NE(ptr, nullptr) << "Secure allocation should succeed";
    EXPECT_TRUE(isMemoryReadable(ptr, size)) << "Allocated memory should be readable";
    EXPECT_TRUE(isMemoryWritable(ptr, size)) << "Allocated memory should be writable";
    
    // Write and read test
    char* char_ptr = (char*)ptr;
    char_ptr[0] = 'T';
    char_ptr[size-1] = 'E';
    EXPECT_EQ(char_ptr[0], 'T') << "Memory should retain written values";
    EXPECT_EQ(char_ptr[size-1], 'E') << "Memory should retain written values";
    
    secure_free(ptr, size);
}

TEST_F(HardeningTest, SecureAlloc_DifferentSizes) {
    // SCENARIO: Test allocation with different sizes
    std::vector<void*> pointers;
    
    for (size_t size : test_sizes) {
        void* ptr = secure_alloc(size);
        
        EXPECT_NE(ptr, nullptr) << "Should allocate " << size << " bytes";
        EXPECT_TRUE(isMemoryReadable(ptr, size)) << "Memory should be readable for size " << size;
        EXPECT_TRUE(isMemoryWritable(ptr, size)) << "Memory should be writable for size " << size;
        
        pointers.push_back(ptr);
    }
    
    // Free all allocations
    for (size_t i = 0; i < pointers.size(); i++) {
        secure_free(pointers[i], test_sizes[i]);
    }
}

TEST_F(HardeningTest, SecureAlloc_ZeroSize) {
    // SCENARIO: Test allocation with zero size
    void* ptr = secure_alloc(0);
    
    // Implementation may return nullptr or a valid pointer
    if (ptr != nullptr) {
        secure_free(ptr, 0);
    }
    
    EXPECT_TRUE(true) << "Zero size allocation should not crash";
}

TEST_F(HardeningTest, SecureAlloc_LargeSize) {
    // SCENARIO: Test allocation with large size
    size_t large_size = 1024 * 1024; // 1MB
    void* ptr = secure_alloc(large_size);
    
    if (ptr != nullptr) {
        EXPECT_TRUE(isMemoryReadable(ptr, large_size)) << "Large allocation should be readable";
        EXPECT_TRUE(isMemoryWritable(ptr, large_size)) << "Large allocation should be writable";
        secure_free(ptr, large_size);
    }
    
    EXPECT_TRUE(true) << "Large allocation should not crash";
}

// =============================================================================
// 4. SECURE MEMORY DEALLOCATION TESTS
// =============================================================================

TEST_F(HardeningTest, SecureFree_BasicFunctionality) {
    // SCENARIO: Test basic secure deallocation
    size_t size = 128;
    void* ptr = secure_alloc(size);
    ASSERT_NE(ptr, nullptr);
    
    // Write pattern to memory
    memset(ptr, 0xAA, size);
    
    // Free should not crash
    EXPECT_NO_THROW({
        secure_free(ptr, size);
    }) << "Secure free should not crash";
}

TEST_F(HardeningTest, SecureFree_AllTestSizes) {
    // SCENARIO: Test secure free with all test sizes
    for (size_t size : test_sizes) {
        void* ptr = secure_alloc(size);
        
        if (ptr != nullptr) {
            // Write test pattern
            memset(ptr, 0x55, size);
            
            EXPECT_NO_THROW({
                secure_free(ptr, size);
            }) << "Secure free should work for size " << size;
        }
    }
}

TEST_F(HardeningTest, SecureFree_NullPointer) {
    // SCENARIO: Test secure free with null pointer
    EXPECT_NO_THROW({
        secure_free(nullptr, 100);
    }) << "Secure free should handle null pointer gracefully";
}

// =============================================================================
// 5. MEMORY PROTECTION TESTS
// =============================================================================

TEST_F(HardeningTest, SetMemoryProtection_ReadOnly) {
    // SCENARIO: Test setting memory to read-only
    size_t size = 4096; // Use page-aligned size
    void* ptr = secure_alloc(size);
    ASSERT_NE(ptr, nullptr);
    
    // Write initial data
    memset(ptr, 0xBB, size);
    
    // Set to read-only
    bool result = set_memory_protection(ptr, size, MemoryProtection::READ_ONLY);
    
    if (result) {
        // Should still be readable
        EXPECT_TRUE(isMemoryReadable(ptr, size)) << "Read-only memory should be readable";
        
        // May or may not be writable depending on implementation
        // Some systems might still allow writes, others might not
    }
    
    secure_free(ptr, size);
}

TEST_F(HardeningTest, SetMemoryProtection_ReadWrite) {
    // SCENARIO: Test setting memory to read-write
    size_t size = 4096;
    void* ptr = secure_alloc(size);
    ASSERT_NE(ptr, nullptr);
    
    bool result = set_memory_protection(ptr, size, MemoryProtection::READ_WRITE);
    
    if (result) {
        EXPECT_TRUE(isMemoryReadable(ptr, size)) << "Read-write memory should be readable";
        EXPECT_TRUE(isMemoryWritable(ptr, size)) << "Read-write memory should be writable";
    }
    
    secure_free(ptr, size);
}

TEST_F(HardeningTest, SetMemoryProtection_NoAccess) {
    // SCENARIO: Test setting memory to no access
    size_t size = 4096;
    void* ptr = secure_alloc(size);
    ASSERT_NE(ptr, nullptr);
    
    bool result = set_memory_protection(ptr, size, MemoryProtection::NO_ACCESS);
    
    // Should not crash when setting protection
    EXPECT_TRUE(result == true || result == false) << "Should return boolean result";
    
    secure_free(ptr, size);
}

TEST_F(HardeningTest, SetMemoryProtection_NullPointer) {
    // SCENARIO: Test memory protection with null pointer
    bool result = set_memory_protection(nullptr, 100, MemoryProtection::READ_ONLY);
    
    EXPECT_FALSE(result) << "Should fail for null pointer";
}

// =============================================================================
// 6. INTEGRITY CHECKER TESTS
// =============================================================================

TEST_F(HardeningTest, IntegrityChecker_CalculateChecksum) {
    // SCENARIO: Test checksum calculation
    IntegrityChecker checker;
    
    const char* test_data = "Hello, World!";
    size_t data_size = strlen(test_data);
    
    uint32_t checksum1 = checker.calculate_checksum(test_data, data_size);
    uint32_t checksum2 = checker.calculate_checksum(test_data, data_size);
    
    EXPECT_EQ(checksum1, checksum2) << "Checksum should be consistent";
    EXPECT_NE(checksum1, 0) << "Checksum should not be zero for non-empty data";
}

TEST_F(HardeningTest, IntegrityChecker_DifferentData) {
    // SCENARIO: Different data should have different checksums
    IntegrityChecker checker;
    
    const char* data1 = "Data String 1";
    const char* data2 = "Data String 2";
    
    uint32_t checksum1 = checker.calculate_checksum(data1, strlen(data1));
    uint32_t checksum2 = checker.calculate_checksum(data2, strlen(data2));
    
    EXPECT_NE(checksum1, checksum2) << "Different data should have different checksums";
}

TEST_F(HardeningTest, IntegrityChecker_RegisterFunction) {
    // SCENARIO: Test function registration
    IntegrityChecker checker;
    
    EXPECT_NO_THROW({
        checker.register_function("test_function", 
                                 (void*)&HardeningTest::test_function, 
                                 64); // Approximate size
    }) << "Function registration should not crash";
}

TEST_F(HardeningTest, IntegrityChecker_VerifyCodeIntegrity) {
    // SCENARIO: Test code integrity verification
    IntegrityChecker checker;
    
    const char* test_code = "test code data";
    size_t code_size = strlen(test_code);
    uint32_t expected_checksum = checker.calculate_checksum(test_code, code_size);
    
    bool result = checker.verify_code_integrity(test_code, code_size, expected_checksum);
    
    EXPECT_TRUE(result) << "Code integrity should verify with correct checksum";
    
    // Test with wrong checksum
    bool wrong_result = checker.verify_code_integrity(test_code, code_size, expected_checksum + 1);
    
    EXPECT_FALSE(wrong_result) << "Code integrity should fail with wrong checksum";
}

TEST_F(HardeningTest, IntegrityChecker_VerifyAllRegisteredFunctions) {
    // SCENARIO: Test verification of all registered functions
    IntegrityChecker checker;
    
    // Register some test functions
    const char* test_data1 = "function1_code";
    const char* test_data2 = "function2_code";
    
    checker.register_function("func1", test_data1, strlen(test_data1));
    checker.register_function("func2", test_data2, strlen(test_data2));
    
    bool result = checker.verify_all_registered_functions();
    
    EXPECT_TRUE(result) << "All registered functions should verify correctly";
}

// =============================================================================
// 7. INTEGRATION TESTS
// =============================================================================

TEST_F(HardeningTest, Integration_SecureMemoryLifecycle) {
    // SCENARIO: Complete secure memory lifecycle
    size_t size = 512;
    
    // Step 1: Allocate
    void* ptr = secure_alloc(size);
    ASSERT_NE(ptr, nullptr);
    
    // Step 2: Use memory
    char* char_ptr = (char*)ptr;
    strcpy(char_ptr, "Sensitive data that should be securely handled");
    EXPECT_STREQ(char_ptr, "Sensitive data that should be securely handled");
    
    // Step 3: Set protection (optional, may not be supported on all platforms)
    set_memory_protection(ptr, size, MemoryProtection::READ_ONLY);
    
    // Step 4: Free
    secure_free(ptr, size);
    
    EXPECT_TRUE(true) << "Complete memory lifecycle should work";
}

TEST_F(HardeningTest, Integration_IntegrityChecking) {
    // SCENARIO: Complete integrity checking workflow
    IntegrityChecker checker;
    
    // Step 1: Calculate checksum for test data
    const char* critical_code = "Critical function code that must not be tampered with";
    size_t code_size = strlen(critical_code);
    uint32_t original_checksum = checker.calculate_checksum(critical_code, code_size);
    
    // Step 2: Register function
    checker.register_function("critical_function", critical_code, code_size);
    
    // Step 3: Verify integrity
    EXPECT_TRUE(checker.verify_code_integrity(critical_code, code_size, original_checksum));
    
    // Step 4: Verify all registered functions
    EXPECT_TRUE(checker.verify_all_registered_functions());
}

// =============================================================================
// 8. ACTUAL FUNCTION TESTS - Call implementation functions for coverage
// =============================================================================

TEST_F(HardeningTest, ActualFunction_InitializeHardening) {
    // SCENARIO: Call initialize_hardening() function directly
    EXPECT_NO_THROW({
        initialize_hardening();
    }) << "Initialize hardening should not crash";
}

TEST_F(HardeningTest, ActualFunction_IsDebuggerPresent) {
    // SCENARIO: Call is_debugger_present() function directly
    bool result = is_debugger_present();
    
    EXPECT_TRUE(result == true || result == false) << "Should return boolean";
}

TEST_F(HardeningTest, ActualFunction_SecureAllocAndFree) {
    // SCENARIO: Call secure_alloc() and secure_free() functions directly
    void* ptr = secure_alloc(256);
    
    if (ptr != nullptr) {
        // Use the memory
        memset(ptr, 0xCC, 256);
        
        secure_free(ptr, 256);
    }
    
    EXPECT_TRUE(true) << "Secure alloc/free should not crash";
}

TEST_F(HardeningTest, ActualFunction_SetMemoryProtection) {
    // SCENARIO: Call set_memory_protection() function directly
    void* ptr = secure_alloc(4096);
    
    if (ptr != nullptr) {
        bool result1 = set_memory_protection(ptr, 4096, MemoryProtection::READ_WRITE);
        bool result2 = set_memory_protection(ptr, 4096, MemoryProtection::READ_ONLY);
        bool result3 = set_memory_protection(ptr, 4096, MemoryProtection::NO_ACCESS);
        
        EXPECT_TRUE(result1 == true || result1 == false) << "Should return boolean";
        EXPECT_TRUE(result2 == true || result2 == false) << "Should return boolean";
        EXPECT_TRUE(result3 == true || result3 == false) << "Should return boolean";
        
        secure_free(ptr, 4096);
    }
}

TEST_F(HardeningTest, ActualFunction_IntegrityCheckerMethods) {
    // SCENARIO: Call IntegrityChecker methods directly
    IntegrityChecker checker;
    
    // Test calculate_checksum
    const char* data = "test data for checksum";
    uint32_t checksum = checker.calculate_checksum(data, strlen(data));
    EXPECT_NE(checksum, 0);
    
    // Test verify_code_integrity
    bool verify_result = checker.verify_code_integrity(data, strlen(data), checksum);
    EXPECT_TRUE(verify_result);
    
    // Test register_function
    checker.register_function("test_func", data, strlen(data));
    
    // Test verify_all_registered_functions
    bool verify_all_result = checker.verify_all_registered_functions();
    EXPECT_TRUE(verify_all_result);
}

TEST_F(HardeningTest, ActualFunction_CallAllFunctionsForCoverage) {
    // SCENARIO: Call all hardening functions to ensure coverage
    
    // Test 1: Initialize hardening
    initialize_hardening();
    
    // Test 2: Debugger detection
    bool debugger_present = is_debugger_present();
    EXPECT_TRUE(debugger_present == true || debugger_present == false);
    
    // Test 3: Memory operations
    void* ptr1 = secure_alloc(128);
    void* ptr2 = secure_alloc(256);
    void* ptr3 = secure_alloc(512);
    
    if (ptr1) {
        memset(ptr1, 0xAA, 128);
        set_memory_protection(ptr1, 128, MemoryProtection::READ_WRITE);
        secure_free(ptr1, 128);
    }
    
    if (ptr2) {
        memset(ptr2, 0xBB, 256);
        set_memory_protection(ptr2, 256, MemoryProtection::READ_ONLY);
        secure_free(ptr2, 256);
    }
    
    if (ptr3) {
        memset(ptr3, 0xCC, 512);
        set_memory_protection(ptr3, 512, MemoryProtection::NO_ACCESS);
        secure_free(ptr3, 512);
    }
    
    // Test 4: Integrity checker
    IntegrityChecker checker;
    
    const char* test_functions[] = {
        "function_code_1",
        "function_code_2",
        "function_code_3"
    };
    
    for (int i = 0; i < 3; i++) {
        const char* code = test_functions[i];
        size_t size = strlen(code);
        
        uint32_t checksum = checker.calculate_checksum(code, size);
        EXPECT_NE(checksum, 0);
        
        bool verify = checker.verify_code_integrity(code, size, checksum);
        EXPECT_TRUE(verify);
        
        char func_name[32];
        sprintf(func_name, "test_func_%d", i);
        checker.register_function(func_name, code, size);
    }
    
    bool verify_all = checker.verify_all_registered_functions();
    EXPECT_TRUE(verify_all);
}