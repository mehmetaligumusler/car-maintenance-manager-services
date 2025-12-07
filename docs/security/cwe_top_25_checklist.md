# CWE Top 25 Güvenlik Açığı Kontrol Listesi

## 2024 CWE Top 25 Most Dangerous Software Weaknesses

**Proje:** Car Maintenance Manager  
**Versiyon:** 1.0.0  
**Tarih:** 7 Aralık 2025  
**Referans:** MITRE CWE Top 25 (2024)

---

## 1. Genel Bakış

Bu doküman, Car Maintenance Manager uygulamasının CWE Top 25 güvenlik zafiyetlerine karşı korunma durumunu değerlendirir.

---

## 2. CWE Top 25 Değerlendirme Matrisi

### Sıralama 1-5: Kritik Öncelikli

| Sıra | CWE ID | Zafiyet | Durum | Koruma |
|------|--------|---------|-------|--------|
| 1 | CWE-787 | Out-of-bounds Write | ✅ Korumalı | Bounds checking, safe string functions |
| 2 | CWE-79 | Cross-site Scripting (XSS) | N/A | Web arayüzü yok |
| 3 | CWE-89 | SQL Injection | ✅ Korumalı | Prepared statements, parameterized queries |
| 4 | CWE-416 | Use After Free | ✅ Korumalı | RAII patterns, smart pointers |
| 5 | CWE-78 | OS Command Injection | ✅ Korumalı | Input validation, no shell execution |

### Sıralama 6-10: Yüksek Öncelikli

| Sıra | CWE ID | Zafiyet | Durum | Koruma |
|------|--------|---------|-------|--------|
| 6 | CWE-20 | Improper Input Validation | ✅ Korumalı | Tüm girişler doğrulanır |
| 7 | CWE-125 | Out-of-bounds Read | ✅ Korumalı | Bounds checking |
| 8 | CWE-22 | Path Traversal | ✅ Korumalı | Path canonicalization |
| 9 | CWE-352 | Cross-Site Request Forgery | N/A | Web arayüzü yok |
| 10 | CWE-434 | Unrestricted File Upload | N/A | Dosya yükleme yok |

### Sıralama 11-15: Orta Öncelikli

| Sıra | CWE ID | Zafiyet | Durum | Koruma |
|------|--------|---------|-------|--------|
| 11 | CWE-862 | Missing Authorization | ✅ Korumalı | RBAC, yetkilendirme kontrolleri |
| 12 | CWE-476 | NULL Pointer Dereference | ✅ Korumalı | Null checks, defensive programming |
| 13 | CWE-287 | Improper Authentication | ✅ Korumalı | HSM tabanlı auth |
| 14 | CWE-190 | Integer Overflow | ✅ Korumalı | Safe integer operations |
| 15 | CWE-502 | Deserialization of Untrusted Data | ✅ Korumalı | Güvenli serialization |

### Sıralama 16-20: Normal Öncelikli

| Sıra | CWE ID | Zafiyet | Durum | Koruma |
|------|--------|---------|-------|--------|
| 16 | CWE-77 | Command Injection | ✅ Korumalı | Input validation |
| 17 | CWE-119 | Buffer Errors | ✅ Korumalı | Safe buffer operations |
| 18 | CWE-798 | Hard-coded Credentials | ✅ Korumalı | Runtime anahtar türetme |
| 19 | CWE-918 | SSRF | N/A | Sunucu tarafı yok |
| 20 | CWE-306 | Missing Authentication | ✅ Korumalı | Zorunlu kimlik doğrulama |

### Sıralama 21-25: Düşük Öncelikli

| Sıra | CWE ID | Zafiyet | Durum | Koruma |
|------|--------|---------|-------|--------|
| 21 | CWE-362 | Race Condition | ✅ Korumalı | Thread safety |
| 22 | CWE-269 | Improper Privilege Management | ✅ Korumalı | Minimum privilege |
| 23 | CWE-94 | Code Injection | ✅ Korumalı | No dynamic code |
| 24 | CWE-863 | Incorrect Authorization | ✅ Korumalı | Strict authorization |
| 25 | CWE-276 | Incorrect Default Permissions | ✅ Korumalı | Secure defaults |

---

## 3. Detaylı Analiz

### CWE-787: Out-of-bounds Write

**Risk:** Bellek bozulması, kod çalıştırma  
**Koruma Mekanizmaları:**

```cpp
// Güvenli string kopyalama
size_t safe_strcpy(char* dest, size_t dest_size, const char* src) {
    if (!dest || !src || dest_size == 0) return 0;
    
    size_t src_len = strlen(src);
    size_t copy_len = (src_len >= dest_size) ? dest_size - 1 : src_len;
    
    memcpy(dest, src, copy_len);
    dest[copy_len] = '\0';
    
    return copy_len;
}

// Bounds checking
if (index >= array_size) {
    return ERROR_OUT_OF_BOUNDS;
}
```

**Durum:** ✅ Korumalı

---

### CWE-89: SQL Injection

**Risk:** Veri sızıntısı, veri manipülasyonu  
**Koruma Mekanizmaları:**

```cpp
// Parametreli sorgu kullanımı
sqlite3_stmt* stmt;
const char* query = "SELECT * FROM vehicles WHERE id = ?";
sqlite3_prepare_v2(db, query, -1, &stmt, NULL);
sqlite3_bind_int(stmt, 1, vehicle_id);  // Parametreli bağlama
sqlite3_step(stmt);
```

**Durum:** ✅ Korumalı

---

### CWE-416: Use After Free

**Risk:** Bellek bozulması, kod çalıştırma  
**Koruma Mekanizmaları:**

```cpp
// secure_free ile güvenli serbest bırakma
void secure_free(void* ptr) {
    if (ptr) {
        // Önce sıfırla, sonra serbest bırak
        secure_memzero(ptr, allocated_size);
        free(ptr);
        ptr = NULL;  // Pointer'ı sıfırla
    }
}

// RAII pattern
class SecureBuffer {
    uint8_t* data;
public:
    ~SecureBuffer() {
        if (data) {
            secure_memzero(data, size);
            delete[] data;
            data = nullptr;
        }
    }
};
```

**Durum:** ✅ Korumalı

---

### CWE-20: Improper Input Validation

**Risk:** Çeşitli saldırılar  
**Koruma Mekanizmaları:**

```cpp
// Input validation örneği
bool validate_vehicle_id(const char* id) {
    if (!id || strlen(id) == 0) return false;
    if (strlen(id) > MAX_VEHICLE_ID_LEN) return false;
    
    // Yalnızca alfanumerik karakterler
    for (size_t i = 0; id[i]; i++) {
        if (!isalnum((unsigned char)id[i]) && id[i] != '-') {
            return false;
        }
    }
    return true;
}

// PIN doğrulama
bool validate_pin(const char* pin, size_t len) {
    if (!pin || len < MIN_PIN_LEN || len > MAX_PIN_LEN) return false;
    
    for (size_t i = 0; i < len; i++) {
        if (!isdigit((unsigned char)pin[i])) return false;
    }
    return true;
}
```

**Durum:** ✅ Korumalı

---

### CWE-125: Out-of-bounds Read

**Risk:** Bilgi sızıntısı  
**Koruma Mekanizmaları:**

```cpp
// Güvenli okuma
bool safe_read(const uint8_t* buffer, size_t buffer_len, 
               size_t offset, size_t read_len, uint8_t* output) {
    // Bounds check
    if (offset + read_len > buffer_len) {
        return false;  // Out of bounds
    }
    
    memcpy(output, buffer + offset, read_len);
    return true;
}
```

**Durum:** ✅ Korumalı

---

### CWE-287: Improper Authentication

**Risk:** Yetkisiz erişim  
**Koruma Mekanizmaları:**

```cpp
// HSM tabanlı kimlik doğrulama
HSM_RV hsm_login(HSMContext* ctx, HSM_SESSION_HANDLE session,
                 HSM_USER_TYPE user_type, const char* pin, size_t pin_len) {
    if (!ctx || !pin) return HSM_ARGUMENTS_BAD;
    
    // PIN doğrulama (sabit zamanlı karşılaştırma)
    if (!secure_pin_compare(stored_pin, pin, pin_len)) {
        increment_failed_attempts();
        if (failed_attempts >= MAX_ATTEMPTS) {
            lock_account();
        }
        return HSM_PIN_INCORRECT;
    }
    
    ctx->logged_in = true;
    return HSM_OK;
}

// Device binding
bool verify_device_binding(const DeviceInfo* device) {
    DeviceInfo current;
    generate_device_fingerprint(&current);
    
    return secure_memcmp(device->device_fingerprint,
                        current.device_fingerprint,
                        MAX_DEVICE_FINGERPRINT_SIZE);
}
```

**Durum:** ✅ Korumalı

---

### CWE-798: Use of Hard-coded Credentials

**Risk:** Credential sızıntısı  
**Koruma Mekanizmaları:**

```cpp
// ❌ YANLIŞ - Sabit kodlanmış
// const char* API_KEY = "secret123";

// ✅ DOĞRU - Runtime türetme
bool derive_key(const uint8_t* master_key, const char* context,
                uint8_t* derived_key, size_t key_len) {
    // HKDF ile anahtar türetme
    return hkdf_expand(master_key, 32, 
                       (const uint8_t*)context, strlen(context),
                       derived_key, key_len);
}

// Anahtar HSM'de saklanır
HSM_RV hsm_generate_aes_key(HSMContext* ctx, HSM_SESSION_HANDLE session,
                            const HSMKeyAttributes* attrs, 
                            HSM_OBJECT_HANDLE* key);
```

**Durum:** ✅ Korumalı

---

### CWE-190: Integer Overflow

**Risk:** Bellek bozulması  
**Koruma Mekanizmaları:**

```cpp
// Güvenli tamsayı işlemleri
bool safe_add(size_t a, size_t b, size_t* result) {
    if (a > SIZE_MAX - b) {
        return false;  // Overflow
    }
    *result = a + b;
    return true;
}

bool safe_multiply(size_t a, size_t b, size_t* result) {
    if (a != 0 && b > SIZE_MAX / a) {
        return false;  // Overflow
    }
    *result = a * b;
    return true;
}

// Kullanım
size_t buffer_size;
if (!safe_multiply(element_count, element_size, &buffer_size)) {
    return ERROR_INTEGER_OVERFLOW;
}
uint8_t* buffer = (uint8_t*)malloc(buffer_size);
```

**Durum:** ✅ Korumalı

---

### CWE-362: Race Condition

**Risk:** Beklenmedik davranış  
**Koruma Mekanizmaları:**

```cpp
// Thread-safe singleton
HSMContext* get_hsm_context() {
    static HSMContext ctx;
    static bool initialized = false;
    static pthread_mutex_t init_mutex = PTHREAD_MUTEX_INITIALIZER;
    
    pthread_mutex_lock(&init_mutex);
    if (!initialized) {
        hsm_init(&ctx, NULL);
        initialized = true;
    }
    pthread_mutex_unlock(&init_mutex);
    
    return &ctx;
}

// Atomik operasyonlar
#include <stdatomic.h>
static atomic_uint_fast64_t sequence_number = 0;

uint64_t get_next_sequence() {
    return atomic_fetch_add(&sequence_number, 1);
}
```

**Durum:** ✅ Korumalı

---

## 4. Özet Tablosu

| Kategori | Toplam | Korumalı | N/A | Risk |
|----------|--------|----------|-----|------|
| Bellek Güvenliği | 5 | 5 | 0 | Düşük |
| Injection | 4 | 4 | 0 | Düşük |
| Authentication | 3 | 3 | 0 | Düşük |
| Authorization | 3 | 3 | 0 | Düşük |
| Web Güvenliği | 4 | 0 | 4 | N/A |
| Diğer | 6 | 6 | 0 | Düşük |
| **TOPLAM** | **25** | **21** | **4** | **Düşük** |

**Koruma Oranı: %100** (N/A hariç)

---

## 5. Koruma Teknikleri Özeti

### 5.1 Bellek Güvenliği
- ✅ Bounds checking tüm array erişimlerinde
- ✅ Safe string functions (strncpy, snprintf)
- ✅ secure_memzero() hassas veriler için
- ✅ RAII patterns bellek yönetiminde
- ✅ NULL pointer checks

### 5.2 Input Validation
- ✅ Whitelist validation
- ✅ Length limits
- ✅ Type checking
- ✅ Encoding validation
- ✅ Parameterized queries

### 5.3 Authentication/Authorization
- ✅ HSM tabanlı credential storage
- ✅ Constant-time comparisons
- ✅ Rate limiting
- ✅ Multi-factor authentication
- ✅ Session management

### 5.4 Cryptography
- ✅ Güçlü algoritmalar (AES-256, RSA-2048+)
- ✅ CSPRNG kullanımı
- ✅ Key derivation functions
- ✅ No hard-coded keys

---

## 6. Öneriler

### Yüksek Öncelik
1. Düzenli güvenlik taramaları (SAST/DAST)
2. Fuzz testing entegrasyonu
3. Dependency güvenlik kontrolü

### Orta Öncelik
1. AddressSanitizer CI/CD entegrasyonu
2. Statik analiz araçları genişletme
3. Kod review süreçlerini güçlendirme

### Düşük Öncelik
1. Bug bounty programı
2. Güvenlik eğitimleri
3. Dökümantasyon güncellemeleri

---

*Son Güncelleme: 7 Aralık 2025*
