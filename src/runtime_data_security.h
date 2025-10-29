/**
 * @file runtime_data_security.h
 * @brief Runtime Data Security - Bellek İçi Hassas Veri Güvenliği
 * 
 * Bu modül, hassas verilerin (şifreler, kredi kartı bilgileri, kişisel veriler)
 * kullanım sonrası bellekten güvenli bir şekilde silinmesini sağlar.
 * 
 * Güvenlik Mekanizmaları:
 * - secure_wipe(): Belleği güvenli şekilde sıfırlar (compiler optimization bypass)
 * - secure_memset(): Volatile pointer kullanarak optimizasyonu engeller
 * - SecureString: RAII pattern ile otomatik bellek temizliği
 * - SecureBuffer: Genel amaçlı güvenli buffer yönetimi
 * 
 * CVE Referansları:
 * - CVE-2025-001: Plain text password storage (Risk: 9.5/10) - ÇÖZÜM
 * - CVE-2025-007: Information disclosure (Risk: 6.5/10) - ÖNLEYİCİ
 * - CVE-2025-008: Logging sensitive data (Risk: 6.0/10) - ÖNLEYİCİ
 * 
 * @author Kişi-2 (Veri Güvenliği Uzmanı)
 * @date 29 Ekim 2025
 * @version 1.0
 */

#ifndef RUNTIME_DATA_SECURITY_H
#define RUNTIME_DATA_SECURITY_H

#include <cstring>
#include <string>
#include <memory>

#ifdef _WIN32
#include <windows.h>
#include <wincrypt.h>
#pragma comment(lib, "advapi32.lib")
#endif

/**
 * @brief Bellek bölgesini güvenli şekilde sıfırlar
 * 
 * Compiler optimization bypass için volatile pointer kullanır.
 * Hassas veriler (şifreler, tokenlar) için kullanılmalıdır.
 * 
 * @param ptr Sıfırlanacak bellek bölgesi
 * @param size Bellek boyutu (byte)
 * 
 * @example
 * char password[256];
 * // ... password kullanımı ...
 * secure_wipe(password, sizeof(password));
 * 
 * @security MITRE CWE-14: Compiler Removal of Code to Clear Buffers
 * @security OWASP A04:2021 - Insecure Design
 */
void secure_wipe(void* ptr, size_t size);

/**
 * @brief Volatile memset implementasyonu
 * 
 * Standard memset() yerine kullanılır çünkü compiler
 * "dead store elimination" optimizasyonu yapmaz.
 * 
 * @param ptr Hedef bellek
 * @param value Yazılacak değer (genelde 0)
 * @param size Bellek boyutu
 * @return void* İşaretçi
 */
void* secure_memset(void* ptr, int value, size_t size);

/**
 * @brief Güvenli string temizleme
 * 
 * std::string içeriğini güvenli şekilde sıfırlar.
 * Internal buffer'a erişir ve sıfırlar.
 * 
 * @param str Temizlenecek string
 * 
 * @example
 * std::string password = "MySecretP@ss123";
 * secure_clear_string(password);
 * // password artık güvenli şekilde temizlendi
 */
void secure_clear_string(std::string& str);

/**
 * @brief Windows SecureZeroMemory wrapper (varsa kullan)
 * 
 * Windows API'nin SecureZeroMemory fonksiyonunu kullanır.
 * Linux'ta custom implementasyon kullanır.
 * 
 * @param ptr Bellek işaretçisi
 * @param size Boyut
 */
void platform_secure_zero(void* ptr, size_t size);

/**
 * @class SecureString
 * @brief RAII pattern ile güvenli string yönetimi
 * 
 * Destructor'da otomatik olarak içeriği temizler.
 * Move semantics destekler.
 * 
 * @example
 * {
 *     SecureString password("MyPassword123");
 *     // ... kullanım ...
 * } // Scope bitişinde otomatik temizlenir
 */
class SecureString {
private:
    char* data_;
    size_t size_;
    size_t capacity_;
    
    void allocate(size_t capacity);
    void deallocate();
    
public:
    /**
     * @brief Default constructor
     */
    SecureString();
    
    /**
     * @brief C-string constructor
     * @param str NULL-terminated string
     */
    explicit SecureString(const char* str);
    
    /**
     * @brief std::string constructor
     * @param str String object
     */
    explicit SecureString(const std::string& str);
    
    /**
     * @brief Copy constructor (DELETED - güvenlik nedeniyle)
     */
    SecureString(const SecureString&) = delete;
    
    /**
     * @brief Copy assignment (DELETED - güvenlik nedeniyle)
     */
    SecureString& operator=(const SecureString&) = delete;
    
    /**
     * @brief Move constructor
     */
    SecureString(SecureString&& other) noexcept;
    
    /**
     * @brief Move assignment
     */
    SecureString& operator=(SecureString&& other) noexcept;
    
    /**
     * @brief Destructor - Otomatik güvenli temizlik
     */
    ~SecureString();
    
    /**
     * @brief C-string erişimi
     * @return const char* pointer
     */
    const char* c_str() const { return data_; }
    
    /**
     * @brief String uzunluğu
     * @return size_t length
     */
    size_t length() const { return size_; }
    
    /**
     * @brief Boş mu kontrol
     * @return bool
     */
    bool empty() const { return size_ == 0; }
    
    /**
     * @brief İçeriği temizle
     */
    void clear();
    
    /**
     * @brief Yeni değer ata
     * @param str C-string
     */
    void assign(const char* str);
    
    /**
     * @brief String birleştir
     * @param str Eklenecek string
     */
    void append(const char* str);
};

/**
 * @class SecureBuffer
 * @brief Genel amaçlı güvenli bellek yönetimi
 * 
 * Binary data, credentials, keys için kullanılır.
 * RAII pattern ile otomatik temizlik.
 * 
 * @tparam T Data type (char, unsigned char, int, vs.)
 * 
 * @example
 * SecureBuffer<unsigned char> aesKey(32); // 256-bit AES key
 * // ... key kullanımı ...
 * // Scope bitişinde otomatik olarak temizlenir
 */
template<typename T>
class SecureBuffer {
private:
    T* data_;
    size_t size_;
    
public:
    /**
     * @brief Constructor
     * @param size Buffer boyutu
     */
    explicit SecureBuffer(size_t size) : data_(nullptr), size_(size) {
        if (size > 0) {
            data_ = new T[size];
            secure_memset(data_, 0, size * sizeof(T));
        }
    }
    
    /**
     * @brief Copy constructor (DELETED)
     */
    SecureBuffer(const SecureBuffer&) = delete;
    
    /**
     * @brief Copy assignment (DELETED)
     */
    SecureBuffer& operator=(const SecureBuffer&) = delete;
    
    /**
     * @brief Move constructor
     */
    SecureBuffer(SecureBuffer&& other) noexcept 
        : data_(other.data_), size_(other.size_) {
        other.data_ = nullptr;
        other.size_ = 0;
    }
    
    /**
     * @brief Move assignment
     */
    SecureBuffer& operator=(SecureBuffer&& other) noexcept {
        if (this != &other) {
            clear();
            data_ = other.data_;
            size_ = other.size_;
            other.data_ = nullptr;
            other.size_ = 0;
        }
        return *this;
    }
    
    /**
     * @brief Destructor - Güvenli temizlik
     */
    ~SecureBuffer() {
        clear();
    }
    
    /**
     * @brief Buffer'a erişim
     * @return T* pointer
     */
    T* data() { return data_; }
    const T* data() const { return data_; }
    
    /**
     * @brief Buffer boyutu
     * @return size_t
     */
    size_t size() const { return size_; }
    
    /**
     * @brief Array-like erişim
     */
    T& operator[](size_t index) { return data_[index]; }
    const T& operator[](size_t index) const { return data_[index]; }
    
    /**
     * @brief İçeriği temizle ve belleği serbest bırak
     */
    void clear() {
        if (data_) {
            secure_wipe(data_, size_ * sizeof(T));
            delete[] data_;
            data_ = nullptr;
            size_ = 0;
        }
    }
};

/**
 * @brief Güvenli input okuma helper
 * 
 * scanf() yerine kullanılır. Buffer overflow önler.
 * Kullanım sonrası otomatik temizlik yapar.
 * 
 * @param prompt Kullanıcıya gösterilecek mesaj
 * @param buffer Output buffer
 * @param buffer_size Buffer boyutu
 * @param hide_input Şifre modu (echo off)
 * @return bool Başarılı okuma
 * 
 * @security CVE-2025-002: Buffer Overflow via scanf() - ÇÖZÜM
 */
bool secure_input(const char* prompt, char* buffer, size_t buffer_size, bool hide_input = false);

/**
 * @brief Maskelenmiş output (loglama için)
 * 
 * Hassas veriyi maskeleyerek loglama yapar.
 * Örnek: "MyP@ssw0rd" -> "My****rd"
 * 
 * @param sensitive_data Hassas veri
 * @param visible_chars Başta/sonda kaç karakter görünsün
 * @return std::string Maskelenmiş string
 * 
 * @security CVE-2025-008: Logging Sensitive Data - ÇÖZÜM
 */
std::string mask_sensitive_data(const std::string& sensitive_data, size_t visible_chars = 2);

/**
 * @brief Bellek sızıntısı kontrol helper
 * 
 * Debug modunda hassas veri bırakıp bırakmadığını kontrol eder.
 * 
 * @param ptr Kontrol edilecek bellek
 * @param size Boyut
 * @return bool Temiz mi (tüm sıfır)
 */
bool verify_secure_wipe(const void* ptr, size_t size);

#endif // RUNTIME_DATA_SECURITY_H
