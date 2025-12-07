# Penetrasyon Testi Planı

## Car Maintenance Manager - Security Penetration Testing Plan

**Proje:** Car Maintenance Manager  
**Versiyon:** 1.0.0  
**Tarih:** 7 Aralık 2025  
**Doküman Versiyonu:** 1.0

---

## 1. Yönetici Özeti

Bu doküman, Car Maintenance Manager uygulaması için kapsamlı bir penetrasyon testi planı sunmaktadır. Test planı, uygulamanın güvenlik durumunu değerlendirmek ve potansiyel güvenlik açıklarını tespit etmek amacıyla hazırlanmıştır.

### 1.1 Test Kapsamı
- Uygulama katmanı güvenliği
- Kriptografik implementasyonlar
- Veri depolama güvenliği
- İletişim güvenliği
- Runtime koruma mekanizmaları

### 1.2 Test Dışı Bırakılanlar
- Fiziksel güvenlik testleri
- Sosyal mühendislik testleri
- Üçüncü parti servis testleri

---

## 2. Test Metodolojisi

### 2.1 Kullanılacak Standartlar
- OWASP Testing Guide v4.2
- OWASP Mobile Application Security Testing Guide (MASTG)
- NIST SP 800-115 Technical Guide to Information Security Testing
- PTES (Penetration Testing Execution Standard)

### 2.2 Test Yaklaşımı

```
┌─────────────────┐     ┌─────────────────┐     ┌─────────────────┐
│   Reconnaissance │────▶│   Vulnerability  │────▶│   Exploitation  │
│                  │     │   Assessment     │     │                 │
└─────────────────┘     └─────────────────┘     └─────────────────┘
         │                       │                       │
         ▼                       ▼                       ▼
┌─────────────────┐     ┌─────────────────┐     ┌─────────────────┐
│     Scanning    │     │    Analysis     │     │    Reporting    │
│                 │     │                 │     │                 │
└─────────────────┘     └─────────────────┘     └─────────────────┘
```

### 2.3 Test Türleri

| Test Türü | Açıklama | Öncelik |
|-----------|----------|---------|
| Black Box | Kaynak kodu bilgisi olmadan | Orta |
| White Box | Kaynak kodu incelemesi ile | Yüksek |
| Gray Box | Kısmi bilgi ile | Yüksek |

---

## 3. Test Alanları ve Senaryoları

### 3.1 Kriptografi Testleri (CRYPTO)

#### CRYPTO-001: Şifreleme Algoritması Güvenliği
**Hedef:** AES-256 implementasyonunun doğruluğu  
**Yöntem:** 
- NIST test vektörleri ile doğrulama
- Padding oracle saldırı testi
- Anahtar yönetimi incelemesi

**Test Senaryoları:**
```
1. AES-256-CBC doğru çalışıyor mu?
2. IV benzersiz mi?
3. Padding doğru uygulanıyor mu?
4. Anahtar bellekte güvenli saklanıyor mu?
```

**Beklenen Sonuç:** Tüm testler başarılı

#### CRYPTO-002: Hash Fonksiyonu Güvenliği
**Hedef:** SHA-256 implementasyonu  
**Yöntem:**
- Test vektörleri ile doğrulama
- Collision resistance testi
- Length extension saldırı testi (SHA-256 zaten korumalı)

#### CRYPTO-003: HMAC Güvenliği
**Hedef:** HMAC-SHA256 implementasyonu  
**Yöntem:**
- RFC 4231 test vektörleri
- Timing attack direnci
- Key length gereksinimleri

#### CRYPTO-004: RSA Güvenliği
**Hedef:** RSA-2048/4096 implementasyonu  
**Yöntem:**
- PKCS#1 v1.5 padding doğrulaması
- Anahtar boyutu yeterliliği
- Private key koruması

### 3.2 Güvenli İletişim Testleri (COMM)

#### COMM-001: TLS Yapılandırması
**Hedef:** TLS 1.2/1.3 implementasyonu  
**Araçlar:** testssl.sh, sslyze, nmap

**Test Kontrolleri:**
```
□ TLS 1.0/1.1 devre dışı mı?
□ Weak cipher suites reddediliyor mu?
□ Forward secrecy destekleniyor mu?
□ HSTS uygulanıyor mu?
□ Certificate chain doğru mu?
```

#### COMM-002: Certificate Pinning
**Hedef:** Sertifika pinning bypass testi  
**Yöntem:**
- Frida ile runtime hooking
- Proxy ile MITM denemesi
- Root CA injection

**Test Senaryoları:**
1. Sahte sertifika kabul ediliyor mu? → **Hayır olmalı**
2. Pin değişikliği tespit ediliyor mu? → **Evet olmalı**
3. Backup pin çalışıyor mu? → **Evet olmalı**

#### COMM-003: Mutual TLS (mTLS)
**Hedef:** İstemci sertifikası doğrulaması  
**Yöntem:**
- Geçersiz istemci sertifikası testi
- Süresi dolmuş sertifika testi
- Revoked sertifika testi

### 3.3 Veri Depolama Testleri (DATA)

#### DATA-001: Şifreli Veritabanı
**Hedef:** SQLite şifreleme güvenliği  
**Yöntem:**
- Veritabanı dosyası doğrudan erişim testi
- Anahtar çıkarma denemesi
- SQL injection testi

**Test Kontrolleri:**
```
□ Veritabanı dosyası şifreli mi?
□ Anahtar sabit kodlanmış mı? (olmamalı)
□ Anahtar türetme güvenli mi?
□ Yedekler şifreli mi?
```

#### DATA-002: Hassas Veri Tespiti
**Hedef:** Hassas veri sızıntısı kontrolü  
**Yöntem:**
- Memory dump analizi
- Log dosyası incelemesi
- Temp dosya kontrolü

#### DATA-003: Anahtar Depolama
**Hedef:** Kriptografik anahtar güvenliği  
**Yöntem:**
- HSM/Keystore kullanım kontrolü
- Anahtar izolasyonu testi
- Anahtar dışa aktarım kontrolü

### 3.4 Runtime Koruma Testleri (RASP)

#### RASP-001: Anti-Debug Bypass
**Hedef:** Debugger tespit mekanizması  
**Araçlar:** gdb, lldb, frida, x64dbg

**Test Senaryoları:**
```
1. ptrace koruması aktif mi?
2. Debugger attach edilebiliyor mu?
3. Breakpoint tespiti çalışıyor mu?
4. Frida tespit ediliyor mu?
```

#### RASP-002: Anti-Tamper Bypass
**Hedef:** Kod bütünlüğü koruması  
**Yöntem:**
- Binary patching denemesi
- Checksum bypass
- Code injection testi

#### RASP-003: Root/Jailbreak Tespiti
**Hedef:** Çözümlenmiş cihaz tespiti  
**Yöntem:**
- Rooted emulator testi
- Su binary gizleme
- Magisk Hide testi

#### RASP-004: Emulator Tespiti
**Hedef:** Emulator ortam tespiti  
**Yöntem:**
- Android Emulator testi
- QEMU tespiti
- Hardware özellikleri manipülasyonu

### 3.5 HSM/PKCS#11 Testleri (HSM)

#### HSM-001: Anahtar İzolasyonu
**Hedef:** HSM anahtar güvenliği  
**Yöntem:**
- Extractable flag kontrolü
- Sensitive flag kontrolü
- Key usage kısıtlamaları

#### HSM-002: Session Güvenliği
**Hedef:** PKCS#11 session yönetimi  
**Yöntem:**
- Session hijacking denemesi
- PIN brute-force testi
- Logout sonrası erişim testi

#### HSM-003: Anahtar Wrapping
**Hedef:** Anahtar sarmalama güvenliği  
**Yöntem:**
- Weak wrapping key testi
- Key unwrap yetkilendirme kontrolü

---

## 4. Test Araçları

### 4.1 Statik Analiz Araçları

| Araç | Kullanım Alanı |
|------|----------------|
| Cppcheck | C/C++ statik analiz |
| Flawfinder | Güvenlik açığı tarama |
| RATS | Kaynak kod analizi |
| Clang Static Analyzer | LLVM tabanlı analiz |

### 4.2 Dinamik Analiz Araçları

| Araç | Kullanım Alanı |
|------|----------------|
| Valgrind | Bellek analizi |
| AddressSanitizer | Bellek hataları |
| GDB/LLDB | Debugging |
| Frida | Runtime hooking |

### 4.3 Ağ Analiz Araçları

| Araç | Kullanım Alanı |
|------|----------------|
| Wireshark | Paket analizi |
| Burp Suite | HTTP/HTTPS proxy |
| mitmproxy | MITM testi |
| testssl.sh | TLS yapılandırma |

### 4.4 Fuzzing Araçları

| Araç | Kullanım Alanı |
|------|----------------|
| AFL++ | Binary fuzzing |
| libFuzzer | LLVM fuzzing |
| Honggfuzz | Coverage-guided fuzzing |

---

## 5. Risk Değerlendirme Matrisi

### 5.1 Ciddiyet Seviyeleri

| Seviye | Açıklama | CVSS Aralığı |
|--------|----------|--------------|
| Kritik | Uzaktan kod çalıştırma, veri sızıntısı | 9.0 - 10.0 |
| Yüksek | Kimlik doğrulama bypass, privilege escalation | 7.0 - 8.9 |
| Orta | Bilgi ifşası, DoS | 4.0 - 6.9 |
| Düşük | Bilgi sızıntısı (düşük etki) | 0.1 - 3.9 |
| Bilgilendirme | En iyi uygulama önerileri | 0.0 |

### 5.2 Olasılık Değerlendirmesi

| Seviye | Açıklama |
|--------|----------|
| Yüksek | Saldırgan kolayca exploit edebilir |
| Orta | Belirli koşullar gerektirir |
| Düşük | Karmaşık saldırı gerektirir |

---

## 6. Test Takvimi

### 6.1 Faz 1: Hazırlık (1 Hafta)

| Görev | Süre | Sorumlu |
|-------|------|---------|
| Test ortamı kurulumu | 2 gün | Pentest Ekibi |
| Araç yapılandırması | 1 gün | Pentest Ekibi |
| Kapsam doğrulama | 1 gün | Proje Yöneticisi |
| İletişim planı | 1 gün | Güvenlik Lideri |

### 6.2 Faz 2: Keşif ve Tarama (1 Hafta)

| Görev | Süre | Sorumlu |
|-------|------|---------|
| Kaynak kod incelemesi | 3 gün | Pentest Ekibi |
| Otomatik tarama | 2 gün | Pentest Ekibi |
| Mimari analizi | 2 gün | Güvenlik Mimarı |

### 6.3 Faz 3: Güvenlik Açığı Analizi (2 Hafta)

| Görev | Süre | Sorumlu |
|-------|------|---------|
| Kriptografi testleri | 3 gün | Kripto Uzmanı |
| İletişim testleri | 2 gün | Ağ Güvenliği |
| RASP testleri | 3 gün | Uygulama Güvenliği |
| HSM testleri | 2 gün | HSM Uzmanı |

### 6.4 Faz 4: Exploitation (1 Hafta)

| Görev | Süre | Sorumlu |
|-------|------|---------|
| Manuel exploitation | 3 gün | Senior Pentester |
| PoC geliştirme | 2 gün | Pentest Ekibi |
| Etki analizi | 2 gün | Güvenlik Analisti |

### 6.5 Faz 5: Raporlama (1 Hafta)

| Görev | Süre | Sorumlu |
|-------|------|---------|
| Teknik rapor | 3 gün | Pentest Ekibi |
| Yönetici özeti | 1 gün | Güvenlik Lideri |
| Sunum hazırlığı | 1 gün | Tüm Ekip |
| İyileştirme önerileri | 2 gün | Güvenlik Mimarı |

---

## 7. Raporlama Formatı

### 7.1 Güvenlik Açığı Rapor Şablonu

```markdown
## Güvenlik Açığı: [ID] - [Başlık]

### Özet
[Açıklama]

### Ciddiyet
[Kritik/Yüksek/Orta/Düşük]

### CVSS Skoru
[X.X]

### Etkilenen Bileşenler
- [Bileşen 1]
- [Bileşen 2]

### Teknik Detaylar
[Detaylı açıklama]

### Proof of Concept
[PoC kodu veya adımlar]

### Etki Analizi
[İş etkisi]

### Önerilen Çözüm
[İyileştirme adımları]

### Referanslar
- [CWE-XXX]
- [OWASP ID]
```

### 7.2 Final Rapor İçeriği

1. Yönetici Özeti
2. Kapsam ve Metodoloji
3. Bulgular Özeti
4. Detaylı Güvenlik Açıkları
5. Risk Değerlendirmesi
6. İyileştirme Önerileri
7. Teknik Ekler

---

## 8. Test Başarı Kriterleri

### 8.1 Kabul Kriterleri

| Kriter | Hedef |
|--------|-------|
| Kritik güvenlik açığı | 0 |
| Yüksek güvenlik açığı | ≤ 2 (çözülmüş) |
| Orta güvenlik açığı | ≤ 5 |
| Düşük güvenlik açığı | ≤ 10 |

### 8.2 Test Kapsamı

| Alan | Minimum Kapsam |
|------|----------------|
| Kod kapsamı | %80 |
| OWASP kontrolleri | %100 |
| Kriptografi testleri | %100 |
| RASP testleri | %90 |

---

## 9. Gizlilik ve Yasal

### 9.1 Gizlilik
- Tüm test sonuçları gizlidir
- Üçüncü taraflarla paylaşılamaz
- Test bitiminde hassas veriler imha edilecek

### 9.2 Kapsam Kısıtlamaları
- Yalnızca belirlenen sistemler test edilecek
- DoS testleri yalnızca test ortamında
- Veri değişikliği yapılmayacak

### 9.3 İletişim
- Kritik bulgular derhal bildirilecek
- Günlük durum raporları
- Haftalık toplantılar

---

## 10. Sonuç

Bu penetrasyon testi planı, Car Maintenance Manager uygulamasının güvenlik durumunun kapsamlı bir değerlendirmesini sağlayacaktır. Test sonuçları, uygulamanın güvenlik seviyesini artırmak için kullanılacaktır.

---

*Hazırlayan: Güvenlik Ekibi*  
*Onaylayan: Proje Yöneticisi*  
*Son Güncelleme: 7 Aralık 2025*
