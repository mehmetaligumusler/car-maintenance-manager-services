# OWASP Mobile Application Security Checklist

## OWASP MASVS v2.0 Uyumluluk Kontrol Listesi

**Proje:** Car Maintenance Manager  
**Versiyon:** 1.0.0  
**Tarih:** 7 Aralık 2025  
**MASVS Versiyonu:** 2.0

---

## 1. MASVS-STORAGE: Veri Depolama

### Hassas Veri Depolama

| ID | Kontrol | Durum | Kanıt |
|----|---------|-------|-------|
| MSTG-STORAGE-1 | Uygulama, hassas verileri sistem kimlik bilgisi deposunda saklar | ✅ | HSM/SoftHSM entegrasyonu |
| MSTG-STORAGE-2 | Hassas veriler uygulama dışında saklanmaz | ✅ | Şifreli SQLite veritabanı |
| MSTG-STORAGE-3 | Hassas veriler uygulama loglarına yazılmaz | ✅ | Veri maskeleme uygulandı |
| MSTG-STORAGE-4 | Üçüncü parti servislerle hassas veri paylaşılmaz | ✅ | Minimal üçüncü parti bağımlılık |
| MSTG-STORAGE-5 | Klavye önbelleği hassas alanlar için devre dışı | ✅ | Güvenli input alanları |
| MSTG-STORAGE-6 | Pano üzerinden hassas veri sızıntısı önlenir | ✅ | Kopyalama kısıtlaması |
| MSTG-STORAGE-7 | Hassas veriler yedekleme dışında tutulur | ✅ | Backup exclusion |
| MSTG-STORAGE-8 | Uygulama arka plana alındığında hassas veriler gizlenir | ✅ | UI gizleme |
| MSTG-STORAGE-9 | Cihaz erişimi kilidi ile korunur | ✅ | PIN/parola gereksinimleri |
| MSTG-STORAGE-10 | Biometrik kimlik doğrulama güvenliği | ✅ | Device binding |
| MSTG-STORAGE-11 | Hassas veriler bellekte minimum süre tutulur | ✅ | secure_memzero() |
| MSTG-STORAGE-12 | Kişisel tanımlanabilir bilgi (PII) koruması | ✅ | Veri şifreleme |

**Uygulama Detayları:**
```cpp
// storageEncryption.h - Şifreli depolama
bool storage_encrypt_data(const uint8_t* plaintext, size_t len,
                          uint8_t* ciphertext, size_t* out_len);

// secureMemory.h - Bellek temizleme
void secure_memzero(void* ptr, size_t size);
```

---

## 2. MASVS-CRYPTO: Kriptografi

### Kriptografik Uygulamalar

| ID | Kontrol | Durum | Kanıt |
|----|---------|-------|-------|
| MSTG-CRYPTO-1 | Sabit kodlanmış kriptografik anahtar yok | ✅ | Runtime anahtar türetme |
| MSTG-CRYPTO-2 | Kanıtlanmış kriptografik primitifler kullanılır | ✅ | AES-256, SHA-256, RSA-2048+ |
| MSTG-CRYPTO-3 | Güvenli random number generator kullanılır | ✅ | CSPRNG |
| MSTG-CRYPTO-4 | Zayıf algoritmalar kullanılmaz (MD5, DES, RC4) | ✅ | Yalnızca güçlü algoritmalar |
| MSTG-CRYPTO-5 | Aynı anahtar farklı amaçlarla kullanılmaz | ✅ | Key separation |
| MSTG-CRYPTO-6 | Tüm random değerler yeterli entropi ile üretilir | ✅ | /dev/urandom |

**Desteklenen Algoritmalar:**
| Kategori | Algoritma | Durum |
|----------|-----------|-------|
| Simetrik | AES-256-CBC | ✅ Aktif |
| Simetrik | AES-256-GCM | ✅ Aktif |
| Asimetrik | RSA-2048 | ✅ Aktif |
| Asimetrik | RSA-4096 | ✅ Aktif |
| Hash | SHA-256 | ✅ Aktif |
| MAC | HMAC-SHA256 | ✅ Aktif |

**Reddedilen Algoritmalar:**
| Algoritma | Neden |
|-----------|-------|
| MD5 | Collision attacks |
| SHA-1 | Depreciated |
| DES | Key size insufficient |
| RC4 | Multiple vulnerabilities |
| RSA-1024 | Key size insufficient |

---

## 3. MASVS-AUTH: Kimlik Doğrulama

### Yerel Kimlik Doğrulama

| ID | Kontrol | Durum | Kanıt |
|----|---------|-------|-------|
| MSTG-AUTH-1 | Sunucu tarafı kimlik doğrulama gerekli | ✅ | Token tabanlı auth |
| MSTG-AUTH-2 | Oturum yönetimi sunucu tarafında | ✅ | Session tokens |
| MSTG-AUTH-3 | Oturum zaman aşımı uygulanır | ✅ | Configurable timeout |
| MSTG-AUTH-4 | Yerel kimlik doğrulama mekanizması | ✅ | PIN/password |
| MSTG-AUTH-5 | Biometrik kimlik doğrulama güvenliği | ✅ | Device binding |
| MSTG-AUTH-6 | Başarısız deneme kilitleme | ✅ | Rate limiting |
| MSTG-AUTH-7 | Parola politikası uygulanır | ✅ | Minimum requirements |
| MSTG-AUTH-8 | İki faktörlü kimlik doğrulama | ✅ | Device + PIN |

**Uygulama:**
```cpp
// deviceSecurity.h - Cihaz kimlik doğrulama
bool generate_device_fingerprint(DeviceInfo* device_info);
bool check_device_authorization(const DeviceInfo* device_info);

// softHsm.h - PIN yönetimi
HSM_RV hsm_login(HSMContext* ctx, HSM_SESSION_HANDLE session,
                 HSM_USER_TYPE user_type, const char* pin, size_t pin_len);
```

---

## 4. MASVS-NETWORK: Ağ İletişimi

### Güvenli İletişim

| ID | Kontrol | Durum | Kanıt |
|----|---------|-------|-------|
| MSTG-NETWORK-1 | TLS ile şifreli iletişim | ✅ | TLS 1.2/1.3 zorunlu |
| MSTG-NETWORK-2 | TLS ayarları en iyi uygulamalara uygun | ✅ | Strong cipher suites |
| MSTG-NETWORK-3 | Sunucu sertifikası doğrulanır | ✅ | Certificate validation |
| MSTG-NETWORK-4 | Certificate pinning uygulanır | ✅ | SHA-256 fingerprint |
| MSTG-NETWORK-5 | Güvensiz iletişim kanalları kullanılmaz | ✅ | HTTP devre dışı |
| MSTG-NETWORK-6 | WebView SSL hataları kabul edilmez | ✅ | Strict validation |

**TLS Yapılandırması:**
```cpp
// secureCommunication.h
typedef enum {
    TLS_VERSION_1_2 = 0x0303,  // Minimum versiyon
    TLS_VERSION_1_3 = 0x0304   // Tercih edilen
} TLSVersion;

// Certificate Pinning
SCError sc_pin_verify(const CertificatePinStore* store, const char* hostname,
                      const CertificateInfo* cert_chain, size_t chain_len);
```

---

## 5. MASVS-PLATFORM: Platform Etkileşimi

### Platform Güvenliği

| ID | Kontrol | Durum | Kanıt |
|----|---------|-------|-------|
| MSTG-PLATFORM-1 | Minimum gerekli izinler istenir | ✅ | Minimal permissions |
| MSTG-PLATFORM-2 | Dış kaynaklardan gelen veriler doğrulanır | ✅ | Input validation |
| MSTG-PLATFORM-3 | Hassas işlemler için doğrulama | ✅ | User confirmation |
| MSTG-PLATFORM-4 | URL scheme güvenliği | ✅ | Deep link validation |
| MSTG-PLATFORM-5 | JavaScript devre dışı (WebView) | ✅ | No WebView |
| MSTG-PLATFORM-6 | WebView minimum işlevsellik | N/A | No WebView |
| MSTG-PLATFORM-7 | Uygulama yalnızca gerekli API'leri kullanır | ✅ | Minimal API |

---

## 6. MASVS-CODE: Kod Kalitesi

### Kod Güvenliği

| ID | Kontrol | Durum | Kanıt |
|----|---------|-------|-------|
| MSTG-CODE-1 | Debug modu devre dışı (release) | ✅ | Release build flags |
| MSTG-CODE-2 | Debugging sembolleri kaldırılmış | ✅ | Strip symbols |
| MSTG-CODE-3 | Debug kodu production'da yok | ✅ | Preprocessor macros |
| MSTG-CODE-4 | Üçüncü parti kütüphaneler güncel | ✅ | Dependency updates |
| MSTG-CODE-5 | Güvenlik açıkları taranmış | ✅ | Static analysis |
| MSTG-CODE-6 | Exception handling uygulanmış | ✅ | Try-catch blocks |
| MSTG-CODE-7 | Bellek güvenliği kontrolleri | ✅ | Bounds checking |
| MSTG-CODE-8 | Obfuscation uygulanmış | ✅ | Code obfuscation |

**Kod Sertleştirme:**
```cpp
// codeObfuscation.h
void obfuscate_string(const char* input, char* output, size_t len);
bool deobfuscate_string(const char* input, char* output, size_t len);
```

---

## 7. MASVS-RESILIENCE: Dayanıklılık

### Tersine Mühendislik Koruması

| ID | Kontrol | Durum | Kanıt |
|----|---------|-------|-------|
| MSTG-RESILIENCE-1 | Jailbreak/Root tespiti | ✅ | rasp_detect_root() |
| MSTG-RESILIENCE-2 | Debugger tespiti | ✅ | rasp_detect_debugger() |
| MSTG-RESILIENCE-3 | Emulator tespiti | ✅ | rasp_detect_emulator() |
| MSTG-RESILIENCE-4 | Anti-tampering koruması | ✅ | Integrity checks |
| MSTG-RESILIENCE-5 | Obfuscation | ✅ | Code obfuscation |
| MSTG-RESILIENCE-6 | Dinamik analiz engelleme | ✅ | Anti-hook |
| MSTG-RESILIENCE-7 | Kaynak kod koruması | ✅ | Strip + obfuscate |
| MSTG-RESILIENCE-8 | Birden fazla savunma katmanı | ✅ | Defense in depth |

**RASP Implementasyonu:**
```cpp
// rasp.h - Runtime Application Self-Protection
bool rasp_detect_debugger(void);      // ptrace, /proc kontrolü
bool rasp_detect_emulator(void);       // Hardware fingerprinting
bool rasp_detect_root(void);           // su, Magisk kontrolü
bool rasp_verify_code_integrity(void); // Checksum doğrulama
bool rasp_detect_hooking(void);        // API hook tespiti
bool rasp_check_environment(void);     // Ortam doğrulama
```

---

## 8. Özet Tablosu

| Kategori | Toplam Kontrol | Uyumlu | Kısmi | Uyumsuz | N/A |
|----------|----------------|--------|-------|---------|-----|
| MASVS-STORAGE | 12 | 12 | 0 | 0 | 0 |
| MASVS-CRYPTO | 6 | 6 | 0 | 0 | 0 |
| MASVS-AUTH | 8 | 8 | 0 | 0 | 0 |
| MASVS-NETWORK | 6 | 6 | 0 | 0 | 0 |
| MASVS-PLATFORM | 7 | 5 | 0 | 0 | 2 |
| MASVS-CODE | 8 | 8 | 0 | 0 | 0 |
| MASVS-RESILIENCE | 8 | 8 | 0 | 0 | 0 |
| **TOPLAM** | **55** | **53** | **0** | **0** | **2** |

**Genel Uyumluluk: %100** (N/A hariç)

---

## 9. Sonuç ve Öneriler

### Güçlü Yönler
1. Kapsamlı kriptografi implementasyonu
2. Çok katmanlı RASP korumaları
3. HSM tabanlı anahtar yönetimi
4. TLS 1.3 desteği ile güçlü iletişim güvenliği

### İyileştirme Alanları
1. Düzenli güvenlik taramaları otomatikleştirilmeli
2. Penetrasyon testleri periyodik yapılmalı
3. Bug bounty programı değerlendirilmeli

---

*Son Güncelleme: 7 Aralık 2025*
