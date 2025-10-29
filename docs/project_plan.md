# GitHub Project Plan - Car Maintenance Manager (Secure Edition)

## 📋 Proje Bilgileri

**Proje Adı**: Car Maintenance Manager - Güvenli Programlama Edition  
**Repository**: cen429-2025-2026-35-mehmetali-gumusler-cpp  
**Başlangıç Tarihi**: 20 Ekim 2025  
**Bitiş Tarihi**: 7 Kasım 2025  
**Takım Üyesi Sayısı**: 5 kişi

---

## 🎯 Proje Hedefleri

1. **Güvenlik**: Mevcut kodun güvenlik açıklarını tespit et ve düzelt
2. **Kod Kalitesi**: SOLID prensipleri ve clean code uygula
3. **Dokümantasyon**: Kapsamlı güvenlik ve geliştirici dokümantasyonu
4. **Test Coverage**: Minimum %80 code coverage
5. **Production Ready**: Güvenli, ölçeklenebilir ve bakımı kolay sistem

---

## 👥 Takım ve Roller

| Kişi | Rol | Görevler |
|------|-----|----------|
| **Kişi-1** | Proje Yöneticisi + Güvenlik Analisti | Proje planı, güvenlik analizi, tehdit modelleme |
| **Kişi-2** | Backend Developer + Security Engineer | Input validation, error handling, güvenli fonksiyonlar |
| **Kişi-3** | Database Engineer + Auth Specialist | Şifre hashleme, SQL injection koruması, session yönetimi |
| **Kişi-4** | Code Quality Engineer + Tester | SOLID, clean code, unit tests, code coverage |
| **Kişi-5** | DevOps + Documentation Lead | CI/CD, dokümantasyon, final review |

---

## 📅 MILESTONE PLANI

### **Milestone 1: Güvenlik Analizi ve Planlama** (20-22 Ekim)
- [ ] GitHub Project Board oluşturma
- [ ] Güvenlik açıkları tespiti
- [ ] Tehdit modelleme (STRIDE)
- [ ] Risk değerlendirmesi
- [ ] İş paketleri tanımlama

**Deliverable**: `docs/security_analysis.md`

---

### **Milestone 2: Input Validation ve Error Handling** (23-25 Ekim)
- [ ] scanf() → güvenli alternatifler (fgets, scanf_s)
- [ ] String validation (uzunluk, format, special chars)
- [ ] Numeric validation (range check, overflow)
- [ ] Error handling (try-catch, NULL checks)
- [ ] Buffer overflow koruması

**Deliverable**: Güvenli input fonksiyonları

---

### **Milestone 3: Authentication ve Authorization** (26-28 Ekim)
- [ ] Şifre hashleme (bcrypt/SHA-256)
- [ ] Password complexity gereksinimleri
- [ ] Brute force attack koruması
- [ ] Session management
- [ ] SQL injection koruması (zaten var, test et)

**Deliverable**: Güvenli authentication sistemi

---

### **Milestone 4: Kod Kalitesi ve Refactoring** (29-31 Ekim)
- [ ] SOLID prensipleri uygulama
- [ ] Magic numbers eliminasyonu
- [ ] Code smells temizleme
- [ ] Memory leak kontrolü
- [ ] Static code analysis (cppcheck, clang-tidy)

**Deliverable**: Refactored, temiz kod

---

### **Milestone 5: Testing ve Documentation** (1-3 Kasım)
- [ ] Unit tests (Google Test)
- [ ] Integration tests
- [ ] Security tests
- [ ] Code coverage raporu
- [ ] Doxygen dokümantasyonu

**Deliverable**: Test suite + dokümantasyon

---

### **Milestone 6: Final Review ve Deployment** (4-7 Kasım)
- [ ] Code review
- [ ] Security audit
- [ ] Performance testing
- [ ] README ve wiki güncellemesi
- [ ] Final presentation hazırlığı

**Deliverable**: Production-ready sistem

---

## 📦 İŞ PAKETLERİ (ISSUES)

### **Epic 1: Güvenlik (Security)**

#### Issue #1: Şifre Güvenliği
- **Öncelik**: 🔴 Critical
- **Atanan**: Kişi-3
- **Etiket**: `security`, `authentication`
- **Açıklama**: 
  - Düz metin şifreleri hashleme
  - bcrypt veya SHA-256 implementasyonu
  - Password complexity validation
  - Salt kullanımı
- **Kabul Kriteri**: Şifreler hash'lenmiş olarak saklanmalı

#### Issue #2: Input Validation
- **Öncelik**: 🔴 Critical
- **Atanan**: Kişi-2
- **Etiket**: `security`, `input-validation`
- **Açıklama**:
  - scanf() yerine güvenli alternatifler
  - Buffer overflow koruması
  - String length validation
  - Numeric range validation
- **Kabul Kriteri**: Tüm user input'lar validate edilmeli

#### Issue #3: SQL Injection Test
- **Öncelik**: 🟡 High
- **Atanan**: Kişi-3
- **Etiket**: `security`, `database`
- **Açıklama**:
  - Prepared statements test
  - SQL injection saldırı senaryoları
  - Input sanitization
- **Kabul Kriteri**: SQL injection saldırıları engellenmiş olmalı

#### Issue #4: Authentication Brute Force Koruması
- **Öncelik**: 🟡 High
- **Atanan**: Kişi-3
- **Etiket**: `security`, `authentication`
- **Açıklama**:
  - Login attempt counter
  - Rate limiting
  - Temporary account lock
  - CAPTCHA benzeri koruma
- **Kabul Kriteri**: 5 başarısız denemeden sonra hesap kilitlenmeli

---

### **Epic 2: Kod Kalitesi (Code Quality)**

#### Issue #5: SOLID Prensipleri
- **Öncelik**: 🟢 Medium
- **Atanan**: Kişi-4
- **Etiket**: `code-quality`, `refactoring`
- **Açıklama**:
  - Single Responsibility uygula
  - Büyük fonksiyonları böl
  - Interface segregation
- **Kabul Kriteri**: Her class/function tek sorumluluk

#### Issue #6: Error Handling
- **Öncelik**: 🟡 High
- **Atanan**: Kişi-2
- **Etiket**: `code-quality`, `error-handling`
- **Açıklama**:
  - NULL pointer checks
  - Return value validation
  - Custom exception classes
  - User-friendly error messages
- **Kabul Kriteri**: Tüm hata durumları handle edilmiş

#### Issue #7: Memory Management
- **Öncelik**: 🟢 Medium
- **Atanan**: Kişi-2
- **Etiket**: `code-quality`, `memory`
- **Açıklama**:
  - Memory leak kontrolü
  - Smart pointers kullanımı
  - RAII pattern
  - Valgrind test
- **Kabul Kriteri**: Memory leak yok

---

### **Epic 3: Testing**

#### Issue #8: Unit Tests
- **Öncelik**: 🟡 High
- **Atanan**: Kişi-4
- **Etiket**: `testing`, `unit-test`
- **Açıklama**:
  - Google Test framework
  - Kritik fonksiyonlar için testler
  - Mock objects
- **Kabul Kriteri**: %80+ code coverage

#### Issue #9: Security Tests
- **Öncelik**: 🔴 Critical
- **Atanan**: Kişi-1, Kişi-3
- **Etiket**: `testing`, `security`
- **Açıklama**:
  - SQL injection tests
  - Buffer overflow tests
  - Authentication bypass tests
  - XSS tests (eğer web varsa)
- **Kabul Kriteri**: Tüm security testler pass

---

### **Epic 4: Dokümantasyon**

#### Issue #10: Security Analysis Dokümantasyonu
- **Öncelik**: 🔴 Critical
- **Atanan**: Kişi-1
- **Etiket**: `documentation`, `security`
- **Açıklama**:
  - Güvenlik açıkları listesi
  - Tehdit modelleme (STRIDE)
  - Risk assessment
- **Kabul Kriteri**: `docs/security_analysis.md` tamamlanmış

#### Issue #11: Doxygen Dokümantasyonu
- **Öncelik**: 🟢 Medium
- **Atanan**: Kişi-5
- **Etiket**: `documentation`
- **Açıklama**:
  - Tüm fonksiyonlar için Doxygen comments
  - @param, @return, @brief
  - API dokümantasyonu
- **Kabul Kriteri**: %100 documentation coverage

---

## 🏷️ ETIKETLER (LABELS)

| Etiket | Renk | Açıklama |
|--------|------|----------|
| `security` | 🔴 Red | Güvenlik ile ilgili |
| `critical` | 🔴 Red | Kritik öncelik |
| `high` | 🟡 Orange | Yüksek öncelik |
| `medium` | 🟢 Green | Orta öncelik |
| `low` | 🔵 Blue | Düşük öncelik |
| `bug` | 🔴 Red | Hata düzeltme |
| `enhancement` | 🟢 Green | Yeni özellik |
| `documentation` | 📘 Blue | Dokümantasyon |
| `testing` | 🧪 Purple | Test ile ilgili |
| `code-quality` | ⚡ Yellow | Kod kalitesi |
| `refactoring` | 🔧 Grey | Refactoring |
| `authentication` | 🔐 Dark Blue | Kimlik doğrulama |
| `database` | 💾 Teal | Veritabanı |
| `input-validation` | ✅ Green | Input kontrolü |

---

## 📊 PROJE TAKVİMİ (GANTT)

```
Hafta 1 (20-26 Ekim):
├─ Güvenlik Analizi          [Kişi-1] ████████░░░░░░░░ (50%)
├─ Input Validation          [Kişi-2] ░░░░░░░░████████ (100%)
├─ Şifre Hashleme           [Kişi-3] ░░░░░░░░████████ (100%)
└─ Proje Setup              [Kişi-5] ████████░░░░░░░░ (50%)

Hafta 2 (27 Ekim - 2 Kasım):
├─ Error Handling           [Kişi-2] ░░░░░░░░████████
├─ SOLID Refactoring        [Kişi-4] ░░░░░░░░████████
├─ Unit Tests               [Kişi-4] ░░░░████████████
└─ SQL Security Tests       [Kişi-3] ░░░░░░░░████████

Hafta 3 (3-7 Kasım):
├─ Integration Tests        [Kişi-4] ░░░░░░░░████████
├─ Documentation            [Kişi-5] ████████████████
├─ Code Review              [Tümü]   ░░░░░░░░████████
└─ Final Presentation       [Tümü]   ░░░░░░░░░░░░████
```

---

## ✅ KABUL KRİTERLERİ (DEFINITION OF DONE)

Her issue için:
- [ ] Kod yazıldı ve test edildi
- [ ] Code review yapıldı (min 1 kişi)
- [ ] Unit testler yazıldı ve geçiyor
- [ ] Dokümantasyon güncellendi
- [ ] Security check yapıldı
- [ ] CI/CD pipeline'da hata yok
- [ ] Main branch'e merge edildi

---

## 🔄 DAILY STANDUP (Günlük Durum)

Her gün saat 10:00'da (opsiyonel):
1. **Dün ne yaptım?**
2. **Bugün ne yapacağım?**
3. **Engel var mı?**

GitHub Discussions veya Discord üzerinden

---

## 📈 İLERLEME TAKİBİ

- **Sprint Duration**: 1 hafta
- **Review Meeting**: Her Cuma 14:00
- **Retrospective**: Her Sprint sonunda

### KPI'lar:
- Code Coverage: >80%
- Security Issues: 0 critical, <3 high
- Code Quality Score: >8/10
- Documentation Coverage: >90%

---

## 🚀 DEPLOYMENT PLANI

### Staging:
- Test ortamında full test
- Security scan (OWASP ZAP, Burp Suite)
- Performance test

### Production:
- Backup strategy
- Rollback plan
- Monitoring setup

---

## 📞 İLETİŞİM ve ARAÇLAR

- **Repository**: GitHub
- **Project Board**: GitHub Projects
- **Communication**: Discord/Slack
- **Documentation**: GitHub Wiki + Markdown
- **CI/CD**: GitHub Actions (opsiyonel)

---

**Not**: Bu plan ders sorumlusuna sunulacak ve onaylanacaktır.

**Hazırlayan**: Kişi-1 (Proje Yöneticisi)  
**Tarih**: 20 Ekim 2025  
**Versiyon**: 1.0
