# Security Analysis - Car Maintenance Manager

**Proje**: Car Maintenance Manager (Simplified Edition)  
**Tarih**: 20 Ekim 2025  
**Analist**: Kişi-1 (Güvenlik Analisti)  
**Versiyon**: 1.0  
**Durum**: Initial Security Assessment

---

## 📋 İÇİNDEKİLER

1. [Executive Summary](#executive-summary)
2. [Güvenlik Açıkları Tespiti](#güvenlik-açıkları-tespiti)
3. [Tehdit Modelleme (STRIDE)](#tehdit-modelleme-stride)
4. [Risk Değerlendirmesi](#risk-değerlendirmesi)
5. [Güvenlik Kontrol Listesi](#güvenlik-kontrol-listesi)
6. [Öneriler ve Aksiyon Planı](#öneriler-ve-aksiyon-planı)

---

## 1. EXECUTIVE SUMMARY

### 🎯 Amaç
Car Maintenance Manager uygulamasının güvenlik açıklarını tespit etmek, tehdit modellemesi yapmak ve risk değerlendirmesi yapmak.

### 📊 Genel Durum

| Kategori | Durum | Risk Seviyesi |
|----------|-------|---------------|
| **Authentication** | ⚠️ Kritik Sorunlar Var | 🔴 HIGH |
| **Input Validation** | ⚠️ Yetersiz | 🔴 HIGH |
| **SQL Injection** | ✅ Korumalı (Prepared Statements) | 🟢 LOW |
| **Error Handling** | ⚠️ Kısmen Eksik | 🟡 MEDIUM |
| **Memory Management** | ⚠️ Kontrol Edilmeli | 🟡 MEDIUM |
| **Logging** | ⚠️ Hassas Veri Riski | 🟡 MEDIUM |
| **Access Control** | ⚠️ Minimal | 🟡 MEDIUM |

### 🔴 Kritik Bulgular (Top 5)

1. **Şifreler Düz Metin** - Veritabanında hashsiz saklanıyor
2. **Buffer Overflow Riski** - `scanf()` kullanımı güvensiz
3. **Brute Force Koruması Yok** - Sınırsız login denemesi
4. **Input Validation Eksik** - Kullanıcı girdileri yeterince kontrol edilmiyor
5. **Error Messages** - Hassas bilgi sızıntısı riski

---

## 2. GÜVENLİK AÇIKLARI TESPİTİ

### 🔴 CRİTİCAL (Kritik - Acil Müdahale Gerekli)

#### CVE-2025-001: Düz Metin Şifre Depolama
**Lokasyon**: `src/carmaintenance/src/user_authentication_simple.cpp:28`

```cpp
// ❌ GÜVENLİK AÇIĞI
bool register_user_db(const char *username, const char *password) {
    const char *sql = "INSERT INTO users (username, password) VALUES (?, ?);";
    sqlite3_bind_text(stmt, 2, password, -1, SQLITE_STATIC); // Düz metin!
}
```

**Açıklama**: Kullanıcı şifreleri hashlenmeden, düz metin olarak veritabanına kaydediliyor.

**Risk**: 
- Veritabanı çalınırsa tüm şifreler açıkta
- İç tehdit (internal threat) durumunda şifreler görülebilir
- Compliance ihlali (GDPR, ISO 27001)

**Etki**: 🔴 **CRITICAL**  
**Olasılık**: 🟡 **MEDIUM**  
**Genel Risk**: 🔴 **HIGH**

**Çözüm**:
```cpp
// ✅ GÜVENLİ
#include <openssl/sha.h>
std::string hash_password(const std::string& password, const std::string& salt) {
    // bcrypt veya SHA-256 ile hashleme
    return hashed_password;
}
```

---

#### CVE-2025-002: Buffer Overflow - scanf() Kullanımı
**Lokasyon**: Birçok dosyada (`carmaintenancemenu_simple.cpp`, `user_authentication_simple.cpp`, vb.)

```cpp
// ❌ GÜVENLİK AÇIĞI
char username[50];
scanf("%s", username); // Buffer overflow riski!
```

**Açıklama**: `scanf()` fonksiyonu buffer boyutu kontrolü yapmıyor. Kullanıcı 50 karakterden fazla girerse buffer overflow oluşur.

**Risk**:
- Stack corruption
- Arbitrary code execution
- Denial of Service (DoS)

**Etki**: 🔴 **CRITICAL**  
**Olasılık**: 🟡 **MEDIUM**  
**Genel Risk**: 🔴 **HIGH**

**Örnek Saldırı**:
```bash
# 100 karakter girilerek buffer taşırılır
username: AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA...
```

**Çözüm**:
```cpp
// ✅ GÜVENLİ - Seçenek 1: Format belirteci ile
scanf("%49s", username); // Max 49 karakter

// ✅ GÜVENLİ - Seçenek 2: fgets kullan
fgets(username, sizeof(username), stdin);
username[strcspn(username, "\n")] = 0; // Newline kaldır

// ✅ GÜVENLİ - Seçenek 3: scanf_s (Windows)
scanf_s("%s", username, (unsigned)sizeof(username));
```

---

#### CVE-2025-003: Brute Force Attack - Login Rate Limiting Yok
**Lokasyon**: `src/carmaintenance/src/user_authentication_simple.cpp:46`

```cpp
// ❌ GÜVENLİK AÇIĞI
bool authenticate_user_db(const char *username, const char *password) {
    // Sınırsız deneme hakkı!
    const char *sql = "SELECT id FROM users WHERE username = ? AND password = ?;";
}
```

**Açıklama**: Login denemelerinde herhangi bir sınırlama yok. Saldırgan sınırsız deneme yapabilir.

**Risk**:
- Dictionary attack
- Brute force password cracking
- Account enumeration

**Etki**: 🟡 **HIGH**  
**Olasılık**: 🔴 **HIGH**  
**Genel Risk**: 🔴 **HIGH**

**Örnek Saldırı**:
```python
# Brute force script
for password in password_list:
    if login(username, password):
        print(f"Found: {password}")
        break
```

**Çözüm**:
```cpp
// ✅ GÜVENLİ
struct LoginAttempt {
    std::string username;
    int failed_attempts;
    time_t last_attempt;
};

bool authenticate_with_rate_limit(const char *username, const char *password) {
    // 5 başarısız denemeden sonra 15 dakika kilitle
    if (failed_attempts[username] >= 5) {
        if (time(NULL) - last_attempt[username] < 900) { // 15 min
            return false; // Account locked
        }
    }
    // Normal authentication
}
```

---

### 🟡 HIGH (Yüksek - Kısa Vadede Çözülmeli)

#### CVE-2025-004: Input Validation Eksikliği
**Lokasyon**: Tüm user input alan fonksiyonlar

```cpp
// ❌ GÜVENLİK AÇIĞI
printf("Cost: ");
scanf("%lf", &cost); // Negatif değer, çok büyük değer kontrolü yok
```

**Açıklama**: Kullanıcı girdilerinde format, range, type validation yapılmıyor.

**Risk**:
- Data integrity sorunları
- Application crash
- Business logic bypass

**Etki**: 🟡 **MEDIUM**  
**Olasılık**: 🔴 **HIGH**  
**Genel Risk**: 🟡 **HIGH**

**Çözüm**:
```cpp
// ✅ GÜVENLİ
bool get_positive_double(double *value, const char *prompt) {
    char input[50];
    printf("%s", prompt);
    fgets(input, sizeof(input), stdin);
    
    if (sscanf(input, "%lf", value) != 1) {
        printf("Error: Invalid number format\n");
        return false;
    }
    
    if (*value < 0 || *value > 1000000) {
        printf("Error: Value out of range\n");
        return false;
    }
    
    return true;
}
```

---

#### CVE-2025-005: Integer Overflow
**Lokasyon**: `src/carmaintenance/src/service_history_simple.cpp:40`

```cpp
// ❌ GÜVENLİK AÇIĞI
int mileage;
scanf("%d", &mileage); // Overflow kontrolü yok
```

**Açıklama**: Integer overflow kontrolü yapılmıyor.

**Risk**: Data corruption, unexpected behavior

**Etki**: 🟡 **MEDIUM**  
**Olasılık**: 🟢 **LOW**  
**Genel Risk**: 🟢 **MEDIUM**

**Çözüm**:
```cpp
// ✅ GÜVENLİ
if (mileage < 0 || mileage > INT_MAX / 2) {
    printf("Error: Invalid mileage value\n");
    return;
}
```

---

#### CVE-2025-006: Path Traversal (Dosya İşlemlerinde)
**Lokasyon**: `src/carmaintenance/src/database.cpp:18`

```cpp
// ⚠️ POTANSİYEL RİSK
int rc = sqlite3_open("carmaintenance.db", &db);
// Kullanıcı DB path'i değiştirebilir mi?
```

**Açıklama**: Eğer kullanıcı veritabanı yolunu belirleyebiliyorsa path traversal riski var.

**Risk**: Unauthorized file access

**Etki**: 🟡 **MEDIUM**  
**Olasılık**: 🟢 **LOW**  
**Genel Risk**: 🟢 **LOW-MEDIUM**

**Çözüm**:
```cpp
// ✅ GÜVENLİ
const char* sanitize_path(const char* path) {
    // ".." ve "/" karakterlerini kontrol et
    // Sadece allowed directory içinde işlem yap
}
```

---

### 🟢 MEDIUM (Orta - Planlanmalı)

#### CVE-2025-007: Information Disclosure - Error Messages
**Lokasyon**: Birçok dosyada

```cpp
// ⚠️ RİSK
fprintf(stderr, "Failed to prepare statement: %s\n", sqlite3_errmsg(db));
// SQL hatası kullanıcıya gösteriliyor
```

**Açıklama**: Detaylı hata mesajları kullanıcıya gösteriliyor, bu da sistem hakkında bilgi sızıntısına neden olabilir.

**Risk**: Information gathering for attackers

**Etki**: 🟢 **LOW**  
**Olasılık**: 🟡 **MEDIUM**  
**Genel Risk**: 🟢 **MEDIUM**

**Çözüm**:
```cpp
// ✅ GÜVENLİ
// Production'da detaylı hata logla, kullanıcıya generic mesaj göster
#ifdef DEBUG
    fprintf(stderr, "Database error: %s\n", sqlite3_errmsg(db));
#else
    fprintf(stderr, "A database error occurred. Please contact support.\n");
    log_to_file("DB Error: %s", sqlite3_errmsg(db));
#endif
```

---

#### CVE-2025-008: Logging Sensitive Data
**Lokasyon**: Potansiyel risk (eğer loglama eklenirse)

**Açıklama**: Şifre ve hassas verilerin loglara yazılma riski.

**Risk**: Compliance violation, data breach

**Çözüm**:
```cpp
// ❌ YAPMAYINIZ
log("User login: %s with password %s", username, password);

// ✅ GÜVENLİ
log("User login attempt: %s", username); // Şifre yok
```

---

#### CVE-2025-009: Session Management Yok
**Lokasyon**: Genel sistem

**Açıklama**: Oturum yönetimi minimal. `currentUserID` global değişken.

**Risk**: Session hijacking, concurrent session issues

**Çözüm**:
- Session token kullan
- Session timeout
- Secure session storage

---

#### CVE-2025-010: Memory Leaks (Potansiyel)
**Lokasyon**: SQLite statement'lar

```cpp
// ⚠️ KONTROL EDİLMELİ
sqlite3_stmt *stmt;
if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) {
    return false; // stmt finalize edilmedi!
}
```

**Açıklama**: Bazı hata durumlarında `sqlite3_finalize()` çağrılmıyor olabilir.

**Çözüm**: RAII pattern veya her path'te finalize garanti et.

---

## 3. TEHDİT MODELLEME (STRIDE)

### STRIDE Metodolojisi

STRIDE, Microsoft tarafından geliştirilen bir tehdit modelleme framework'üdür:
- **S**poofing (Kimlik Sahtekarlığı)
- **T**ampering (Veri Değiştirme)
- **R**epudiation (İnkar)
- **I**nformation Disclosure (Bilgi Sızıntısı)
- **D**enial of Service (Hizmet Reddi)
- **E**levation of Privilege (Yetki Yükseltme)

---

### 🎭 S - Spoofing (Kimlik Sahtekarlığı)

| Tehdit | Açıklama | Risk | Karşı Önlem |
|--------|----------|------|-------------|
| **Weak Authentication** | Saldırgan başkasının hesabına giriş yapabilir | 🔴 HIGH | Güçlü şifre politikası, 2FA |
| **No CAPTCHA** | Bot ile otomatik hesap oluşturma | 🟡 MEDIUM | CAPTCHA ekle |
| **Password Reuse** | Kullanıcı başka sitelerle aynı şifreyi kullanıyor | 🟢 LOW | Şifre karmaşıklık kontrolü |

**Mevcut Durum**: ❌ Zayıf authentication, şifre hash yok  
**Hedef Durum**: ✅ Güçlü authentication + rate limiting + hashleme

---

### 🔧 T - Tampering (Veri Değiştirme)

| Tehdit | Açıklama | Risk | Karşı Önlem |
|--------|----------|------|-------------|
| **SQL Injection** | Saldırgan SQL sorguları manipüle edebilir | 🟢 LOW | ✅ Prepared statements kullanılıyor |
| **Data Integrity** | Kullanıcı başkasının verilerini değiştirebilir | 🟡 MEDIUM | User ID kontrolü güçlendir |
| **File Tampering** | Database dosyası elle değiştirilebilir | 🟡 MEDIUM | File integrity check, encryption |

**Mevcut Durum**: ✅ SQL Injection korumalı, ⚠️ Data integrity kısmen var  
**Hedef Durum**: ✅ Full data integrity + audit logging

---

### 📝 R - Repudiation (İnkar)

| Tehdit | Açıklama | Risk | Karşı Önlem |
|--------|----------|------|-------------|
| **No Audit Log** | Kullanıcı işlemlerini inkar edebilir | 🟡 MEDIUM | Audit logging ekle |
| **No Timestamp** | İşlem zamanı belli değil | 🟢 LOW | ✅ created_at var, işlem logları ekle |

**Mevcut Durum**: ⚠️ Minimal logging  
**Hedef Durum**: ✅ Comprehensive audit trail

---

### 🔓 I - Information Disclosure (Bilgi Sızıntısı)

| Tehdit | Açıklama | Risk | Karşı Önlem |
|--------|----------|------|-------------|
| **Plain Text Passwords** | Şifreler düz metin | 🔴 CRITICAL | Hash + salt |
| **Error Messages** | Detaylı hata mesajları | 🟢 MEDIUM | Generic error messages |
| **Database Exposure** | DB dosyası erişilebilir | 🟡 MEDIUM | Encryption, access control |
| **Memory Dumps** | Memory'de plain text data | 🟢 LOW | Secure memory handling |

**Mevcut Durum**: 🔴 Kritik bilgi sızıntısı riski (şifreler)  
**Hedef Durum**: ✅ Tüm hassas veriler korumalı

---

### 🚫 D - Denial of Service (Hizmet Reddi)

| Tehdit | Açıklama | Risk | Karşı Önlem |
|--------|----------|------|-------------|
| **Brute Force** | Sınırsız login denemesi | 🔴 HIGH | Rate limiting |
| **Resource Exhaustion** | Sonsuz döngü, memory dolması | 🟡 MEDIUM | Input validation, resource limits |
| **Database Locking** | Uzun süreli transaction'lar | 🟢 LOW | Transaction timeout |

**Mevcut Durum**: ⚠️ DoS koruması minimal  
**Hedef Durum**: ✅ Rate limiting + resource management

---

### ⬆️ E - Elevation of Privilege (Yetki Yükseltme)

| Tehdit | Açıklama | Risk | Karşı Önlem |
|--------|----------|------|-------------|
| **No RBAC** | Tüm kullanıcılar aynı yetkilere sahip | 🟡 MEDIUM | Role-based access control |
| **SQL Injection** | SQL ile admin olma | 🟢 LOW | ✅ Zaten korumalı |
| **Buffer Overflow** | Code execution ile privilege escalation | 🟡 MEDIUM | Input validation |

**Mevcut Durum**: ⚠️ Minimal access control  
**Hedef Durum**: ✅ RBAC implementation

---

## 4. RİSK DEĞERLENDİRMESİ

### Risk Matrisi

```
                    OLASILIK (Likelihood)
                LOW         MEDIUM        HIGH
         ┌───────────────────────────────────────┐
    CRITICAL│ MEDIUM    │  HIGH     │ CRITICAL   │
         ├───────────────────────────────────────┤
E   HIGH │   LOW       │  MEDIUM   │  HIGH      │
T        ├───────────────────────────────────────┤
K   MEDIUM│  LOW       │  LOW      │  MEDIUM    │
İ        ├───────────────────────────────────────┤
    LOW  │ VERY LOW   │  LOW      │  LOW       │
         └───────────────────────────────────────┘
```

### Risk Sıralaması

| # | CVE ID | Açıklık | Etki | Olasılık | Risk Skoru | Öncelik |
|---|--------|---------|------|----------|------------|---------|
| 1 | CVE-2025-001 | Düz Metin Şifre | CRITICAL | MEDIUM | **9.5/10** | P0 |
| 2 | CVE-2025-002 | Buffer Overflow | CRITICAL | MEDIUM | **9.0/10** | P0 |
| 3 | CVE-2025-003 | Brute Force | HIGH | HIGH | **8.5/10** | P0 |
| 4 | CVE-2025-004 | Input Validation | MEDIUM | HIGH | **7.0/10** | P1 |
| 5 | CVE-2025-005 | Integer Overflow | MEDIUM | LOW | **5.0/10** | P2 |
| 6 | CVE-2025-006 | Path Traversal | MEDIUM | LOW | **4.5/10** | P2 |
| 7 | CVE-2025-007 | Info Disclosure | LOW | MEDIUM | **4.0/10** | P2 |
| 8 | CVE-2025-008 | Logging Sensitive | LOW | MEDIUM | **4.0/10** | P2 |
| 9 | CVE-2025-009 | Session Mgmt | MEDIUM | LOW | **3.5/10** | P3 |
| 10 | CVE-2025-010 | Memory Leaks | LOW | MEDIUM | **3.0/10** | P3 |

**Öncelik Tanımları**:
- **P0**: Kritik - Hemen düzeltilmeli (0-3 gün)
- **P1**: Yüksek - Kısa vadede düzeltilmeli (1 hafta)
- **P2**: Orta - Planlanmalı (2 hafta)
- **P3**: Düşük - İleriki sprint'lerde (1 ay)

---

## 5. GÜVENLİK KONTROL LİSTESİ

### ✅ OWASP Top 10 (2021) Kontrolü

| # | Kategori | Durum | Notlar |
|---|----------|-------|--------|
| **A01** | Broken Access Control | ⚠️ Kısmen | User ID kontrolü var ama RBAC yok |
| **A02** | Cryptographic Failures | ❌ Eksik | Şifreler hash'li değil |
| **A03** | Injection | ✅ İyi | SQL Injection korumalı |
| **A04** | Insecure Design | ⚠️ Kısmen | Tehdit modelleme yapılıyor |
| **A05** | Security Misconfiguration | ⚠️ Kısmen | Error messages detaylı |
| **A06** | Vulnerable Components | ✅ İyi | SQLite güncel |
| **A07** | Authentication Failures | ❌ Eksik | Weak auth, no rate limiting |
| **A08** | Software/Data Integrity | ⚠️ Kısmen | Audit log eksik |
| **A09** | Logging Failures | ⚠️ Eksik | Logging minimal |
| **A10** | SSRF | N/A | Uygulanamaz |

### 🔐 CWE Top 25 Kontrolü

| CWE ID | İsim | Durum | Risk |
|--------|------|-------|------|
| CWE-787 | Out-of-bounds Write | ❌ | Buffer overflow riski |
| CWE-79 | XSS | N/A | CLI app |
| CWE-89 | SQL Injection | ✅ | Korumalı |
| CWE-20 | Input Validation | ⚠️ | Eksik |
| CWE-125 | Out-of-bounds Read | ⚠️ | Kontrol edilmeli |
| CWE-78 | OS Command Injection | N/A | Yok |
| CWE-416 | Use After Free | ⚠️ | Kontrol edilmeli |
| CWE-22 | Path Traversal | ⚠️ | Minimal risk |
| CWE-352 | CSRF | N/A | CLI app |
| CWE-434 | File Upload | N/A | Yok |

---

## 6. ÖNERİLER VE AKSİYON PLANI

### 🚨 Acil (P0 - 0-3 Gün)

#### 1. Şifre Hashleme Implementasyonu
```cpp
// Aksiyon: Kişi-3
// Deadline: 22 Ekim
// Effort: 4 saat

// Adımlar:
1. bcrypt veya SHA-256 library ekle
2. register_user_db() fonksiyonunu güncelle
3. authenticate_user_db() fonksiyonunu güncelle
4. Mevcut şifreleri migrate et (eğer varsa)
5. Test et
```

#### 2. scanf() Güvenli Hale Getir
```cpp
// Aksiyon: Kişi-2
// Deadline: 23 Ekim
// Effort: 8 saat

// Adımlar:
1. Tüm scanf() kullanımlarını tespit et
2. fgets() veya scanf_s() ile değiştir
3. Input validation helper fonksiyonları yaz
4. Buffer overflow testleri yap
```

#### 3. Rate Limiting Ekle
```cpp
// Aksiyon: Kişi-3
// Deadline: 24 Ekim
// Effort: 6 saat

// Adımlar:
1. Login attempt counter ekle
2. Temporary lock mekanizması
3. CAPTCHA (opsiyonel)
4. Brute force testleri
```

---

### ⚡ Kısa Vade (P1 - 1 Hafta)

#### 4. Input Validation Framework
- Numeric validation
- String validation
- Date validation
- Custom validators

#### 5. Error Handling İyileştirme
- Custom exception classes
- User-friendly error messages
- Logging standardization

---

### 📅 Orta Vade (P2 - 2 Hafta)

#### 6. Logging ve Auditing
- Audit trail implementation
- Secure logging (no sensitive data)
- Log rotation

#### 7. Memory Management
- Valgrind test
- Smart pointers
- RAII pattern

---

### 🔮 Uzun Vade (P3 - 1 Ay)

#### 8. RBAC Implementation
- Role definitions
- Permission system
- Access control matrix

#### 9. Security Testing
- Penetration testing
- Fuzzing
- Static analysis (cppcheck, clang-tidy)

---

## 📊 METRİKLER

### Güvenlik Skorlaması

```
Kategori                  Skor    Hedef   Gap
────────────────────────────────────────────
Authentication            30/100   90/100  -60
Input Validation          40/100   90/100  -50
SQL Injection             95/100   95/100   ✓
Error Handling            50/100   80/100  -30
Logging                   30/100   80/100  -50
Access Control            40/100   85/100  -45
────────────────────────────────────────────
TOPLAM                    47/100   87/100  -40
```

**Hedef**: 3 hafta içinde minimum 85/100 skor

---

## 📝 SONUÇ VE NEXT STEPS

### Özet
- **10 kritik/yüksek güvenlik açığı** tespit edildi
- **3 P0 (kritik)** öncelikli düzeltme gerekli
- **STRIDE** tehdit modelleme tamamlandı
- **Risk skorları** belirlendi

### Next Steps
1. ✅ Bu dokümantasyonu ders sorumlusuna sun
2. ⚡ P0 düzeltmelere başla (Kişi-2, Kişi-3)
3. 📋 GitHub Issues oluştur
4. 🔄 Weekly security review meetings
5. 📈 Progress tracking (security score)

---

## 📚 REFERANSLAR

1. OWASP Top 10 - 2021
2. CWE Top 25 Most Dangerous Software Weaknesses
3. STRIDE Threat Modeling (Microsoft)
4. NIST Cybersecurity Framework
5. ISO 27001 - Information Security Management

---

**Hazırlayan**: Kişi-1 (Güvenlik Analisti)  
**Tarih**: 20 Ekim 2025  
**Versiyon**: 1.0  
**Durum**: Approved Pending

**Onay**: [Ders Sorumlusu İmza]  
**Tarih**: ___/___/2025
