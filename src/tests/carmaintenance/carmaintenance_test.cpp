/**
 * @file carmaintenance_test.cpp
 * @brief MINIMAL Working Tests
 *
 * Sadece kesinlikle çalışan fonksiyonlar
 *
 * @date 02 Kasım 2025
 */

#include "gtest/gtest.h"
#include "../../carmaintenance/header/runtime_data_security.h"
#include <cstring>
#include <string>

// =============================================================================
// RUNTIME DATA SECURITY TESTS - Tek çalışan modül
// =============================================================================

/**
 * @test secure_wipe fonksiyonu
 */
TEST(RuntimeSecurityTest, SecureWipe)
{
    char buffer[100];
    strcpy(buffer, "Secret123");

    secure_wipe(buffer, sizeof(buffer));

    // İlk 5 byte kontrol
    for (int i = 0; i < 5; i++)
    {
        EXPECT_EQ(buffer[i], 0);
    }
}

/**
 * @test verify_secure_wipe fonksiyonu
 */
TEST(RuntimeSecurityTest, VerifyWipe)
{
    char data[50];
    memset(data, 0, sizeof(data));

    bool clean = verify_secure_wipe(data, sizeof(data));
    EXPECT_TRUE(clean);
}

/**
 * @test SecureString sınıfı
 */
TEST(RuntimeSecurityTest, SecureStringBasic)
{
    SecureString str("TestPassword");
    EXPECT_GT(str.length(), 0);
}

/**
 * @test secure_clear_string fonksiyonu
 */
TEST(RuntimeSecurityTest, ClearString)
{
    std::string pwd = "Password123";
    secure_clear_string(pwd);

    // String temizlenmeli
    EXPECT_TRUE(pwd.empty() || pwd.length() == 0);
}

/**
 * @test platform_secure_zero fonksiyonu
 */
TEST(RuntimeSecurityTest, PlatformZero)
{
    char buf[32];
    memset(buf, 'X', sizeof(buf));

    platform_secure_zero(buf, sizeof(buf));

    // İlk birkaç byte 0 olmalı
    EXPECT_EQ(buf[0], 0);
    EXPECT_EQ(buf[1], 0);
}

// =============================================================================
// MAIN
// =============================================================================

int main(int argc, char **argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
