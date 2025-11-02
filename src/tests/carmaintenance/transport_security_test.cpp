/**
 * @file transport_security_test.cpp
 * @brief Transport Security Module Tests
 * 
 * Tests for transport_security.cpp covering:
 * - generate_random_bytes()
 * - generate_session_key()
 * - is_session_key_valid()
 * - rotate_session_key()
 * - compute_hmac_sha256()
 * - verify_hmac()
 * - TransportSecurityContext class methods
 * 
 * @date 03 Kasım 2025
 */

#include "gtest/gtest.h"
#include "../../carmaintenance/header/transport_security.h"
#include "../../carmaintenance/header/runtime_data_security.h"
#include <string>
#include <cstring>
#include <vector>
#include <ctime>

// =============================================================================
// TEST FIXTURE
// =============================================================================

class TransportSecurityTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Initialize test data
        test_passwords = {
            "password123",
            "secure_password!@#",
            "P@ssw0rd",
            "verylongpasswordwithmanycharacters",
            "123456",
            ""
        };
        
        test_data = {
            "Hello World",
            "Sensitive data for HMAC testing",
            "Special chars: !@#$%^&*()",
            "Very long message with many characters that should be properly authenticated with HMAC-SHA256",
            "",
            "1234567890",
            "Unicode: üñîçödé"
        };
    }
    
    std::vector<std::string> test_passwords;
    std::vector<std::string> test_data;
    
    // Helper: Check if buffer contains non-zero data
    bool hasNonZeroData(const unsigned char* buffer, size_t length) {
        for (size_t i = 0; i < length; i++) {
            if (buffer[i] != 0) return true;
        }
        return false;
    }
    
    // Helper: Compare two buffers
    bool buffersEqual(const unsigned char* buf1, const unsigned char* buf2, size_t length) {
        return memcmp(buf1, buf2, length) == 0;
    }
};

// =============================================================================
// 1. RANDOM BYTES GENERATION TESTS
// =============================================================================

TEST_F(TransportSecurityTest, GenerateRandomBytes_BasicFunctionality) {
    // SCENARIO: Test basic random byte generation
    unsigned char buffer[32];
    memset(buffer, 0, sizeof(buffer));
    
    bool result = generate_random_bytes(buffer, 32);
    
    EXPECT_TRUE(result) << "Random byte generation should succeed";
    EXPECT_TRUE(hasNonZeroData(buffer, 32)) << "Random bytes should contain non-zero data";
}

TEST_F(TransportSecurityTest, GenerateRandomBytes_DifferentSizes) {
    // SCENARIO: Test different buffer sizes
    std::vector<size_t> sizes = {1, 16, 32, 64, 128, 256};
    
    for (size_t size : sizes) {
        unsigned char* buffer = new unsigned char[size];
        memset(buffer, 0, size);
        
        bool result = generate_random_bytes(buffer, size);
        
        EXPECT_TRUE(result) << "Should generate " << size << " random bytes";
        EXPECT_TRUE(hasNonZeroData(buffer, size)) << "Should have non-zero data for size " << size;
        
        delete[] buffer;
    }
}

TEST_F(TransportSecurityTest, GenerateRandomBytes_Uniqueness) {
    // SCENARIO: Multiple calls should produce different results
    unsigned char buffer1[32], buffer2[32];
    
    EXPECT_TRUE(generate_random_bytes(buffer1, 32));
    EXPECT_TRUE(generate_random_bytes(buffer2, 32));
    
    EXPECT_FALSE(buffersEqual(buffer1, buffer2, 32)) << "Random bytes should be unique";
}

TEST_F(TransportSecurityTest, GenerateRandomBytes_NullInput) {
    // SCENARIO: Test null input handling
    EXPECT_FALSE(generate_random_bytes(nullptr, 32));
    
    unsigned char buffer[32];
    EXPECT_FALSE(generate_random_bytes(buffer, 0));
}

// =============================================================================
// 2. SESSION KEY GENERATION TESTS
// =============================================================================

TEST_F(TransportSecurityTest, GenerateSessionKey_BasicFunctionality) {
    // SCENARIO: Test basic session key generation
    SessionKey key;
    uint32_t lifetime = 3600; // 1 hour
    
    bool result = generate_session_key(&key, lifetime);
    
    EXPECT_TRUE(result) << "Session key generation should succeed";
    EXPECT_NE(key.session_id, 0) << "Session ID should be non-zero";
    EXPECT_TRUE(hasNonZeroData(key.encryption_key, SESSION_KEY_SIZE)) << "Encryption key should be non-zero";
    EXPECT_GT(key.expires_at, time(NULL)) << "Expiration should be in future";
    EXPECT_EQ(key.sequence_number, 0) << "Initial sequence number should be 0";
}

TEST_F(TransportSecurityTest, GenerateSessionKey_DifferentLifetimes) {
    // SCENARIO: Test different session lifetimes
    std::vector<uint32_t> lifetimes = {60, 300, 3600, 86400}; // 1 min to 1 day
    
    for (uint32_t lifetime : lifetimes) {
        SessionKey key;
        bool result = generate_session_key(&key, lifetime);
        
        EXPECT_TRUE(result) << "Should generate key with lifetime " << lifetime;
        
        time_t expected_expiry = time(NULL) + lifetime;
        EXPECT_LE(abs((long)(key.expires_at - expected_expiry)), 2) 
            << "Expiration should be approximately correct for lifetime " << lifetime;
    }
}

TEST_F(TransportSecurityTest, GenerateSessionKey_Uniqueness) {
    // SCENARIO: Multiple keys should be unique
    SessionKey key1, key2;
    
    EXPECT_TRUE(generate_session_key(&key1, 3600));
    EXPECT_TRUE(generate_session_key(&key2, 3600));
    
    EXPECT_NE(key1.session_id, key2.session_id) << "Session IDs should be unique";
    EXPECT_FALSE(buffersEqual(key1.encryption_key, key2.encryption_key, SESSION_KEY_SIZE)) 
        << "Key data should be unique";
}

TEST_F(TransportSecurityTest, GenerateSessionKey_NullInput) {
    // SCENARIO: Test null input handling
    EXPECT_FALSE(generate_session_key(nullptr, 3600));
}

// =============================================================================
// 3. SESSION KEY VALIDATION TESTS
// =============================================================================

TEST_F(TransportSecurityTest, IsSessionKeyValid_ValidKey) {
    // SCENARIO: Valid session key should pass validation
    SessionKey key;
    ASSERT_TRUE(generate_session_key(&key, 3600));
    
    bool result = is_session_key_valid(&key);
    EXPECT_TRUE(result) << "Valid session key should pass validation";
}

TEST_F(TransportSecurityTest, IsSessionKeyValid_ExpiredKey) {
    // SCENARIO: Expired session key should fail validation
    SessionKey key;
    ASSERT_TRUE(generate_session_key(&key, 1)); // 1 second lifetime
    
    // Wait for expiration
    sleep(2);
    
    bool result = is_session_key_valid(&key);
    EXPECT_FALSE(result) << "Expired session key should fail validation";
}

TEST_F(TransportSecurityTest, IsSessionKeyValid_SequenceOverflow) {
    // SCENARIO: Key with sequence number overflow should fail
    SessionKey key;
    ASSERT_TRUE(generate_session_key(&key, 3600));
    
    key.sequence_number = UINT32_MAX - 500; // Near overflow
    
    bool result = is_session_key_valid(&key);
    EXPECT_FALSE(result) << "Key near sequence overflow should fail validation";
}

TEST_F(TransportSecurityTest, IsSessionKeyValid_NullInput) {
    // SCENARIO: Test null input handling
    EXPECT_FALSE(is_session_key_valid(nullptr));
}

// =============================================================================
// 4. SESSION KEY ROTATION TESTS
// =============================================================================

TEST_F(TransportSecurityTest, RotateSessionKey_BasicFunctionality) {
    // SCENARIO: Test basic key rotation
    SessionKey old_key, new_key;
    ASSERT_TRUE(generate_session_key(&old_key, 3600));
    
    bool result = rotate_session_key(&old_key, &new_key);
    
    EXPECT_TRUE(result) << "Key rotation should succeed";
    EXPECT_NE(old_key.session_id, new_key.session_id) << "New key should have different session ID";
    EXPECT_FALSE(buffersEqual(old_key.encryption_key, new_key.encryption_key, SESSION_KEY_SIZE))
        << "New key should have different key data";
    
    // New key should have similar expiration time
    EXPECT_LE(abs((long)(new_key.expires_at - old_key.expires_at)), 5)
        << "New key should have similar expiration time";
}

TEST_F(TransportSecurityTest, RotateSessionKey_PreservesLifetime) {
    // SCENARIO: Rotation should preserve remaining lifetime
    SessionKey old_key, new_key;
    ASSERT_TRUE(generate_session_key(&old_key, 7200)); // 2 hours
    
    // Simulate some time passing
    old_key.expires_at -= 3600; // Subtract 1 hour (simulate 1 hour usage)
    
    bool result = rotate_session_key(&old_key, &new_key);
    
    EXPECT_TRUE(result);
    
    // New key should expire around same time as old key
    EXPECT_LE(abs((long)(new_key.expires_at - old_key.expires_at)), 10)
        << "New key should preserve remaining lifetime";
}

TEST_F(TransportSecurityTest, RotateSessionKey_NullInputs) {
    // SCENARIO: Test null input handling
    SessionKey key;
    
    EXPECT_FALSE(rotate_session_key(nullptr, &key));
    EXPECT_FALSE(rotate_session_key(&key, nullptr));
    EXPECT_FALSE(rotate_session_key(nullptr, nullptr));
}

// =============================================================================
// 5. HMAC COMPUTATION TESTS
// =============================================================================

TEST_F(TransportSecurityTest, ComputeHmacSha256_BasicFunctionality) {
    // SCENARIO: Test basic HMAC computation
    unsigned char key[32];
    unsigned char hmac[32];
    const char* message = "test message";
    
    // Generate test key
    ASSERT_TRUE(generate_random_bytes(key, 32));
    
    bool result = compute_hmac_sha256(key, 32, 
                                     (const unsigned char*)message, strlen(message),
                                     hmac);
    
    EXPECT_TRUE(result) << "HMAC computation should succeed";
    EXPECT_TRUE(hasNonZeroData(hmac, 32)) << "HMAC should contain non-zero data";
}

TEST_F(TransportSecurityTest, ComputeHmacSha256_Consistency) {
    // SCENARIO: Same input should produce same HMAC
    unsigned char key[32] = {1, 2, 3, 4, 5}; // Fixed key for consistency
    const char* message = "consistent message";
    unsigned char hmac1[32], hmac2[32];
    
    EXPECT_TRUE(compute_hmac_sha256(key, 32, 
                                   (const unsigned char*)message, strlen(message),
                                   hmac1));
    EXPECT_TRUE(compute_hmac_sha256(key, 32,
                                   (const unsigned char*)message, strlen(message),
                                   hmac2));
    
    EXPECT_TRUE(buffersEqual(hmac1, hmac2, 32)) << "HMAC should be consistent";
}

TEST_F(TransportSecurityTest, ComputeHmacSha256_DifferentMessages) {
    // SCENARIO: Different messages should produce different HMACs
    unsigned char key[32] = {1, 2, 3, 4, 5};
    const char* message1 = "message1";
    const char* message2 = "message2";
    unsigned char hmac1[32], hmac2[32];
    
    EXPECT_TRUE(compute_hmac_sha256(key, 32,
                                   (const unsigned char*)message1, strlen(message1),
                                   hmac1));
    EXPECT_TRUE(compute_hmac_sha256(key, 32,
                                   (const unsigned char*)message2, strlen(message2),
                                   hmac2));
    
    EXPECT_FALSE(buffersEqual(hmac1, hmac2, 32)) << "Different messages should have different HMACs";
}

TEST_F(TransportSecurityTest, ComputeHmacSha256_AllTestData) {
    // SCENARIO: Test HMAC with all test data
    unsigned char key[32];
    ASSERT_TRUE(generate_random_bytes(key, 32));
    
    for (const std::string& data : test_data) {
        unsigned char hmac[32];
        
        bool result = compute_hmac_sha256(key, 32,
                                         (const unsigned char*)data.c_str(), data.length(),
                                         hmac);
        
        EXPECT_TRUE(result) << "HMAC should succeed for data: " << data;
        EXPECT_TRUE(hasNonZeroData(hmac, 32)) << "HMAC should be non-zero for: " << data;
    }
}

// =============================================================================
// 6. HMAC VERIFICATION TESTS
// =============================================================================

TEST_F(TransportSecurityTest, VerifyHmac_CorrectHmac) {
    // SCENARIO: Correct HMAC should verify successfully
    unsigned char hmac1[32], hmac2[32];
    
    // Create identical HMACs
    memset(hmac1, 0xAB, 32);
    memset(hmac2, 0xAB, 32);
    
    bool result = verify_hmac(hmac1, hmac2);
    EXPECT_TRUE(result) << "Identical HMACs should verify";
}

TEST_F(TransportSecurityTest, VerifyHmac_IncorrectHmac) {
    // SCENARIO: Different HMACs should not verify
    unsigned char hmac1[32], hmac2[32];
    
    memset(hmac1, 0xAB, 32);
    memset(hmac2, 0xCD, 32);
    
    bool result = verify_hmac(hmac1, hmac2);
    EXPECT_FALSE(result) << "Different HMACs should not verify";
}

TEST_F(TransportSecurityTest, VerifyHmac_NearlyIdentical) {
    // SCENARIO: HMACs differing by one bit should not verify
    unsigned char hmac1[32], hmac2[32];
    
    memset(hmac1, 0xAB, 32);
    memset(hmac2, 0xAB, 32);
    hmac2[0] = 0xAA; // Change one bit
    
    bool result = verify_hmac(hmac1, hmac2);
    EXPECT_FALSE(result) << "HMACs differing by one bit should not verify";
}

// =============================================================================
// 7. TRANSPORT SECURITY CONTEXT TESTS
// =============================================================================

TEST_F(TransportSecurityTest, TransportSecurityContext_InitializeSession) {
    // SCENARIO: Test context initialization
    TransportSecurityContext context;
    
    bool result = context.initialize_session(3600);
    
    EXPECT_TRUE(result) << "Context initialization should succeed";
    EXPECT_TRUE(context.is_valid()) << "Context should be valid after initialization";
}

TEST_F(TransportSecurityTest, TransportSecurityContext_InitializeFromPassword) {
    // SCENARIO: Test context initialization from password
    TransportSecurityContext context;
    
    bool result = context.initialize_from_password("testpassword", "testsalt");
    
    EXPECT_TRUE(result) << "Password-based initialization should succeed";
    EXPECT_TRUE(context.is_valid()) << "Context should be valid after password initialization";
}

TEST_F(TransportSecurityTest, TransportSecurityContext_SecureMessaging) {
    // SCENARIO: Test secure message send/receive
    TransportSecurityContext context;
    ASSERT_TRUE(context.initialize_session(3600));
    
    std::string original_message = "Hello, secure world!";
    SecureMessage secure_msg;
    std::string received_message;
    
    // Send secure message
    bool send_result = context.send_secure(1, original_message, &secure_msg);
    EXPECT_TRUE(send_result) << "Secure send should succeed";
    
    // Receive secure message
    bool receive_result = context.receive_secure(&secure_msg, received_message);
    EXPECT_TRUE(receive_result) << "Secure receive should succeed";
    
    EXPECT_EQ(original_message, received_message) << "Received message should match original";
}

TEST_F(TransportSecurityTest, TransportSecurityContext_KeyRotation) {
    // SCENARIO: Test key rotation
    TransportSecurityContext context;
    ASSERT_TRUE(context.initialize_session(3600));
    
    // Note: session_key is private, so we test rotation through behavior
    bool result = context.rotate_key();
    
    EXPECT_TRUE(result) << "Key rotation should succeed";
    EXPECT_TRUE(context.is_valid()) << "Context should remain valid after rotation";
}

// =============================================================================
// 8. ACTUAL FUNCTION TESTS - Call implementation functions for coverage
// =============================================================================

TEST_F(TransportSecurityTest, ActualFunction_GenerateRandomBytes) {
    // SCENARIO: Call generate_random_bytes() function directly
    unsigned char buffer[64];
    
    bool result = generate_random_bytes(buffer, 64);
    EXPECT_TRUE(result);
    EXPECT_TRUE(hasNonZeroData(buffer, 64));
}

TEST_F(TransportSecurityTest, ActualFunction_GenerateSessionKey) {
    // SCENARIO: Call generate_session_key() function directly
    SessionKey key;
    
    bool result = generate_session_key(&key, 1800);
    EXPECT_TRUE(result);
    EXPECT_NE(key.session_id, 0);
    EXPECT_TRUE(hasNonZeroData(key.encryption_key, SESSION_KEY_SIZE));
}

TEST_F(TransportSecurityTest, ActualFunction_IsSessionKeyValid) {
    // SCENARIO: Call is_session_key_valid() function directly
    SessionKey key;
    ASSERT_TRUE(generate_session_key(&key, 3600));
    
    bool result = is_session_key_valid(&key);
    EXPECT_TRUE(result);
    
    // Test with expired key
    key.expires_at = time(NULL) - 1;
    bool expired_result = is_session_key_valid(&key);
    EXPECT_FALSE(expired_result);
}

TEST_F(TransportSecurityTest, ActualFunction_RotateSessionKey) {
    // SCENARIO: Call rotate_session_key() function directly
    SessionKey old_key, new_key;
    ASSERT_TRUE(generate_session_key(&old_key, 3600));
    
    bool result = rotate_session_key(&old_key, &new_key);
    EXPECT_TRUE(result);
    EXPECT_NE(old_key.session_id, new_key.session_id);
}

TEST_F(TransportSecurityTest, ActualFunction_ComputeHmacSha256) {
    // SCENARIO: Call compute_hmac_sha256() function directly
    unsigned char key[32], hmac[32];
    const char* message = "test message for HMAC";
    
    ASSERT_TRUE(generate_random_bytes(key, 32));
    
    bool result = compute_hmac_sha256(key, 32,
                                     (const unsigned char*)message, strlen(message),
                                     hmac);
    EXPECT_TRUE(result);
    EXPECT_TRUE(hasNonZeroData(hmac, 32));
}

TEST_F(TransportSecurityTest, ActualFunction_VerifyHmac) {
    // SCENARIO: Call verify_hmac() function directly
    unsigned char hmac1[32], hmac2[32];
    
    memset(hmac1, 0x55, 32);
    memset(hmac2, 0x55, 32);
    
    bool result = verify_hmac(hmac1, hmac2);
    EXPECT_TRUE(result);
    
    hmac2[0] = 0x56; // Change one byte
    bool different_result = verify_hmac(hmac1, hmac2);
    EXPECT_FALSE(different_result);
}

TEST_F(TransportSecurityTest, ActualFunction_CallAllFunctionsForCoverage) {
    // SCENARIO: Call all transport security functions to ensure coverage
    
    // Test 1: Random bytes generation
    unsigned char random_buffer[128];
    EXPECT_TRUE(generate_random_bytes(random_buffer, 128));
    
    // Test 2: Session key operations
    SessionKey key1, key2;
    EXPECT_TRUE(generate_session_key(&key1, 3600));
    EXPECT_TRUE(is_session_key_valid(&key1));
    EXPECT_TRUE(rotate_session_key(&key1, &key2));
    EXPECT_TRUE(is_session_key_valid(&key2));
    
    // Test 3: HMAC operations
    unsigned char hmac_key[32], hmac[32];
    const char* test_message = "comprehensive test message";
    
    EXPECT_TRUE(generate_random_bytes(hmac_key, 32));
    EXPECT_TRUE(compute_hmac_sha256(hmac_key, 32,
                                   (const unsigned char*)test_message, strlen(test_message),
                                   hmac));
    
    // Verify HMAC with itself
    EXPECT_TRUE(verify_hmac(hmac, hmac));
    
    // Test 4: Transport security context
    TransportSecurityContext context;
    EXPECT_TRUE(context.initialize_session(1800));
    EXPECT_TRUE(context.is_valid());
    
    // Test secure messaging
    SecureMessage msg;
    std::string data = "test secure message", received;
    EXPECT_TRUE(context.send_secure(1, data, &msg));
    EXPECT_TRUE(context.receive_secure(&msg, received));
    EXPECT_EQ(data, received);
    
    // Test key rotation
    EXPECT_TRUE(context.rotate_key());
    EXPECT_TRUE(context.is_valid());
    
    // Test password-based initialization
    TransportSecurityContext context2;
    EXPECT_TRUE(context2.initialize_from_password("testpass", "testsalt"));
    EXPECT_TRUE(context2.is_valid());
}