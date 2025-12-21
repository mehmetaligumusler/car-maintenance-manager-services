# 📋 CEN429 Güvenli Programlama Projesi - TODO Listesi

Bu liste, `CEN429.md` dosyasındaki vize ve final rubrik kriterlerinin tamamını karşılamak üzere hazırlanmıştır. Bu maddeler tamamlandığında proje gereksinimleri %100 karşılanmış olacaktır.

## 1. Vize Eksiklerini Tamamlama (Kod Sertleştirme ve Süreçler)
*   [x] **Harici Kütüphane Çağrılarının Temizlenmesi:** `secureMemory.cpp` ve diğer kritik dosyalarda kullanılan `std::malloc`, `std::free`, `std::memcpy` gibi standart çağrıların tamamen `obfuscated_*` wrapper'ları ile değiştirildi.
    - `obfuscated_malloc`, `obfuscated_free`, `obfuscated_strlen`, `obfuscated_strcpy` fonksiyonları eklendi
    - `secureMemory.cpp` güncellendi
*   [x] **Değişiklik Yönetimi Süreç Simülasyonu:** Checklist'teki "Süreç 1-7" adımlarını teknik olarak yansıtan yapı oluşturuldu.
    - `changeManagement.h` ve `changeManagement.cpp` eklendi
    - 7 adımlı süreç: Request → Analyze → Approve → Freeze Check → Implement → Test → Release
    - Code Freeze durumları ve JSON export desteği
*   [x] **Donanım Güvenliği Kontrolleri:** Uygulamanın çalıştığı ortamın donanım güvenliğini kontrol eden modül eklendi.
    - `hardwareSecurity.h` ve `hardwareSecurity.cpp` eklendi
    - TPM, Secure Boot, VM/Emulator detection, Debug interface detection
    - CPU güvenlik özellikleri (NX, SMEP, SMAP, CET) kontrolü

## 2. Kriptografi ve Veri Güvenliği (Final Rubriği %15)
*   [x] **Whitebox DES Uygulaması:** Mevcut Whitebox AES'e ek olarak Whitebox DES algoritması implemente edildi.
    - DES S-box, permütasyon tabloları eklendi
    - `whitebox_des_create_context`, `whitebox_des_encrypt_block`, `whitebox_des_decrypt_block` fonksiyonları
    - CBC mode desteği
*   [x] **Dosya Depolama İçin Çoklu Şifreleme:** Multi-layer encryption genişletildi.
    - `LAYER_WHITEBOX_DES` ve `LAYER_XOR_OBFUSCATION` katmanları eklendi
    - Whitebox AES + Whitebox DES + Standard AES + XOR kombinasyonu

## 3. Varlık Yönetimi (Final Rubriği %10)
*   [x] **Varlık Veri Yapısının Genişletilmesi:** Zorunlu alanlar eklendi:
    - `StaticAssetInfo`: description, source, deletion_time, default_value, CIAProtectionScheme
    - `DynamicAsset`: description, source, deletion_time, default_value, DynamicCIAProtectionScheme
*   [x] **Varlık Kayıtlarının Güncellenmesi:** Yapılar genişletildi, kayıt fonksiyonları güncellendi.

## 4. İkili Uygulama Korumaları ve RASP (Final Rubriği %15)
*   [x] **Kendi Kendini Onarma (Self-Healing) Mekanizması:** Tamper tespitinde onarım mekanizması eklendi.
    - `rasp_self_healing_init`, `rasp_create_backup`, `rasp_repair_section`, `rasp_repair_all`
    - Şifreli backup storage, checksum doğrulama
*   [x] **Saldırıya Özel Yanıtlar:** Tehdit seviyelerine göre caydırma teknikleri eklendi.
    - Deception sistemi: FAKE_DATA, SLOW_RESPONSE, RANDOM_ERRORS, HONEYPOT
    - `rasp_deception_init`, `rasp_execute_deception`, `rasp_get_honeypot_data`
    - Exponential backoff deterrence

## 5. Bellek, İletişim ve Arayüz Güvenliği (Final Rubriği %10)
*   [~] **Clang SafeStack Yapılandırması:** CMakeLists.txt değiştirilemez (proje kuralı), manuel yapılandırma gerekli.
*   [x] **Sunucu Tarafı İmza Doğrulaması:** Digital signature verification eklendi.
    - `ServerSignatureContext`, `SignedMessage` yapıları
    - `sc_sig_verify`, `sc_sig_verify_message`, `sc_sig_verify_response` fonksiyonları
    - RSA-SHA256, ECDSA-SHA256, Ed25519 desteği
*   [x] **Arayüz (Interface) Koruması:** Gatekeeper/Proxy yapısı oluşturuldu.
    - `interfaceProtection.h` ve `interfaceProtection.cpp` eklendi
    - Access control, rate limiting, input validation
    - Caller authentication, blocking, audit logging

## 6. Testler ve Standartlar (Final Rubriği %25)
*   [x] **Birim Testlerin (Unit Tests) Güncellenmesi:** Eklenen yeni özellikler (Whitebox DES, Self-Healing, vb.) için unit testlerin yazılması (Rubrikte %15 ağırlığı var).
    - Whitebox DES testleri eklendi (context creation, block encryption, CBC mode, self-test)
    - RSA şifreleme/çözme ve dijital imza testleri aktif edildi
    - RSA self-test aktif edildi
*   [ ] **OWASP MASVS Checklist Uyumluluğu:** Kodun OWASP MASVS standartlarındaki (L1/L2) kontrollere göre son kez taranması ve eksiklerin giderilmesi.
*   [ ] **Penetrasyon Testi Uygulaması:** Hazırlanan penetrasyon planındaki senaryoların (örn: Debugger attach denemesi, Buffer overflow denemesi) kod seviyesinde test edilmesi ve sonuçların kaydedilmesi.

---

## 🚀 Sonraki Adım: Dökümantasyon
*   [ ] Vize ve Final raporlarının rubrikteki ağırlıklara (%10 + %10) göre hazırlanması.
*   [ ] ETSI / EMV / GSMA standart uyumluluk raporlarının tamamlanması.
*   [ ] Proje sunumunun hazırlanması.

---

## ✅ Tamamlanan Dosyalar

### Yeni Header Dosyaları:
- `src/utility/header/changeManagement.h` - Değişiklik yönetimi süreç simülasyonu
- `src/utility/header/hardwareSecurity.h` - Donanım güvenliği kontrolleri
- `src/utility/header/interfaceProtection.h` - API/Interface koruma (Gatekeeper)

### Yeni Source Dosyaları:
- `src/utility/src/changeManagement.cpp` - Değişiklik yönetimi implementasyonu
- `src/utility/src/hardwareSecurity.cpp` - Donanım güvenliği implementasyonu
- `src/utility/src/interfaceProtection.cpp` - Gatekeeper implementasyonu

### Güncellenen Dosyalar:
- `src/utility/header/codeObfuscation.h` - obfuscated_malloc, obfuscated_free, obfuscated_strlen, obfuscated_strcpy eklendi
- `src/utility/src/codeObfuscation.cpp` - Yeni obfuscated fonksiyonların implementasyonu
- `src/utility/src/secureMemory.cpp` - Obfuscated wrapper kullanımına geçiş
- `src/utility/header/storageEncryption.h` - Whitebox DES, yeni şifreleme katmanları
- `src/utility/src/storageEncryption.cpp` - Whitebox DES implementasyonu
- `src/utility/header/staticAssets.h` - CIAProtectionScheme, genişletilmiş StaticAssetInfo
- `src/utility/header/dynamicAssets.h` - DynamicCIAProtectionScheme, genişletilmiş DynamicAsset
- `src/utility/header/rasp.h` - Self-Healing, Deception mekanizmaları
- `src/utility/src/rasp.cpp` - Self-Healing, Deception implementasyonu
- `src/utility/header/secureCommunication.h` - Server-side signature verification
- `src/tests/utility/utility_test.cpp` - Whitebox DES testleri, RSA testleri aktif edildi
