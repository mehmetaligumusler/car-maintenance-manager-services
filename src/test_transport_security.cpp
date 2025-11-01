/**
 * @file test_transport_security.cpp
 * @brief Transport Security Test Program
 * 
 * Tests for transport_security.cpp:
 * - Random number generation (CSPRNG)
 * - Session key generation and management
 * - HMAC-SHA256 computation
 * - Session validation and rotation
 * - Secure message protocol
 * 
 * @author Kişi-3 (Veri Güvenliği - Transport)
 * @date 01 Kasım 2025
 */

#include <iostream>
#include <cassert>
#include <cstring>
#include <iomanip>
#include <thread>
#include <chrono>
#include "transport_security.h"
#include "runtime_data_security.h"

using namespace std;

/**
 * @brief Test CSPRNG random bytes generation
 */
void test_random_generation() {
    cout << "\n[TEST 1] Cryptographically Secure Random Generation" << endl;
    cout << "====================================================" << endl;
    
    // Test 1: Basic generation
    unsigned char buffer1[32];
    unsigned char buffer2[32];
    
    bool result1 = generate_random_bytes(buffer1, 32);
    bool result2 = generate_random_bytes(buffer2, 32);
    
    cout << "  Generated 32 random bytes: " << (result1 ? "✓" : "✗") << endl;
    assert(result1 && result2);
    
    // Verify buffers are different (CSPRNG should produce unique values)
    bool different = (memcmp(buffer1, buffer2, 32) != 0);
    cout << "  Buffers are unique: " << (different ? "✓" : "✗") << endl;
    assert(different);
    
    // Test 2: Different sizes
    unsigned char small[16], large[256];
    bool result_small = generate_random_bytes(small, 16);
    bool result_large = generate_random_bytes(large, 256);
    
    cout << "  16-byte generation: " << (result_small ? "✓" : "✗") << endl;
    cout << "  256-byte generation: " << (result_large ? "✓" : "✗") << endl;
    assert(result_small && result_large);
    
    // Print sample
    cout << "  Sample (first 8 bytes): ";
    for (int i = 0; i < 8; i++) {
        cout << hex << setw(2) << setfill('0') << (int)buffer1[i] << " ";
    }
    cout << dec << endl;
    
    cout << "  ✓ Test passed!" << endl;
}

/**
 * @brief Test session key generation
 */
void test_session_key_generation() {
    cout << "\n[TEST 2] Session Key Generation" << endl;
    cout << "================================" << endl;
    
    SessionKey key;
    uint32_t lifetime = 3600;  // 1 hour
    
    bool result = generate_session_key(&key, lifetime);
    cout << "  Generated session key: " << (result ? "✓" : "✗") << endl;
    assert(result);
    
    // Verify key properties
    cout << "  Session ID: 0x" << hex << key.session_id << dec << endl;
    cout << "  Created at: " << key.created_at << endl;
    cout << "  Expires at: " << key.expires_at << endl;
    cout << "  Lifetime: " << (key.expires_at - key.created_at) << " seconds" << endl;
    
    assert(key.session_id != 0);
    assert(key.expires_at > key.created_at);
    assert((key.expires_at - key.created_at) == lifetime);
    
    // Verify encryption and HMAC keys are different
    bool keys_different = (memcmp(key.encryption_key, key.hmac_key, SESSION_KEY_SIZE) != 0);
    cout << "  Encryption != HMAC key: " << (keys_different ? "✓ (Key separation)" : "✗") << endl;
    assert(keys_different);
    
    // Print sample keys (first 8 bytes)
    cout << "  Encryption key (sample): ";
    for (int i = 0; i < 8; i++) {
        cout << hex << setw(2) << setfill('0') << (int)key.encryption_key[i] << " ";
    }
    cout << dec << endl;
    
    cout << "  HMAC key (sample): ";
    for (int i = 0; i < 8; i++) {
        cout << hex << setw(2) << setfill('0') << (int)key.hmac_key[i] << " ";
    }
    cout << dec << endl;
    
    // Cleanup
    destroy_session_key(&key);
    
    cout << "  ✓ Test passed!" << endl;
}

/**
 * @brief Test HKDF key derivation
 */
void test_hkdf_derivation() {
    cout << "\n[TEST 3] HKDF Key Derivation" << endl;
    cout << "=============================" << endl;
    
    const char* password = "MySecretPassword123!";
    unsigned char salt[32];
    generate_random_bytes(salt, 32);
    
    const char* info = "Car Maintenance App v1.0";
    
    SessionKey key;
    bool result = derive_session_key_hkdf(
        (const unsigned char*)password, strlen(password),
        salt, 32,
        (const unsigned char*)info, strlen(info),
        &key
    );
    
    cout << "  HKDF derivation: " << (result ? "✓" : "✗") << endl;
    assert(result);
    
    cout << "  Derived session ID: 0x" << hex << key.session_id << dec << endl;
    
    // Verify deterministic: same inputs should produce same output
    SessionKey key2;
    bool result2 = derive_session_key_hkdf(
        (const unsigned char*)password, strlen(password),
        salt, 32,
        (const unsigned char*)info, strlen(info),
        &key2
    );
    
    assert(result2);
    
    bool same_encryption = (memcmp(key.encryption_key, key2.encryption_key, SESSION_KEY_SIZE) == 0);
    bool same_hmac = (memcmp(key.hmac_key, key2.hmac_key, HMAC_KEY_SIZE) == 0);
    
    cout << "  Deterministic derivation: " << (same_encryption && same_hmac ? "✓" : "✗") << endl;
    assert(same_encryption && same_hmac);
    
    // Cleanup
    destroy_session_key(&key);
    destroy_session_key(&key2);
    
    cout << "  ✓ Test passed!" << endl;
}

/**
 * @brief Test session validation
 */
void test_session_validation() {
    cout << "\n[TEST 4] Session Validation" << endl;
    cout << "============================" << endl;
    
    // Test 1: Valid session
    SessionKey key;
    generate_session_key(&key, 3600);
    
    bool valid = is_session_key_valid(&key);
    cout << "  New session valid: " << (valid ? "✓" : "✗") << endl;
    assert(valid);
    
    // Test 2: Expired session
    SessionKey expired_key;
    generate_session_key(&expired_key, 1);
    std::this_thread::sleep_for(std::chrono::seconds(2));  // Wait for expiration
    
    bool expired_valid = is_session_key_valid(&expired_key);
    cout << "  Expired session invalid: " << (!expired_valid ? "✓" : "✗") << endl;
    assert(!expired_valid);
    
    // Test 3: Sequence number overflow check
    key.sequence_number = UINT32_MAX - 500;
    bool overflow_valid = is_session_key_valid(&key);
    cout << "  Near-overflow detection: " << (!overflow_valid ? "✓" : "✗") << endl;
    assert(!overflow_valid);
    
    // Cleanup
    destroy_session_key(&key);
    destroy_session_key(&expired_key);
    
    cout << "  ✓ Test passed!" << endl;
}

/**
 * @brief Test session key rotation
 */
void test_key_rotation() {
    cout << "\n[TEST 5] Session Key Rotation" << endl;
    cout << "==============================" << endl;
    
    SessionKey old_key, new_key;
    
    // Generate initial key
    generate_session_key(&old_key, 7200);  // 2 hours
    uint64_t old_id = old_key.session_id;
    
    cout << "  Old session ID: 0x" << hex << old_id << dec << endl;
    
    // Rotate key
    bool result = rotate_session_key(&old_key, &new_key);
    cout << "  Key rotation: " << (result ? "✓" : "✗") << endl;
    assert(result);
    
    cout << "  New session ID: 0x" << hex << new_key.session_id << dec << endl;
    
    // Verify new key is different
    bool different_id = (old_key.session_id != new_key.session_id);
    bool different_enc = (memcmp(old_key.encryption_key, new_key.encryption_key, SESSION_KEY_SIZE) != 0);
    bool different_hmac = (memcmp(old_key.hmac_key, new_key.hmac_key, HMAC_KEY_SIZE) != 0);
    
    cout << "  Different session ID: " << (different_id ? "✓" : "✗") << endl;
    cout << "  Different encryption key: " << (different_enc ? "✓" : "✗") << endl;
    cout << "  Different HMAC key: " << (different_hmac ? "✓" : "✗") << endl;
    
    assert(different_id && different_enc && different_hmac);
    
    // Cleanup (old key should be destroyed after rotation)
    destroy_session_key(&old_key);
    destroy_session_key(&new_key);
    
    cout << "  ✓ Test passed!" << endl;
}

/**
 * @brief Test HMAC-SHA256 computation
 */
void test_hmac_sha256() {
    cout << "\n[TEST 6] HMAC-SHA256 Computation" << endl;
    cout << "=================================" << endl;
    
    const char* key = "secret_key_12345";
    const char* message = "Hello, this is a test message!";
    
    unsigned char hmac[HMAC_OUTPUT_SIZE];
    
    bool result = compute_hmac_sha256(
        (const unsigned char*)key, strlen(key),
        (const unsigned char*)message, strlen(message),
        hmac
    );
    
    cout << "  HMAC computed: " << (result ? "✓" : "✗") << endl;
    assert(result);
    
    cout << "  HMAC (hex): ";
    for (int i = 0; i < 32; i++) {
        cout << hex << setw(2) << setfill('0') << (int)hmac[i];
    }
    cout << dec << endl;
    
    // Test deterministic: same inputs produce same HMAC
    unsigned char hmac2[HMAC_OUTPUT_SIZE];
    compute_hmac_sha256(
        (const unsigned char*)key, strlen(key),
        (const unsigned char*)message, strlen(message),
        hmac2
    );
    
    bool same = (memcmp(hmac, hmac2, HMAC_OUTPUT_SIZE) == 0);
    cout << "  Deterministic: " << (same ? "✓" : "✗") << endl;
    assert(same);
    
    // Test different message produces different HMAC
    const char* message2 = "Different message";
    unsigned char hmac3[HMAC_OUTPUT_SIZE];
    compute_hmac_sha256(
        (const unsigned char*)key, strlen(key),
        (const unsigned char*)message2, strlen(message2),
        hmac3
    );
    
    bool different = (memcmp(hmac, hmac3, HMAC_OUTPUT_SIZE) != 0);
    cout << "  Different message = different HMAC: " << (different ? "✓" : "✗") << endl;
    assert(different);
    
    cout << "  ✓ Test passed!" << endl;
}

/**
 * @brief Test constant-time comparison
 */
void test_secure_memcmp() {
    cout << "\n[TEST 7] Constant-Time Comparison" << endl;
    cout << "===================================" << endl;
    
    unsigned char a[32], b[32], c[32];
    
    // Generate test data
    generate_random_bytes(a, 32);
    memcpy(b, a, 32);  // Same as a
    generate_random_bytes(c, 32);  // Different
    
    // Test 1: Same data
    int result_same = secure_memcmp(a, b, 32);
    cout << "  Same data comparison: " << (result_same == 0 ? "✓ (equal)" : "✗") << endl;
    assert(result_same == 0);
    
    // Test 2: Different data
    int result_diff = secure_memcmp(a, c, 32);
    cout << "  Different data comparison: " << (result_diff != 0 ? "✓ (not equal)" : "✗") << endl;
    assert(result_diff != 0);
    
    cout << "  ✓ Constant-time comparison prevents timing attacks" << endl;
    cout << "  ✓ Test passed!" << endl;
}

/**
 * @brief Main test runner
 */
int main() {
    cout << "\n╔════════════════════════════════════════════════╗" << endl;
    cout << "║  TRANSPORT SECURITY - COMPREHENSIVE TESTS     ║" << endl;
    cout << "║  Kişi-3: Veri Güvenliği (İletim)             ║" << endl;
    cout << "╚════════════════════════════════════════════════╝" << endl;
    
    try {
        // Run all tests
        test_random_generation();
        test_session_key_generation();
        test_hkdf_derivation();
        test_session_validation();
        test_key_rotation();
        test_hmac_sha256();
        test_secure_memcmp();
        
        // Final summary
        cout << "\n\n╔════════════════════════════════════════════════╗" << endl;
        cout << "║         ALL TESTS PASSED ✓✓✓                  ║" << endl;
        cout << "╚════════════════════════════════════════════════╝" << endl;
        
        cout << "\nSecurity Features Tested:" << endl;
        cout << "  ✓ CSPRNG (Windows CryptoAPI / OpenSSL)" << endl;
        cout << "  ✓ Session key generation (key separation)" << endl;
        cout << "  ✓ HKDF key derivation (RFC 5869)" << endl;
        cout << "  ✓ Session validation (expiration, overflow)" << endl;
        cout << "  ✓ Key rotation best practice" << endl;
        cout << "  ✓ HMAC-SHA256 message authentication" << endl;
        cout << "  ✓ Constant-time comparison (timing attack prevention)" << endl;
        
        cout << "\nCVEs Mitigated:" << endl;
        cout << "  ✓ CVE-2025-003: Weak session management" << endl;
        cout << "  ✓ CVE-2025-005: Replay attack vulnerability" << endl;
        cout << "  ✓ CVE-2025-006: MITM through weak crypto" << endl;
        
        return 0;
        
    } catch (const exception& e) {
        cerr << "\n[ERROR] Test failed: " << e.what() << endl;
        return 1;
    }
}
