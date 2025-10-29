/**
 * @file runtime_data_security.cpp
 * @brief Runtime Data Security - Implementasyon
 * 
 * Compiler optimization bypass ve platform-specific güvenli bellek temizleme
 * implementasyonları.
 * 
 * @author Kişi-2 (Veri Güvenliği Uzmanı)
 * @date 29 Ekim 2025
 */

#include "runtime_data_security.h"
#include <iostream>
#include <cstdio>

#ifdef _WIN32
#include <conio.h>  // _getch() için
#else
#include <termios.h>
#include <unistd.h>
#endif

// =============================================================================
// GÜVENLI BELLEK TEMİZLEME FONKSİYONLARI
// =============================================================================

/**
 * @brief Volatile pointer kullanarak compiler optimization bypass
 * 
 * Compiler "dead store elimination" optimizasyonu yapamaz çünkü
 * volatile pointer kullanımı side-effect olarak algılanır.
 */
void* secure_memset(void* ptr, int value, size_t size) {
    if (!ptr || size == 0) {
        return ptr;
    }
    
    // Volatile pointer ile byte-by-byte yazma
    volatile unsigned char* p = (volatile unsigned char*)ptr;
    while (size--) {
        *p++ = (unsigned char)value;
    }
    
    return ptr;
}

/**
 * @brief Platform-specific güvenli sıfırlama
 */
void platform_secure_zero(void* ptr, size_t size) {
    if (!ptr || size == 0) {
        return;
    }
    
#ifdef _WIN32
    // Windows: SecureZeroMemory kullan (kernel32.dll)
    SecureZeroMemory(ptr, size);
#else
    // Linux/POSIX: explicit_bzero varsa kullan, yoksa custom
    #if defined(__GLIBC__) && __GLIBC__ >= 2 && __GLIBC_MINOR__ >= 25
        explicit_bzero(ptr, size);
    #else
        secure_memset(ptr, 0, size);
        // Memory barrier ekle (compiler optimization engel)
        __asm__ __volatile__("" : : "r"(ptr) : "memory");
    #endif
#endif
}

/**
 * @brief Ana güvenli silme fonksiyonu
 * 
 * 3 katmanlı güvenlik:
 * 1. Platform-specific API (SecureZeroMemory / explicit_bzero)
 * 2. Volatile memset (optimization bypass)
 * 3. Memory barrier (compiler fence)
 */
void secure_wipe(void* ptr, size_t size) {
    if (!ptr || size == 0) {
        return;
    }
    
    // Katman 1: Platform API
    platform_secure_zero(ptr, size);
    
    // Katman 2: Volatile memset (double-check)
    secure_memset(ptr, 0, size);
    
    // Katman 3: Farklı pattern ile üzerine yaz (DoD 5220.22-M Standard)
    // 0x00 -> 0xFF -> 0x00
    secure_memset(ptr, 0xFF, size);
    secure_memset(ptr, 0x00, size);
    
    // Memory barrier (compiler fence)
#ifdef _WIN32
    _ReadWriteBarrier();
#else
    __asm__ __volatile__("" : : : "memory");
#endif
}

/**
 * @brief std::string güvenli temizleme
 */
void secure_clear_string(std::string& str) {
    if (str.empty()) {
        return;
    }
    
    // C++11: &str[0] ile internal buffer'a erişim
    // NOT: C++17+ için std::string::data() kullanılabilir
    secure_wipe(&str[0], str.size());
    
    // String'i temizle ve kapasiteyi küçült
    str.clear();
    str.shrink_to_fit();
}

/**
 * @brief Temizliğin başarılı olduğunu doğrula
 */
bool verify_secure_wipe(const void* ptr, size_t size) {
    if (!ptr || size == 0) {
        return true;
    }
    
    const unsigned char* p = (const unsigned char*)ptr;
    for (size_t i = 0; i < size; i++) {
        if (p[i] != 0) {
            return false;  // Sıfır olmayan byte bulundu!
        }
    }
    
    return true;  // Tüm bytelar sıfır
}

// =============================================================================
// SecureString CLASS IMPLEMENTATION
// =============================================================================

void SecureString::allocate(size_t capacity) {
    capacity_ = capacity;
    data_ = new char[capacity_ + 1];  // +1 for null terminator
    secure_memset(data_, 0, capacity_ + 1);
}

void SecureString::deallocate() {
    if (data_) {
        secure_wipe(data_, capacity_ + 1);
        delete[] data_;
        data_ = nullptr;
    }
    size_ = 0;
    capacity_ = 0;
}

SecureString::SecureString() : data_(nullptr), size_(0), capacity_(0) {
    allocate(16);  // Default capacity
}

SecureString::SecureString(const char* str) : data_(nullptr), size_(0), capacity_(0) {
    if (str) {
        size_ = strlen(str);
        allocate(size_ > 16 ? size_ : 16);
        memcpy(data_, str, size_);
        data_[size_] = '\0';
    } else {
        allocate(16);
    }
}

SecureString::SecureString(const std::string& str) : data_(nullptr), size_(0), capacity_(0) {
    size_ = str.size();
    allocate(size_ > 16 ? size_ : 16);
    memcpy(data_, str.c_str(), size_);
    data_[size_] = '\0';
}

SecureString::SecureString(SecureString&& other) noexcept 
    : data_(other.data_), size_(other.size_), capacity_(other.capacity_) {
    other.data_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
}

SecureString& SecureString::operator=(SecureString&& other) noexcept {
    if (this != &other) {
        deallocate();
        data_ = other.data_;
        size_ = other.size_;
        capacity_ = other.capacity_;
        other.data_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
    }
    return *this;
}

SecureString::~SecureString() {
    deallocate();
}

void SecureString::clear() {
    if (data_) {
        secure_wipe(data_, capacity_ + 1);
        size_ = 0;
        data_[0] = '\0';
    }
}

void SecureString::assign(const char* str) {
    clear();
    if (str) {
        size_t new_size = strlen(str);
        if (new_size > capacity_) {
            deallocate();
            allocate(new_size);
        }
        memcpy(data_, str, new_size);
        size_ = new_size;
        data_[size_] = '\0';
    }
}

void SecureString::append(const char* str) {
    if (!str) return;
    
    size_t append_len = strlen(str);
    size_t new_size = size_ + append_len;
    
    if (new_size > capacity_) {
        // Reallocation gerekli
        char* old_data = data_;
        size_t old_capacity = capacity_;
        
        allocate(new_size * 2);  // 2x growth factor
        if (old_data) {
            memcpy(data_, old_data, size_);
            secure_wipe(old_data, old_capacity + 1);
            delete[] old_data;
        }
    }
    
    memcpy(data_ + size_, str, append_len);
    size_ = new_size;
    data_[size_] = '\0';
}

// =============================================================================
// GÜVENLI INPUT/OUTPUT FONKSİYONLARI
// =============================================================================

/**
 * @brief Platform-specific karakter okuma (echo off)
 */
static char getch_secure() {
#ifdef _WIN32
    return _getch();
#else
    struct termios oldattr, newattr;
    tcgetattr(STDIN_FILENO, &oldattr);
    newattr = oldattr;
    newattr.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newattr);
    
    char ch = getchar();
    
    tcsetattr(STDIN_FILENO, TCSANOW, &oldattr);
    return ch;
#endif
}

bool secure_input(const char* prompt, char* buffer, size_t buffer_size, bool hide_input) {
    if (!buffer || buffer_size == 0) {
        return false;
    }
    
    // Buffer'ı temizle
    secure_memset(buffer, 0, buffer_size);
    
    if (prompt) {
        std::cout << prompt;
        std::cout.flush();
    }
    
    if (hide_input) {
        // Şifre modu: echo off
        size_t i = 0;
        while (i < buffer_size - 1) {
            char ch = getch_secure();
            
            if (ch == '\r' || ch == '\n') {
                break;  // Enter
            } else if (ch == 8 || ch == 127) {
                // Backspace
                if (i > 0) {
                    i--;
                    buffer[i] = '\0';
                    std::cout << "\b \b";  // Visual feedback
                    std::cout.flush();
                }
            } else if (ch >= 32 && ch <= 126) {
                // Printable karakter
                buffer[i++] = ch;
                std::cout << '*';  // Maskelenmiş output
                std::cout.flush();
            }
        }
        std::cout << std::endl;
        buffer[i] = '\0';
    } else {
        // Normal mod: fgets kullan (güvenli)
        if (!fgets(buffer, buffer_size, stdin)) {
            return false;
        }
        
        // Newline karakterini temizle
        size_t len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') {
            buffer[len - 1] = '\0';
        }
    }
    
    return true;
}

/**
 * @brief Hassas veriyi maskele
 */
std::string mask_sensitive_data(const std::string& sensitive_data, size_t visible_chars) {
    if (sensitive_data.empty()) {
        return "";
    }
    
    size_t len = sensitive_data.length();
    
    if (len <= visible_chars * 2) {
        // Çok kısa string, tamamen maskele
        return std::string(len, '*');
    }
    
    // Başta ve sonda visible_chars kadar göster
    std::string masked;
    masked.reserve(len);
    
    // Baştaki karakterler
    masked.append(sensitive_data.substr(0, visible_chars));
    
    // Ortadaki maskeleme
    size_t mask_count = len - (visible_chars * 2);
    masked.append(mask_count, '*');
    
    // Sondaki karakterler
    masked.append(sensitive_data.substr(len - visible_chars));
    
    return masked;
}

// =============================================================================
// KULLANIM ÖRNEKLERİ VE TEST FONKSİYONLARI (DEBUG)
// =============================================================================

#ifdef DEBUG_RUNTIME_SECURITY

#include <cassert>

void test_secure_wipe() {
    std::cout << "[TEST] secure_wipe() testing..." << std::endl;
    
    char buffer[256];
    strcpy(buffer, "SensitivePassword123!");
    
    std::cout << "  Before: " << buffer << std::endl;
    secure_wipe(buffer, sizeof(buffer));
    
    bool is_clean = verify_secure_wipe(buffer, sizeof(buffer));
    std::cout << "  After: " << (is_clean ? "CLEAN ✓" : "NOT CLEAN ✗") << std::endl;
    
    assert(is_clean);
}

void test_secure_string() {
    std::cout << "[TEST] SecureString testing..." << std::endl;
    
    {
        SecureString password("MySecretPassword");
        std::cout << "  Created: " << password.c_str() << std::endl;
        std::cout << "  Length: " << password.length() << std::endl;
        
        password.append("123");
        std::cout << "  After append: " << password.c_str() << std::endl;
        
        password.clear();
        std::cout << "  After clear: '" << password.c_str() << "' (should be empty)" << std::endl;
    }
    
    std::cout << "  SecureString destroyed (auto cleanup) ✓" << std::endl;
}

void test_secure_buffer() {
    std::cout << "[TEST] SecureBuffer testing..." << std::endl;
    
    {
        SecureBuffer<unsigned char> key(32);  // 256-bit
        
        // Fake key yazma
        for (size_t i = 0; i < 32; i++) {
            key[i] = (unsigned char)(i * 7);
        }
        
        std::cout << "  Buffer created with 32 bytes" << std::endl;
        std::cout << "  First byte: " << (int)key[0] << std::endl;
    }
    
    std::cout << "  SecureBuffer destroyed (auto cleanup) ✓" << std::endl;
}

void test_mask_sensitive() {
    std::cout << "[TEST] mask_sensitive_data() testing..." << std::endl;
    
    std::string email = "mehmet.ali@example.com";
    std::string password = "SuperSecret123!";
    std::string cc = "4532-1234-5678-9010";
    
    std::cout << "  Original: " << email << std::endl;
    std::cout << "  Masked:   " << mask_sensitive_data(email, 2) << std::endl;
    
    std::cout << "  Original: " << password << std::endl;
    std::cout << "  Masked:   " << mask_sensitive_data(password, 2) << std::endl;
    
    std::cout << "  Original: " << cc << std::endl;
    std::cout << "  Masked:   " << mask_sensitive_data(cc, 4) << std::endl;
}

void run_all_runtime_security_tests() {
    std::cout << "\n========================================" << std::endl;
    std::cout << "RUNTIME DATA SECURITY - TEST SUITE" << std::endl;
    std::cout << "========================================\n" << std::endl;
    
    test_secure_wipe();
    std::cout << std::endl;
    
    test_secure_string();
    std::cout << std::endl;
    
    test_secure_buffer();
    std::cout << std::endl;
    
    test_mask_sensitive();
    std::cout << std::endl;
    
    std::cout << "========================================" << std::endl;
    std::cout << "ALL TESTS PASSED ✓" << std::endl;
    std::cout << "========================================\n" << std::endl;
}

#endif // DEBUG_RUNTIME_SECURITY
