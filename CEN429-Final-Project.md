# Recep Tayyip Erdoğan Üniversitesi  
**Mühendisli ve Mimarlık Fakültesi**  
**Bilgisayar Mühendisliği Bölümü**

## CEN429 Güvenli Programlama – Dönem Projesi  
**Güz Dönemi, 2025-2026**  
**Ders Sorumlusu:** Dr. Öğr. Üyesi Uğur CORUH  
**İletişim Bilgileri:** ugur.coruh@erdogan.edu.tr  
**Yayın Tarihi:** 04.10.2025  
**Vize Rapor Teslimi:** 07.11.2025  
**Final Rapor Teslimi:** 02.02.2026

Aşağıdaki proje gereksinimlerini, proje planına uygun şekilde tamamlayın ve açıklama bölümünde verilen formatta ekleyin. Projenizi, son teslim tarihine kadar sınıfın ilgili ödev bölümüne yüklemeyi unutmayın. Değerlendirme, Microsoft Teams'de yer alan rubrik üzerinden yapılacaktır.

---

## Proje Yönergeleri
Proje yönergeleri bu doküman ile birlikte aşağıdaki bağlantıda belirtilmiştir ve bu projelerin geçmiş çalışmalardan farkı, **güvenlik odaklı yaklaşımla** yapılacak olmalarıdır.

- https://ucoruh.github.io/ce205-data-structures/project-guide/#project-setup

### Proje Rapor ve Sunum Şablonları
Proje raporu ve sunum şablonlarını aşağıdaki bağlantılardan temin edebilirsiniz:

- https://github.com/rteu-ceng/rteu-ceng-project-homework-report-template

### Takım ve Proje Seçim Excel Dosyası
Takım ve proje seçimleri için Excel dosyasına aşağıdaki bağlantıdan ulaşabilirsiniz:

- https://docs.google.com/spreadsheets/d/1Xq5zK7gOB42qqV9v-G2Ta6tXYDJpKMX-/edit?usp=sharing&ouid=108180518002812897963&rtpof=true&sd=true

---

## Güvenli Programlama Dersi – Dönem Projesi Gereksinimleri (Checklist)

Bu projede, öğrenciler seçtikleri bir konuyu temel alarak, aşağıda belirtilen güvenlik önlemlerini uygulayacak şekilde bir **C++ Konsol Uygulaması** geliştireceklerdir. Uygulama, **Dinamik Kütüphane (DLL)** kullanarak geliştirilecek ve projeye, güvenlik standartlarına uygun güvenlik yöntemleri entegre edilecektir. Proje, bir sertifikasyon sürecinden geçiyormuş gibi tasarlanmalı ve güvenlik standartlarına uygun şekilde tamamlanmalıdır.

Her takım maksimum **4 kişiden** oluşacaktır, ancak projeyi tek başınıza da yapabilirsiniz. Projeye başlamadan önce **GitHub üzerinde bir proje planı** oluşturmanız ve bu plana **iş paketlerini, çıktılarını ve takvimini** eklemeniz gerekmektedir. Proje planının **onaylanması zorunludur**.

### 1. Geliştirme Ortamı Güvenliği
- **Yazılım Geliştirme Akışı ve Değişiklik Yönetimi:**
  - **Süreç 1:** Yapılandırmanın temelini oluşturun ve tüm paydaşlardan gereksinimleri toplayın.
  - **Süreç 2:** Değişiklik sürecini başlatın.
  - **Süreç 3:** Değişikliği sınıflandırın ve geliştirmeye başlamadan önce yapılması gereken görevleri kontrol edin.
  - **Süreç 4:** Değişikliği onaylayın ve zamanlayın.
  - **Süreç 6:** Değişikliği yayınlayın.
  - **Süreç 7:** Değişikliği doğrulayın ve gözden geçirin.
- **Yazılım Geliştirme Ortamları ve Kaynak Kod Versiyon Kontrol Sistemi:** GIT kullanarak geliştirme ortamını güvence altına alın ve doğru sürüm kontrolü sağlayın.
- **Geliştirme Bilgisayarları ve Sunucu Odası Güvenliği:** Geliştirme donanımının ve kaynak kod sunucusunun güvenliği sağlanmalıdır.

### 2. Kullanım Anında Veri Güvenliği
- **Çalışma Zamanı Uygulama Veri Güvenliği:** Bellekte kullanılan verilerin şifrelenmesi ve güvenli bir şekilde silinmesi sağlanmalıdır.

### 3. İletim Sırasındaki Veri Güvenliği
- **Taşıma Sırasındaki Veri Güvenliği Yöntemleri:**
  - **Oturum Anahtarı:** Şifrelenmiş oturum anahtarları kullanılmalıdır.
  - **Cihaz Bağlantısı ve Sürüm Bağlantısı:** Uygulamanın yalnızca belirli cihazlar ve sürümlerde çalışması sağlanmalıdır.
  - **Gizli Veri (Confidential Payload):** Taşınan veriler şifrelenmelidir.
  - **Bütünlük Kontrolü ve Kimlik Doğrulama:** Verilerin doğruluğu ve kaynağı kontrol edilmelidir.
- **Sunucu İletişimi:**
  - **Sunucu Doğrulama Kodu:** Sunucu tarafında dijital imza doğrulaması yapılmalıdır.
  - **Oturum Anahtarı Şifreleme:** Oturum anahtarlarının şifrelenerek iletilmesi sağlanmalıdır.

### 4. Depolanan Veri Güvenliği
- **Depolanan Verilerin Güvenliği Yöntemleri:**
  - **Whitebox Kriptografi:**
    - Whitebox AES ve Whitebox DES kullanarak hassas verilerin şifrelenmesi.
- **Dosya depolama için birden çok şifreleme kullanmalıdır.**

### 5. Statik Varlıkların Korunması
- Gizli anahtarlar, hash değerleri, kaynak kodları ve kaynaklar **şifreleme** ve **erişim kontrolleri** ile korunmalıdır.

### 6. Dinamik Varlıkların Korunması
- Cihaz veya uygulama parmak izleri, oturum verileri ve dinamik anahtarlar **şifrelenmelidir**.

### 7. Varlık Yönetimi
- Her varlık için aşağıdaki özellikler belirlenmeli ve dokümante edilmelidir:
  - **Adı**
  - **Açıklaması**
  - **Konumu** (ör. veritabanı, tablo, sütun)
  - **Kaynağı**
  - **Boyutu**
  - **Oluşturulma Zamanı**
  - **Silinme Zamanı**
  - **Varsayılan Değeri**
  - **Varlık Koruma Şeması** (Gizlilik, Bütünlük, Kimlik Doğrulama)

### 8. Arayüz Tanımları ve Korunması
- Tüm uygulama arayüzleri uygun **erişim kontrolleri** ve **kimlik doğrulama** mekanizmaları ile korunmalıdır.

### 9. Kod Sertleştirme
- **Native C/C++** için aşağıdaki teknikleri uygulayın:
  - **Opaque Loops:** Karmaşık döngüler ile kod analizi zorlaştırılmalı.
  - **Fonksiyon İsimleri, Dosya İsimleri, Statik Stringler ve Aritmetik İşlemlerin Gizlenmesi.**
  - **Opaque Boolean Değişkenleri** ve **Fonksiyon Boolean Geri Dönüş Kodları.**
  - **Fonksiyon Parametrelerinin Gizlenmesi.**
  - **Harici Standart Kütüphane Fonksiyonlarını Çağırmamak.**
  - **Sahte İşlemler, Sahte Ölüm Dallar, Sahte Fonksiyon Parametreleri.**
  - **Kontrol Akışı Gizleme** ve **Rastgele Çıkış Noktaları.**
  - Yayın sürümünde **loglama kapatılmalıdır**.

### 10. RASP (Runtime Application Self-Protection)
- **Native C/C++** tarafında şu önlemler alınmalıdır:
  - Çalışma Zamanı Kod Bloğu Kontrolü (**Checksum Verification**).
  - Çağıran Uygulama Hash ve İmza Doğrulaması.
  - Güvensiz Cihaz Tespiti ve sistem dosyaları ile ilgili kontroller.
  - **HOOK** saldırı tespiti.
  - **Hata Ayıklayıcı Tespiti** ve eklenmesini engelleme.
  - **Tamper Tespiti:** Müdahale girişimlerini tespit edin ve yanıt verin.
  - **Kontrol Akışı Sayacı Kontrolü:** Kontrol akışı bütünlüğünü sağlamak için mekanizmalar uygulayın.

### 11. Bellek Koruması
- **Clang SafeStack** veya benzeri teknolojiler ile bellek erişimlerini koruma.
- Bellekteki hassas veriler kullanım sonrası **güvenli şekilde temizlenmelidir**.

### 12. Sertifikalar ve Şifreleme Yöntemleri
- **SSL/TLS** ile güvenli iletişim sağlanmalı.
- **Sertifika Pinning** ve **Karşılıklı Kimlik Doğrulama** uygulanmalıdır.

### 13. Güvenlik Sertifikasyonu ve Penetrasyon Testi Planları
- Güvenlik sertifikasyonu için dokümantasyon hazırlanmalı (ör. **ETSI, EMV, GSMA**).
- Güvenlik açıklarını belirlemek için bir **Penetrasyon Testi Planı** oluşturulmalıdır.

### 14. İkili Uygulama Koruması
- **Tespit:**
  - Checksum doğrulaması, anti-debug mekanizmaları ve güvensiz cihaz tespiti.
  - Emulator kullanımını tespit edin ve önleyin.
- **Savunma:**
  - Kontrol akışı gizleme, string/kaynak şifreleme ve çağrı gizleme.
- **Caydırma:**
  - Onarma mekanizmaları, saldırıya özel yanıtlar ve kapanma prosedürleri (ör. `exit`, `fail`).

### 15. OWASP Standartlarının Uygulanması
- İlgili OWASP standartlarına uygunluk sağlanmalıdır.

---

## Proje Yönergeleri (Detay)
- **Proje Planı:** Projenize başlamadan proje planı oluşturup **Github**’a bu proje planı girilmelidir ve buradan takibi yapılmalıdır. Proje planını dersin sorumlusuna onaylatmayı unutmayın.
- **Programlama Dili:** **C++ ve SQLite** ve **SoftHSM** entegrasyonu ile dinamik kütüphane (**DLL**) kullanımı.
- **Dokümantasyon:** Proje kurulumu, kod açıklamaları ve güvenlik önlemlerini detaylandıran bir dokümantasyon sunulmalıdır.
- **Birim Testi:** Her bileşenin doğruluğunu ve güvenliğini sağlamak için **birim testleri** geliştirilmeli.
- **Rapor Teslimi:** Proje, uygulanan güvenlik tekniklerini ve test sonuçlarını içeren **detaylı bir raporla** teslim edilmelidir. Sağlanan rapor şablonu kullanılmalıdır.

---

## 3.1 VİZE RUBRİĞİ (%40)

| Değerlendirme Kriterleri | ÖÇ | Ağırlık | Mükemmel (5) | İyi (4) | Orta (3) | Zayıf (2) | Kanıt Yok (1) |
|---|---|---:|---|---|---|---|---|
| **GÜVENLİK ANALİZİ**<br/>• Güvenlik açıklarının tespiti<br/>• Tehdit modelleme<br/>• Risk değerlendirme | ÖÇ.1 | %15 | Tüm güvenlik açıkları tespit edilmiş, tehdit modeli eksiksiz | Küçük eksikler var | Önemli eksikler var | Çok az analiz yapılmış | Analiz yok |
| **VERİ GÜVENLİĞİ**<br/>• Kullanımda veri güvenliği<br/>• İletimde veri güvenliği<br/>• Depolamada veri güvenliği | ÖÇ.2 | %20 | Tüm veri durumları için güvenlik sağlanmış | Küçük hatalar | Büyük hatalar | Temel hatalar | Uygulama yok |
| **KOD SERTLEŞTİRME (C/C++)**<br/>• Kontrol akışı gizleme<br/>• String/fonksiyon gizleme<br/>• Bellek koruması | ÖÇ.3 | %20 | Kod sertleştirme teknikleri eksiksiz uygulanmış | Küçük sorunlar | Büyük sorunlar | Çok az uygulama | Uygulama yok |
| **RASP TEKNİKLERİ**<br/>• Checksum doğrulama<br/>• Anti-debug mekanizmaları<br/>• Tamper tespiti | ÖÇ.3 | %15 | RASP teknikleri tam çalışıyor | Küçük hatalar | Büyük hatalar | Temel hatalar | Uygulama yok |
| **PROJE YÖNETİMİ**<br/>• GitHub proje planı<br/>• İş paketleri ve takvim<br/>• Takım çalışması | ÖÇ.5 | %20 | GitHub'da organize, plan eksiksiz | Küçük eksikler | Büyük eksikler | Plan yetersiz | Plan yok |
| **ARA RAPOR**<br/>• Güvenlik gereksinimlerinin dokümantasyonu<br/>• İlerleme raporu | ÖÇ.7 | %10 | Rapor kapsamlı ve detaylı | Küçük eksikler | Büyük eksikler | Çok eksik | Rapor yok |

**Vize Toplam:** %40

---

## 3.2 FİNAL RUBRİĞİ (%60)

| Değerlendirme Kriterleri | ÖÇ | Ağırlık | Mükemmel (5) | İyi (4) | Orta (3) | Zayıf (2) | Kanıt Yok (1) |
|---|---|---:|---|---|---|---|---|
| **KRİPTOGRAFİ UYGULAMASI**<br/>• AES/RSA şifreleme<br/>• Whitebox kriptografi<br/>• Dijital imza/HMAC | ÖÇ.2 | %15 | Şifreleme tam çalışıyor, whitebox uygulanmış | Küçük hatalar | Büyük hatalar | Temel hatalar | Uygulama yok |
| **GÜVENLİ İLETİŞİM**<br/>• SSL/TLS implementasyonu<br/>• Sertifika pinning<br/>• Oturum anahtarı yönetimi | ÖÇ.4 | %10 | Güvenli iletişim tam sağlanmış | Küçük sorunlar | Büyük sorunlar | Temel sorunlar | Uygulama yok |
| **VARLIK YÖNETİMİ**<br/>• Statik varlıkların korunması<br/>• Dinamik varlıkların korunması<br/>• Varlık dokümantasyonu | ÖÇ.5 | %10 | Tüm varlıklar korunmuş ve dokümante edilmiş | Küçük eksikler | Büyük eksikler | Çok eksik | Yönetim yok |
| **İKİLİ UYGULAMA KORUMALARI**<br/>• Tespit mekanizmaları<br/>• Savunma stratejileri<br/>• Caydırma yöntemleri | ÖÇ.3 | %15 | Tam koruma sağlanmış | Küçük açıklar | Büyük açıklar | Temel koruma | Koruma yok |
| **GÜVENLİK TESTİ**<br/>• Penetrasyon testi planı<br/>• Güvenlik açığı değerlendirmesi<br/>• Test sonuçları | ÖÇ.6 | %15 | Test planı eksiksiz, tüm açıklar bulunmuş | Küçük eksikler | Büyük eksikler | Yetersiz test | Test yok |
| **GÜVENLİK STANDARTLARI**<br/>• ETSI/EMV/FIPS uyumluluğu<br/>• OWASP standartları<br/>• Sertifikasyon hazırlığı | ÖÇ.7 | %10 | Tüm standartlara uygun | Küçük uyumsuzluklar | Büyük uyumsuzluklar | Çok az uyum | Uyum yok |
| **BİRİM TESTLERİ**<br/>• Güvenlik testleri<br/>• Kod kapsama oranı<br/>• SQLite/SoftHSM entegrasyonu | ÖÇ.6 | %15 | %100 kapsama, tüm testler başarılı | %80–99 kapsama | %60–79 kapsama | <%60 kapsama | Test yok |
| **FİNAL RAPOR VE SUNUM**<br/>• Teknik dokümantasyon<br/>• Güvenlik mimarisi<br/>• Sunum kalitesi | ÖÇ.7 | %10 | Rapor eksiksiz, sunum profesyonel | Küçük eksikler | Büyük eksikler | Çok eksik | Rapor/sunum yok |

**Final Toplam:** %60

---

## DEĞERLENDİRME FORMU

**Ders:** CEN429 – Güvenli Programlama  
**Dönem:** Güz 2025–2026  
**Öğretim Üyesi:** Dr. Öğr. Üyesi Uğur CORUH  

**Değerlendirme Türü:** ☐ Vize (%40) ☐ Final (%60)  
**Tarih:** _______________

### PROJE BİLGİLERİ
- **Proje Numarası:** ________________________________________________________
- **Proje Adı:** ______________________________________________________________
- **GitHub Repository URL:** _________________________________________________
- **DLL Kütüphanesi Konumu:** ________________________________________________

### TAKIM ÜYELERİ

| Öğrenci No | Öğrenci Adı ve Soyadı | İmza |
|---|---|---|
|  |  |  |
|  |  |  |
|  |  |  |
|  |  |  |

---

> Bu Markdown dosyası, orijinal dokümanın yapısını ve içeriğini birebir koruyacak şekilde düzenlenmiştir.
