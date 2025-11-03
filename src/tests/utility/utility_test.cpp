/**
 * @file utility_test.cpp
 * @brief Unit tests for utility functions including secure memory and cryptography
 */

#include "gtest/gtest.h"
#include "../../utility/header/secureMemory.h"
#include "../../utility/header/crypto.h"
#include <cstring>
#include <cstdint>

/**
 * @brief Test fixture for secure memory tests
 */
class SecureMemoryTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Any setup needed for tests
    }
    
    void TearDown() override {
        // Any cleanup needed after tests
    }
};

/**
 * @brief Test fixture for cryptography tests
 */
class CryptoTest : public ::testing::Test {
protected:
    void SetUp() override {
        crypto_init();
    }
    
    void TearDown() override {
        crypto_cleanup();
    }
};

// ==================== Secure Memory Tests ====================

/**
 * @brief Test secure_memzero function
 */
TEST_F(SecureMemoryTest, SecureMemzeroTest) {
    char buffer[100];
    memset(buffer, 'A', sizeof(buffer));
    
    // Verify buffer is filled with 'A'
    for (size_t i = 0; i < sizeof(buffer); ++i) {
        EXPECT_EQ(buffer[i], 'A');
    }
    
    // Securely zero the buffer
    EXPECT_TRUE(secure_memzero(buffer, sizeof(buffer)));
    
    // Verify buffer is zeroed
    for (size_t i = 0; i < sizeof(buffer); ++i) {
        EXPECT_EQ(buffer[i], 0);
    }
}

/**
 * @brief Test secure_memzero with null pointer
 */
TEST_F(SecureMemoryTest, SecureMemzeroNullPointerTest) {
    EXPECT_FALSE(secure_memzero(nullptr, 100));
    EXPECT_FALSE(secure_memzero((void*)0x123, 0));
}

/**
 * @brief Test secure_malloc and secure_free
 */
TEST_F(SecureMemoryTest, SecureMallocFreeTest) {
    size_t size = 256;
    void* ptr = secure_malloc(size);
    
    ASSERT_NE(ptr, nullptr);
    
    // Verify memory is zeroed
    uint8_t* bytes = static_cast<uint8_t*>(ptr);
    for (size_t i = 0; i < size; ++i) {
        EXPECT_EQ(bytes[i], 0);
    }
    
    // Write some data
    memset(ptr, 0xAB, size);
    
    // Securely free
    secure_free(ptr, size);
}

/**
 * @brief Test secure_malloc with zero size
 */
TEST_F(SecureMemoryTest, SecureMallocZeroSizeTest) {
    void* ptr = secure_malloc(0);
    EXPECT_EQ(ptr, nullptr);
}

/**
 * @brief Test secure_memcpy_and_zero
 */
TEST_F(SecureMemoryTest, SecureMemcpyAndZeroTest) {
    char source[50];
    char dest[50];
    
    strcpy(source, "Secret data to copy and zero");
    memset(dest, 0, sizeof(dest));
    
    EXPECT_TRUE(secure_memcpy_and_zero(dest, source, strlen("Secret data to copy and zero")));
    
    // Verify data was copied
    EXPECT_STREQ(dest, "Secret data to copy and zero");
    
    // Verify source was zeroed
    for (size_t i = 0; i < strlen("Secret data to copy and zero"); ++i) {
        EXPECT_EQ(source[i], 0);
    }
}

/**
 * @brief Test secure_memcmp with equal data
 */
TEST_F(SecureMemoryTest, SecureMemcmpEqualTest) {
    const char data1[] = "identical data";
    const char data2[] = "identical data";
    
    EXPECT_EQ(secure_memcmp(data1, data2, strlen(data1)), 0);
}

/**
 * @brief Test secure_memcmp with different data
 */
TEST_F(SecureMemoryTest, SecureMemcmpDifferentTest) {
    const char data1[] = "different data";
    const char data2[] = "other data here";
    
    EXPECT_NE(secure_memcmp(data1, data2, strlen(data1)), 0);
}

/**
 * @brief Test secure_random_bytes
 */
TEST_F(SecureMemoryTest, SecureRandomBytesTest) {
    uint8_t buffer1[32];
    uint8_t buffer2[32];
    
    memset(buffer1, 0, sizeof(buffer1));
    memset(buffer2, 0, sizeof(buffer2));
    
    EXPECT_TRUE(secure_random_bytes(buffer1, sizeof(buffer1)));
    EXPECT_TRUE(secure_random_bytes(buffer2, sizeof(buffer2)));
    
    // Verify buffers are different (very high probability)
    bool different = false;
    for (size_t i = 0; i < sizeof(buffer1); ++i) {
        if (buffer1[i] != buffer2[i]) {
            different = true;
            break;
        }
    }
    EXPECT_TRUE(different);
}

/**
 * @brief Test SecureString creation and basic operations
 */
TEST_F(SecureMemoryTest, SecureStringBasicTest) {
    SecureString* str = secure_string_create(64);
    ASSERT_NE(str, nullptr);
    
    const char* test_content = "This is secret content";
    EXPECT_TRUE(secure_string_set(str, test_content));
    
    const char* retrieved = secure_string_get(str);
    ASSERT_NE(retrieved, nullptr);
    EXPECT_STREQ(retrieved, test_content);
    
    secure_string_destroy(str);
}

/**
 * @brief Test SecureString with larger content
 */
TEST_F(SecureMemoryTest, SecureStringResizeTest) {
    SecureString* str = secure_string_create(10); // Small initial capacity
    ASSERT_NE(str, nullptr);
    
    const char* large_content = "This is a much larger content that exceeds initial capacity";
    EXPECT_TRUE(secure_string_set(str, large_content));
    
    const char* retrieved = secure_string_get(str);
    ASSERT_NE(retrieved, nullptr);
    EXPECT_STREQ(retrieved, large_content);
    
    secure_string_destroy(str);
}

/**
 * @brief Test SecureBuffer creation and operations
 */
TEST_F(SecureMemoryTest, SecureBufferBasicTest) {
    size_t buffer_size = 256;
    SecureBuffer* buffer = secure_buffer_create(buffer_size, false);
    ASSERT_NE(buffer, nullptr);
    
    const char test_data[] = "Test data for secure buffer";
    size_t data_size = strlen(test_data);
    
    // Write data
    EXPECT_TRUE(secure_buffer_write(buffer, test_data, data_size, 0));
    
    // Read data back
    char read_buffer[100];
    EXPECT_TRUE(secure_buffer_read(buffer, read_buffer, data_size, 0));
    read_buffer[data_size] = '\0';
    
    EXPECT_STREQ(read_buffer, test_data);
    
    secure_buffer_destroy(buffer);
}

/**
 * @brief Test SecureBuffer boundary checks
 */
TEST_F(SecureMemoryTest, SecureBufferBoundaryTest) {
    SecureBuffer* buffer = secure_buffer_create(10, false);
    ASSERT_NE(buffer, nullptr);
    
    char data[20];
    memset(data, 'A', sizeof(data));
    
    // Should fail - trying to write beyond buffer
    EXPECT_FALSE(secure_buffer_write(buffer, data, sizeof(data), 0));
    
    // Should fail - trying to read beyond buffer
    EXPECT_FALSE(secure_buffer_read(buffer, data, sizeof(data), 0));
    
    secure_buffer_destroy(buffer);
}

// ==================== Cryptography Tests ====================

/**
 * @brief Test AES context creation and destruction
 */
TEST_F(CryptoTest, AESContextTest) {
    AESContext* ctx = aes_context_create(AES_256_KEY_SIZE);
    ASSERT_NE(ctx, nullptr);
    
    aes_context_destroy(ctx);
}

/**
 * @brief Test AES context with invalid key size
 */
TEST_F(CryptoTest, AESContextInvalidKeySizeTest) {
    AESContext* ctx = aes_context_create(15); // Invalid key size
    EXPECT_EQ(ctx, nullptr);
}

/**
 * @brief Test AES encryption and decryption
 */
TEST_F(CryptoTest, AESEncryptDecryptTest) {
    AESContext* ctx = aes_context_create(AES_256_KEY_SIZE);
    ASSERT_NE(ctx, nullptr);
    
    const char plaintext[] = "This is secret data to encrypt";
    size_t plaintext_len = strlen(plaintext);
    
    uint8_t ciphertext[100];
    uint8_t decrypted[100];
    
    // Encrypt
    size_t encrypted_len = aes_encrypt_cbc(ctx, 
                                          reinterpret_cast<const uint8_t*>(plaintext), 
                                          plaintext_len, 
                                          ciphertext, 
                                          sizeof(ciphertext));
    EXPECT_GT(encrypted_len, 0);
    
    // Decrypt
    size_t decrypted_len = aes_decrypt_cbc(ctx, 
                                          ciphertext, 
                                          encrypted_len, 
                                          decrypted, 
                                          sizeof(decrypted));
    EXPECT_EQ(decrypted_len, plaintext_len);
    
    // Verify decrypted data matches original
    EXPECT_EQ(memcmp(plaintext, decrypted, plaintext_len), 0);
    
    aes_context_destroy(ctx);
}

/**
 * @brief Test AES string encryption and decryption
 */
TEST_F(CryptoTest, AESStringEncryptDecryptTest) {
    AESContext* ctx = aes_context_create(AES_256_KEY_SIZE);
    ASSERT_NE(ctx, nullptr);
    
    const char plaintext[] = "Secret message";
    char encrypted_b64[256];
    char decrypted[100];
    
    // Encrypt string
    EXPECT_TRUE(aes_encrypt_string(ctx, plaintext, encrypted_b64, sizeof(encrypted_b64)));
    
    // Decrypt string
    EXPECT_TRUE(aes_decrypt_string(ctx, encrypted_b64, decrypted, sizeof(decrypted)));
    
    // Now it should match exactly
    EXPECT_STREQ(plaintext, decrypted);
    
    aes_context_destroy(ctx);
}

/**
 * @brief Test hash computation
 */
TEST_F(CryptoTest, HashTest) {
    const char data[] = "Data to hash";
    uint8_t hash1[SHA256_HASH_SIZE];
    uint8_t hash2[SHA256_HASH_SIZE];
    
    // Compute hash twice
    EXPECT_TRUE(sha256_hash(reinterpret_cast<const uint8_t*>(data), strlen(data), hash1));
    EXPECT_TRUE(sha256_hash(reinterpret_cast<const uint8_t*>(data), strlen(data), hash2));
    
    // Hashes should be identical
    EXPECT_EQ(memcmp(hash1, hash2, SHA256_HASH_SIZE), 0);
}

/**
 * @brief Test hash of different data produces different results
 */
TEST_F(CryptoTest, HashDifferentDataTest) {
    const char data1[] = "First data";
    const char data2[] = "Second data";
    uint8_t hash1[SHA256_HASH_SIZE];
    uint8_t hash2[SHA256_HASH_SIZE];
    
    EXPECT_TRUE(sha256_hash(reinterpret_cast<const uint8_t*>(data1), strlen(data1), hash1));
    EXPECT_TRUE(sha256_hash(reinterpret_cast<const uint8_t*>(data2), strlen(data2), hash2));
    
    // Hashes should be different
    EXPECT_NE(memcmp(hash1, hash2, SHA256_HASH_SIZE), 0);
}

/**
 * @brief Test string hashing
 */
TEST_F(CryptoTest, HashStringTest) {
    const char str[] = "String to hash";
    uint8_t hash[SHA256_HASH_SIZE];
    
    EXPECT_TRUE(sha256_hash_string(str, hash));
    
    // Verify hash is not all zeros
    bool all_zeros = true;
    for (int i = 0; i < SHA256_HASH_SIZE; ++i) {
        if (hash[i] != 0) {
            all_zeros = false;
            break;
        }
    }
    EXPECT_FALSE(all_zeros);
}

/**
 * @brief Test key derivation
 */
TEST_F(CryptoTest, KeyDerivationTest) {
    const char password[] = "user_password";
    uint8_t salt[16];
    uint8_t key1[32];
    uint8_t key2[32];
    
    // Generate salt
    EXPECT_TRUE(generate_salt(salt, sizeof(salt)));
    
    // Derive key twice with same password and salt
    EXPECT_TRUE(pbkdf2_derive_key(password, strlen(password), 
                                 salt, sizeof(salt), 
                                 1000, sizeof(key1), key1));
    
    EXPECT_TRUE(pbkdf2_derive_key(password, strlen(password), 
                                 salt, sizeof(salt), 
                                 1000, sizeof(key2), key2));
    
    // Keys should be identical
    EXPECT_EQ(memcmp(key1, key2, sizeof(key1)), 0);
}

/**
 * @brief Test base64 encoding and decoding
 */
TEST_F(CryptoTest, Base64Test) {
    const uint8_t data[] = {0x01, 0x23, 0x45, 0x67, 0x89, 0xAB, 0xCD, 0xEF};
    char encoded[32];
    uint8_t decoded[16];
    size_t decoded_len;
    
    // Encode
    EXPECT_TRUE(base64_encode(data, sizeof(data), encoded, sizeof(encoded)));
    
    // Decode
    EXPECT_TRUE(base64_decode(encoded, decoded, sizeof(decoded), &decoded_len));
    
    // Verify length
    EXPECT_EQ(decoded_len, sizeof(data));
    
    // Verify content
    EXPECT_EQ(memcmp(data, decoded, sizeof(data)), 0);
}

/**
 * @brief Test hex encoding and decoding
 */
TEST_F(CryptoTest, HexTest) {
    const uint8_t data[] = {0x01, 0x23, 0x45, 0x67, 0x89, 0xAB, 0xCD, 0xEF};
    char hex_str[32];
    uint8_t decoded[16];
    size_t decoded_len;
    
    // Encode to hex
    EXPECT_TRUE(binary_to_hex(data, sizeof(data), hex_str, sizeof(hex_str)));
    
    // Expected hex string
    EXPECT_STREQ(hex_str, "0123456789abcdef");
    
    // Decode from hex
    EXPECT_TRUE(hex_to_binary(hex_str, decoded, sizeof(decoded), &decoded_len));
    
    // Verify
    EXPECT_EQ(decoded_len, sizeof(data));
    EXPECT_EQ(memcmp(data, decoded, sizeof(data)), 0);
}
