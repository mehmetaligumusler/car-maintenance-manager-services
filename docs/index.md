# 🚗 Car Maintenance Manager Services Application

<p align="center">
  <img src="assets/logo.png" alt="Car Maintenance Logo" width="200"/>
</p>

<p align="center">
  <strong>Araç Bakım Kayıtlarını Yönetmek İçin Kapsamlı C/C++ Uygulaması</strong>
</p>

<p align="center">
  <img src="assets/badge-ubuntu.svg" alt="Ubuntu"/>
  <img src="assets/badge-macos.svg" alt="macOS"/>
  <img src="assets/badge-windows.svg" alt="Windows"/>
</p>

---

## 📑 İçindekiler

- [Genel Bakış](#-genel-bakış)
- [Proje Versiyonları](#-proje-versiyonları)
- [Özellikler](#-özellikler)
- [Dosya Yapısı](#-dosya-yapısı)
- [Teknolojiler ve Bağımlılıklar](#-teknolojiler-ve-bağımlılıklar)
- [Kurulum](#-kurulum)
- [Kullanım](#-kullanım)
- [Menü Yapısı](#-menü-yapısı)
- [Veritabanı Yapısı](#-veritabanı-yapısı)
- [Build ve Test](#-build-ve-test)
- [Kod Kalitesi ve Kapsama](#-kod-kalitesi-ve-kapsama)
- [Önemli Uyarılar](#️-önemli-uyarılar)
- [Güvenlik Notları](#-güvenlik-notları)
- [Katkıda Bulunanlar](#-katkıda-bulunanlar)
- [Lisans](#-lisans)

---

## 🎯 Genel Bakış

**Car Maintenance Manager**, araç sahiplerinin bakım kayıtlarını, masraflarını, yakıt tüketimini ve tanılama bilgilerini sistematik bir şekilde yönetmelerine olanak tanıyan kapsamlı bir masaüstü uygulamasıdır.

Proje, **C/C++** programlama dilleri ile geliştirilmiş olup, **CMake** build sistemi kullanmaktadır. Windows, Linux ve macOS platformlarında çalışabilir.

### Ana Hedefler:

- 📝 Araç servis geçmişini detaylı şekilde kaydetmek
- ⏰ Zamanında bakım için akıllı hatırlatıcılar oluşturmak
- 💰 Tüm araç masraflarını kategorize ederek takip etmek
- ⛽ Yakıt verimliliğini analiz etmek ve raporlamak
- 🔧 Araç tanılama ve hata kodlarını yönetmek
- 🔩 Araç parçalarının durumunu izlemek

---

## 🔄 Proje Versiyonları

Bu projede **iki farklı versiyon** bulunmaktadır:

### 1️⃣ **Karmaşık Versiyon (Complex - Eski)** - Version 1.0

**Dosyalar:** `*_complex.cpp`, `carmaintenance.h`, `carmaintenanceapp.cpp`

**Kullanılan İleri Seviye Algoritmalar:**

- 🌳 **B+ Tree** - Servis kayıtlarını hızlı arama/ekleme/silme için
- ⛰️ **Min Heap** - Hatırlatıcıları öncelik sırasına göre yönetmek için
- 🔗 **Linked List** - Masraf kayıtlarını dinamik olarak saklamak için
- 🗜️ **Huffman Encoding/Decoding** - Veri sıkıştırma için
- 🔍 **KMP (Knuth-Morris-Pratt) Algorithm** - Hızlı string arama için
- ⚡ **XOR Linked List** - Bellek tasarruflu parça geçmişi için
- 🧮 **Sparse Matrix** - Masraf hesaplamaları için
- 🔄 **Stack & Queue** - Yakıt verimliliği hesaplamaları için
- 🕸️ **BFS/DFS & SCC Algorithms** - Bağlantılı parça analizi için

**Avantajları:**

- İleri düzey algoritma kullanımı
- Bellek optimizasyonu
- Hızlı veri erişimi
- Akademik değer

**Dezavantajları:**

- Karmaşık kod yapısı
- Bakım zorluğu
- Öğrenme eğrisi yüksek

### 2️⃣ **Basitleştirilmiş Versiyon (Simple - Yeni)** - Version 2.0

**Dosyalar:** `*_simple.cpp`, `carmaintenance_simple.h`, `carmaintenanceapp_simple.cpp`

**Kullanılan Teknolojiler:**

- 🗄️ **SQLite3** - İlişkisel veritabanı yönetimi
- 📊 **CRUD İşlemleri** - Basit Create, Read, Update, Delete operasyonları
- 🔐 **Prepared Statements** - SQL injection koruması

**Kaldırılan Karmaşık Yapılar:**

- ❌ Huffman encoding/decoding
- ❌ XOR Linked List
- ❌ KMP search algorithm
- ❌ Karmaşık hash fonksiyonları
- ❌ Binary dosya sıkıştırma

**Avantajları:**

- Temiz ve anlaşılır kod
- Kolay bakım
- Standart veritabanı kullanımı
- Daha az hata riski
- %50 daha az kod satırı

**Dezavantajları:**

- Daha az algoritma çeşitliliği
- SQLite'a bağımlılık

---

## ✨ Özellikler

### 1. 👤 **Kullanıcı Kimlik Doğrulama**

- Kullanıcı kaydı (Register)
- Giriş yapma (Login)
- Misafir modu (Guest Mode)
- Kullanıcı bazlı veri ayrımı

### 2. 📋 **Servis Geçmişi Yönetimi**

- Tüm araç servislerinin detaylı kaydı
- Servis kayıtlarını görüntüleme, düzenleme ve silme
- Servis türü, tarih, kilometre ve maliyet takibi
- B+ tree yapısı ile hızlı arama (Karmaşık versiyonda)

### 3. ⏰ **Bakım Hatırlatıcıları**

- Yaklaşan bakımlar için otomatik hatırlatıcılar
- Yağ değişimi, lastik rotasyonu gibi periyodik bakımlar
- Kilometre bazlı hatırlatıcılar
- Min heap ile öncelikli hatırlatıcı yönetimi (Karmaşık versiyonda)

### 4. 💰 **Masraf Kaydı**

- Tüm araç masraflarının kategorik takibi
- Masraf raporları ve toplamlar
- Aylık/yıllık masraf analizi
- Sparse matrix ile verimli hesaplama (Karmaşık versiyonda)

### 5. ⛽ **Yakıt Verimliliği Takibi**

- Yakıt tüketimi kayıtları
- Litre/100km hesaplamaları
- Maliyet analizi
- Stack/Queue ile veri yönetimi (Karmaşık versiyonda)

### 6. 🔧 **Tanılama Araçları**

- Hata kodu kayıtları
- Performans taraması
- Hata log analizi
- KMP algoritması ile hızlı arama (Karmaşık versiyonda)

### 7. 🔩 **Parça Durum Takibi**

- Araç parçalarının sağlık durumu izleme
- Parça değişim geçmişi
- Bağlantılı parça analizi
- SCC algoritması ile parça ilişkileri (Karmaşık versiyonda)

---

## 📁 Dosya Yapısı

```
cen429-2025-2026-12-mehmetali-gumusler-cpp/
│
├── 📄 CMakeLists.txt              # Ana CMake yapılandırma dosyası (Simple versiyon)
├── 📄 CMakeLists_old.txt          # Eski CMake dosyası (Complex versiyon - yedek)
├── 📄 CMakeLists_simple.txt       # Simple versiyon şablonu
├── 📄 README.md                   # Bu dosya
├── 📄 README_SIMPLE.md            # Basitleştirilmiş versiyon dokümantasyonu
├── 📄 PROJE_OZET.md              # Proje özet raporu
│
├── 🔧 BAT DOSYALARI (Windows Otomasyonu)
│   ├── 0-init-submodules.bat         # Git submodule başlatma
│   ├── 0-update-submodules.bat       # Git submodule güncelleme
│   ├── 1-configure-git-hooks.bat     # Git hooks yapılandırma
│   ├── 2-create-git-ignore.bat       # .gitignore oluşturma
│   ├── 3-install-package-manager.bat # Choco/Scoop kurulumu
│   ├── 4-install-windows-enviroment.bat # Windows gerekli uygulamalar
│   ├── 5-format-code.bat             # Kod formatlama (AStyle)
│   ├── 6_download_plantuml.bat       # PlantUML indirme
│   ├── 7-build-app-windows.bat       # Windows'ta build/test/package
│   ├── 7-build-doc-windows.bat       # Dokümantasyon oluşturma
│   ├── 8-build-test-windows.bat      # Sadece test çalıştırma
│   ├── 9-clean-configure-app-windows.bat # VS projesi oluşturma
│   ├── 9-clean-project.bat           # Proje temizleme
│   ├── build_simple_app.bat          # Simple versiyon build
│   ├── install_sqlite.bat            # SQLite kurulum yardımcısı
│   └── delete_desktop_ini.bat        # Desktop.ini temizleme
│
├── 🐧 SHELL SCRIPTLERI (Linux/WSL)
│   ├── 4-install-wsl-environment.sh  # WSL ortam kurulumu
│   ├── 7-build-app-linux.sh          # Linux'ta build/test/package
│   └── delete_desktop_ini.sh         # Desktop.ini temizleme
│
├── 📂 src/                        # KAYNAK KOD KLASÖRÜ
│   ├── carmaintenance/            # Ana kütüphane
│   │   ├── header/
│   │   │   ├── carmaintenance_simple.h      # ✅ Simple versiyon header
│   │   │   ├── carmaintenance.h             # ❌ Complex versiyon header
│   │   │   └── password_utils.h             # Şifre yardımcıları
│   │   │
│   │   └── src/
│   │       ├── 📌 SIMPLE VERSIYON (SQLite Tabanlı)
│   │       ├── database.cpp                       # Veritabanı başlatma
│   │       ├── user_authentication_simple.cpp     # Kullanıcı kimlik doğrulama
│   │       ├── service_history_simple.cpp         # Servis geçmişi
│   │       ├── maintenance_reminders_simple.cpp   # Hatırlatıcılar
│   │       ├── expense_logging_simple.cpp         # Masraf kaydı
│   │       ├── fuel_efficiency_simple.cpp         # Yakıt verimliliği
│   │       ├── diagnostic_tool_simple.cpp         # Tanılama araçları
│   │       ├── component_status_simple.cpp        # Parça durumu
│   │       ├── carmaintenancemenu_simple.cpp      # Menü sistemi
│   │       │
│   │       └── 📌 COMPLEX VERSIYON (Algoritma Tabanlı)
│   │           ├── user_authentication.cpp        # Huffman ile şifreleme
│   │           ├── service_history.cpp            # B+ Tree ile kayıt
│   │           ├── maintenance_reminders.cpp      # Min Heap ile önceliklendirme
│   │           ├── expense_logging.cpp            # Linked List + Sparse Matrix
│   │           ├── fuel_efficiency.cpp            # Stack/Queue
│   │           ├── diagnostic_tool.cpp            # KMP + BFS/DFS
│   │           ├── component_status.cpp           # XOR Linked List + SCC
│   │           ├── carmaintenancemenu.cpp         # Menü sistemi
│   │           └── password_utils.cpp             # Şifre yardımcıları
│   │
│   ├── carmaintenanceapp/         # Ana uygulama
│   │   └── src/
│   │       ├── carmaintenanceapp_simple.cpp   # ✅ Simple versiyon
│   │       └── carmaintenanceapp.cpp          # ❌ Complex versiyon
│   │
│   ├── tests/                     # Test dosyaları
│   │   ├── test_data.txt
│   │   ├── test_service.txt
│   │   └── test_*.cpp
│   │
│   ├── utility/                   # Yardımcı fonksiyonlar
│   │   ├── header/
│   │   └── src/
│   │
│   └── namespaces.dox            # Doxygen namespace dokümantasyonu
│
├── 📂 external/                  # Harici bağımlılıklar
│   └── sqlite/
│       └── sqlite3.c             # SQLite amalgamation
│
├── 📂 build_simple/              # ✅ Simple versiyon build klasörü
│   ├── carmaintenance.db         # SQLite veritabanı dosyası
│   └── build/Release/
│       └── carmaintenanceapp_simple.exe
│
├── 📂 build_simple/                 # ❌ Complex versiyon build klasörü (Windows)
├── 📂 publish_simple/               # Publish klasörü (Windows)
├── 📂 release_simple/               # Release paketleri (Windows)
│
├── 📂 docs/                      # Dokümantasyon
│   ├── architecture.md           # Mimari dokümantasyonu
│   ├── developers.md             # Geliştirici kılavuzu
│   ├── security.md               # Güvenlik dokümantasyonu
│   ├── index.md                  # Ana sayfa
│   ├── doxygenlibwin/           # Doxygen kütüphane dok (Windows)
│   ├── doxygentestwin/          # Doxygen test dok (Windows)
│   ├── coverxygenlibwin/        # Dokümantasyon kapsama (Windows)
│   ├── coverxygentestwin/       # Test dok kapsama (Windows)
│   ├── coveragereportlibwin/    # Test kapsama raporu (Windows)
│   └── testresultswin/          # Test sonuçları (Windows)
│
├── 📂 assets/                    # Görsel varlıklar
│   ├── logo.png
│   ├── favicon.png
│   ├── project.png
│   ├── badge-*.svg              # Platform rozetleri
│   ├── codecoveragelibwin/      # Kod kapsama rozetleri (Windows)
│   ├── codecoverageliblinux/    # Kod kapsama rozetleri (Linux)
│   ├── doccoveragelibwin/       # Dok kapsama rozetleri (Windows)
│   └── doccoverageliblinux/     # Dok kapsama rozetleri (Linux)
│
├── 📂 report_*_hist_*/          # Geçmiş raporlar
│   ├── report_doc_lib_hist_win/
│   ├── report_doc_lib_hist_linux/
│   ├── report_doc_test_hist_win/
│   ├── report_doc_test_hist_linux/
│   ├── report_test_hist_win/
│   └── report_test_hist_linux/
│
├── 📄 DoxyfileLibWin            # Doxygen config (Kütüphane - Windows)
├── 📄 DoxyfileLibLinux          # Doxygen config (Kütüphane - Linux)
├── 📄 DoxyfileTestWin           # Doxygen config (Test - Windows)
├── 📄 DoxyfileTestLinux         # Doxygen config (Test - Linux)
├── 📄 astyle-options.txt        # AStyle kod formatlama ayarları
├── 📄 mkdocs.yml                # MkDocs konfigürasyonu
├── 📄 pre-commit                # Git pre-commit hook
└── 📄 pre-push                  # Git pre-push hook
```

### 📌 Dosya Adlandırma Sistemi:

- `*_simple.*` → Basitleştirilmiş versiyon (SQLite tabanlı)
- `*_complex.*` veya temel isim → Karmaşık versiyon (Algoritma tabanlı)
- `*.orig` → Yedek/orijinal dosyalar

---

## 🛠️ Teknolojiler ve Bağımlılıklar

### Ana Teknolojiler:

- **C/C++** (C++11 standardı)
- **CMake** 3.12+ (Build sistemi)
- **SQLite3** (Veritabanı - Simple versiyon)

### Geliştirme Araçları:

| Araç                   | Amaç                  | Platform |
| ---------------------- | --------------------- | -------- |
| **Visual Studio 2022** | IDE & Compiler        | Windows  |
| **GCC/G++**            | Compiler              | Linux    |
| **Clang**              | Compiler              | macOS    |
| **Doxygen**            | Kod dokümantasyonu    | Tümü     |
| **AStyle**             | Kod formatlama        | Tümü     |
| **OpenCppCoverage**    | Test kapsama          | Windows  |
| **ReportGenerator**    | Kapsama raporları     | Windows  |
| **Coverxygen**         | Dokümantasyon kapsama | Tümü     |
| **MkDocs**             | Web dokümantasyonu    | Tümü     |
| **PlantUML**           | UML diyagramları      | Tümü     |

### Paket Yöneticileri:

- **Chocolatey** (Windows)
- **Scoop** (Windows)
- **APT** (Linux/Ubuntu)
- **Homebrew** (macOS)

### Test Araçları:

- **CTest** (CMake test runner)
- **Google Test** (Unit testing framework - opsiyonel)

### Versiyonlama ve Dağıtım:

- **Git** & **GitHub**
- **Git Hooks** (Pre-commit, Pre-push)

---

## 🚀 Kurulum

### Ön Gereksinimler

#### Windows:

```batch
# 1. Git yükleyin (https://git-scm.com/)
# 2. Visual Studio 2022 Community Edition yükleyin
# 3. CMake yükleyin (https://cmake.org/)

# Paket yöneticileri (opsiyonel ama önerilen)
# Chocolatey: https://chocolatey.org/install
# Scoop: https://scoop.sh/
```

#### Linux/WSL:

```bash
# Temel araçları yükleyin
sudo apt-get update
sudo apt-get install -y build-essential cmake git sqlite3 libsqlite3-dev
```

#### macOS:

```bash
# Homebrew ile
brew install cmake git sqlite3
```

---

### Adım Adım Kurulum

#### 1️⃣ Projeyi Klonlayın

```bash
git clone https://github.com/mehmetaligumusler/cen429-2025-2026-12-mehmetali-gumusler-cpp.git
cd cen429-2025-2026-12-mehmetali-gumusler-cpp
```

#### 2️⃣ Submodule'leri Başlatın (Eğer varsa)

```batch
# Windows
0-init-submodules.bat

# Linux/macOS
git submodule update --init --recursive
```

#### 3️⃣ Git Hooks'u Yapılandırın (Opsiyonel)

```batch
# Windows
1-configure-git-hooks.bat

# Linux/macOS
cp pre-commit .git/hooks/
cp pre-push .git/hooks/
chmod +x .git/hooks/pre-commit
chmod +x .git/hooks/pre-push
```

#### 4️⃣ Paket Yöneticilerini Kurun (Sadece Windows)

```batch
3-install-package-manager.bat
```

#### 5️⃣ Geliştirme Ortamını Kurun

**Windows:**

```batch
4-install-windows-enviroment.bat
```

**Linux/WSL:**

```bash
chmod +x 4-install-wsl-environment.sh
./4-install-wsl-environment.sh
```

#### 6️⃣ SQLite Kurulumu

**Windows:**

```batch
# Otomatik
install_sqlite.bat

# veya Manuel
scoop install sqlite
# veya
choco install sqlite -y
```

**Linux/WSL:**

```bash
sudo apt-get install sqlite3 libsqlite3-dev
```

**macOS:**

```bash
brew install sqlite3
```

---

## 💻 Kullanım

### Basitleştirilmiş Versiyon (Önerilen - Başlangıç İçin)

#### Windows:

```batch
# Otomatik build ve çalıştırma
build_simple_app.bat

# Manuel build
mkdir build_simple
cd build_simple
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build . --config Release

# Çalıştırma
.\build\Release\carmaintenanceapp_simple.exe
```

#### Linux/WSL:

```bash
# Build
mkdir build_simple
cd build_simple
cmake .. -DCMAKE_BUILD_TYPE=Release
make

# Çalıştırma
./carmaintenanceapp_simple
```

### Karmaşık Versiyon (İleri Seviye Algoritmalar)

#### Windows:

```batch
# Tam build, test ve paketleme
7-build-app-windows.bat

# Sadece dokümantasyon
7-build-doc-windows.bat

# Sadece testler
8-build-test-windows.bat

# Visual Studio projesi oluşturma
9-clean-configure-app-windows.bat
```

#### Linux/WSL:

```bash
chmod +x 7-build-app-linux.sh
./7-build-app-linux.sh
```

---

## 🗺️ Menü Yapısı

```
╔════════════════════════════════════════════════════╗
║     CAR MAINTENANCE MANAGER - ANA MENÜ             ║
╚════════════════════════════════════════════════════╝

1. 👤 User Authentication (Kullanıcı Kimlik Doğrulama)
   ├── 1.1 Login (Giriş Yap)
   ├── 1.2 Register (Kayıt Ol)
   └── 1.3 Guest Mode (Misafir Girişi)

2. 📋 Service History Tracking (Servis Geçmişi)
   ├── 2.1 Log Service (Servis Kaydet)
   ├── 2.2 View Service History (Geçmişi Görüntüle)
   ├── 2.3 Edit Service Entry (Servis Düzenle)
   └── 2.4 Delete Service Entry (Servis Sil)

3. ⏰ Maintenance Reminders (Bakım Hatırlatıcıları)
   ├── 3.1 Add Reminder (Hatırlatıcı Ekle)
   ├── 3.2 View Reminders (Hatırlatıcıları Görüntüle)
   ├── 3.3 Edit Reminder (Hatırlatıcı Düzenle)
   └── 3.4 Delete Reminder (Hatırlatıcı Sil)

4. 💰 Expense Logging (Masraf Kaydı)
   ├── 4.1 Log Expense (Masraf Kaydet)
   ├── 4.2 View Expenses (Masrafları Görüntüle)
   └── 4.3 Generate Expense Report (Rapor Oluştur)

5. ⛽ Fuel Efficiency Reports (Yakıt Verimliliği)
   ├── 5.1 Add Fuel Record (Yakıt Kaydı Ekle)
   └── 5.2 Generate Efficiency Report (Verimlilik Raporu)

6. 🔧 Diagnostic Tools (Tanılama Araçları)
   ├── 6.1 Add Diagnostic (Tanılama Ekle)
   ├── 6.2 Scan Performance (Performans Taraması)
   ├── 6.3 Show Errors (Hataları Göster)
   └── 6.4 Clear Log (Kayıtları Temizle)

7. 🔩 Component Status (Parça Durumu)
   ├── 7.1 Add Component (Parça Ekle)
   ├── 7.2 Delete Component (Parça Sil)
   ├── 7.3 Update Component (Parça Güncelle)
   └── 7.4 View Components (Parçaları Görüntüle)

0. 🚪 Exit (Çıkış)
```

---

## 🗄️ Veritabanı Yapısı

### SQLite Veritabanı: `carmaintenance.db`

#### 1. **users** Tablosu

```sql
CREATE TABLE users (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    username TEXT UNIQUE NOT NULL,
    password TEXT NOT NULL,
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);
```

**Amaç:** Kullanıcı kimlik bilgilerini saklar

---

#### 2. **services** Tablosu

```sql
CREATE TABLE services (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    user_id INTEGER,
    service_type TEXT,
    description TEXT,
    cost REAL,
    date TEXT,
    mileage INTEGER,
    FOREIGN KEY(user_id) REFERENCES users(id)
);
```

**Amaç:** Servis kayıtlarını saklar (Yağ değişimi, fren bakımı vb.)

---

#### 3. **reminders** Tablosu

```sql
CREATE TABLE reminders (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    user_id INTEGER,
    title TEXT,
    description TEXT,
    due_date TEXT,
    due_mileage INTEGER,
    is_completed INTEGER DEFAULT 0,
    FOREIGN KEY(user_id) REFERENCES users(id)
);
```

**Amaç:** Bakım hatırlatıcılarını saklar

---

#### 4. **expenses** Tablosu

```sql
CREATE TABLE expenses (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    user_id INTEGER,
    category TEXT,
    amount REAL,
    description TEXT,
    date TEXT,
    FOREIGN KEY(user_id) REFERENCES users(id)
);
```

**Amaç:** Masraf kayıtlarını kategorik olarak saklar

---

#### 5. **fuel_records** Tablosu

```sql
CREATE TABLE fuel_records (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    user_id INTEGER,
    date TEXT,
    mileage INTEGER,
    liters REAL,
    cost REAL,
    FOREIGN KEY(user_id) REFERENCES users(id)
);
```

**Amaç:** Yakıt tüketim verilerini saklar

---

#### 6. **diagnostics** Tablosu

```sql
CREATE TABLE diagnostics (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    user_id INTEGER,
    date TEXT,
    diagnostic_type TEXT,
    error_code TEXT,
    description TEXT,
    is_resolved INTEGER DEFAULT 0,
    FOREIGN KEY(user_id) REFERENCES users(id)
);
```

**Amaç:** Araç tanılama ve hata kodlarını saklar

---

#### 7. **components** Tablosu

```sql
CREATE TABLE components (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    user_id INTEGER,
    component_name TEXT,
    status TEXT,
    last_check_date TEXT,
    next_check_mileage INTEGER,
    notes TEXT,
    FOREIGN KEY(user_id) REFERENCES users(id)
);
```

**Amaç:** Araç parçalarının durumunu takip eder

---

### Veritabanı İlişkileri:

```
users (1) ──┬── (N) services
            ├── (N) reminders
            ├── (N) expenses
            ├── (N) fuel_records
            ├── (N) diagnostics
            └── (N) components
```

---

## 🏗️ Build ve Test

### Build Komutları

#### Simple Versiyon:

```batch
# Windows - Otomatik
build_simple_app.bat

# Windows - Manuel
mkdir build_simple
cd build_simple
cmake .. -G "Visual Studio 17 2022" -DCMAKE_BUILD_TYPE=Release
cmake --build . --config Release

# Linux/WSL
mkdir build_simple && cd build_simple
cmake .. -DCMAKE_BUILD_TYPE=Release
make -j4
```

#### Complex Versiyon:

```batch
# Windows - Tam build + test + dokümantasyon
7-build-app-windows.bat

# Sadece build
9-clean-configure-app-windows.bat

# Sadece testler
8-build-test-windows.bat

# Linux/WSL
./7-build-app-linux.sh
```

### Test Çalıştırma

```batch
# Windows
cd build_simple
ctest -C Debug -j4 --output-on-failure

# Linux
cd build_simple
ctest --output-on-failure
```

### Dokümantasyon Oluşturma

```batch
# Windows
7-build-doc-windows.bat

# Manuel Doxygen
doxygen DoxyfileLibWin
doxygen DoxyfileTestWin

# MkDocs
mkdocs build
mkdocs serve  # http://127.0.0.1:8000
```

### Kod Formatlama

```batch
# Tüm kodları AStyle ile formatla
5-format-code.bat

# Manuel
astyle --options=astyle-options.txt --recursive "src/*.cpp,*.h"
```

### Proje Temizleme

```batch
# Tüm build klasörlerini temizle
9-clean-project.bat
```

---

## 📊 Kod Kalitesi ve Kapsama

### Test Coverage (Kod Kapsama)

| Coverage Type     | Windows OS                                                         | Linux OS (WSL-Ubuntu 20.04)                                          |
| ----------------- | ------------------------------------------------------------------ | -------------------------------------------------------------------- |
| **Line Coverage** | ![Line Coverage](assets/codecoveragelibwin/badge_linecoverage.svg) | ![Line Coverage](assets/codecoverageliblinux/badge_linecoverage.svg) |

### Documentation Coverage (Dokümantasyon Kapsama)

| Platform    | Coverage                                                           |
| ----------- | ------------------------------------------------------------------ |
| **Windows** | ![Doc Coverage](assets/doccoveragelibwin/badge_linecoverage.svg)   |
| **Linux**   | ![Doc Coverage](assets/doccoverageliblinux/badge_linecoverage.svg) |

### Kapsama Raporları:

- **Test Coverage:** `docs/coveragereportlibwin/index.html`
- **Doc Coverage (Library):** `docs/coverxygenlibwin/index.html`
- **Doc Coverage (Tests):** `docs/coverxygentestwin/index.html`
- **Test Results:** `docs/testresultswin/index.html`

### İstatistikler

| Metrik                     | Karmaşık Versiyon | Basit Versiyon |
| -------------------------- | ----------------- | -------------- |
| **Kod Satırı**             | ~3000+            | ~1500          |
| **Algoritma Karmaşıklığı** | O(n log n)        | O(1) - O(n)    |
| **Dosya Sayısı**           | 18+               | 9              |
| **Veri Yönetimi**          | Binary dosyalar   | SQLite DB      |

---

## ⚠️ Önemli Uyarılar

### 🚫 KLASÖR İSİMLERİNİ DEĞİŞTİRMEYİN!

**UYARI:** Bu projedeki klasör ve dosya isimleri, `.bat` dosyaları içindeki otomasyonlarda **sabit kodlanmış** (hardcoded) olarak kullanılmaktadır.

Aşağıdaki klasör isimlerini değiştirirseniz, bat dosyaları **ÇALIŞMAZ**:

```batch
❌ build_simple/              # 7-build-app-windows.bat içinde kullanılıyor
❌ build_simple/           # build_simple_app.bat içinde kullanılıyor
❌ publish_simple/            # 7-build-app-windows.bat içinde kullanılıyor
❌ release_simple/            # 7-build-app-windows.bat içinde kullanılıyor
❌ docs/                   # Tüm dokümantasyon scriptlerinde
❌ assets/                 # Badge ve görsel dosyaları için
❌ src/carmaintenance/     # CMakeLists.txt ve bat dosyalarında
❌ src/carmaintenanceapp/  # CMakeLists.txt ve bat dosyalarında
```

**Neden?**

```batch
# Örnek: 7-build-app-windows.bat içinde
mkdir build_simple
cd build_simple
cmake -B build_simple -DCMAKE_BUILD_TYPE=Debug ...
tar -czvf release_simple\windows-release-binaries.tar.gz ...
```

Bu bat dosyaları bu klasör isimlerini **doğrudan** kullanır. İsimleri değiştirirseniz:

- ✅ Build başarısız olur
- ✅ Dosyalar yanlış yere kaydedilir
- ✅ Paketleme çalışmaz
- ✅ Scriptler hata verir

**Çözüm:**
Eğer mutlaka değiştirmek istiyorsanız, **tüm `.bat` dosyalarını** manuel olarak düzenlemeniz gerekir.

---

### 🔄 Hangi Versiyonu Kullanmalıyım?

| Durum                  | Önerilen Versiyon                           |
| ---------------------- | ------------------------------------------- |
| Başlangıç seviyesi C++ | ✅ **Simple**                               |
| Hızlı prototipleme     | ✅ **Simple**                               |
| Production kullanım    | ✅ **Simple** (güvenlik iyileştirmeleriyle) |
| Algoritma öğrenme      | ✅ **Complex**                              |
| Akademik proje         | ✅ **Complex**                              |
| Bellek optimizasyonu   | ✅ **Complex**                              |

---

## 🔒 Güvenlik Notları

### ⚠️ Bilinen Güvenlik Sorunları (Simple Versiyon)

1. **Şifre Güvenliği:**

   - ❌ Şifreler düz metin olarak saklanıyor
   - ✅ **Çözüm:** SHA-256 veya bcrypt ile hashleme ekleyin

2. **SQL Injection:**

   - ✅ Prepared statements kullanılıyor (Güvenli)
   - ⚠️ Kullanıcı inputlarını doğrulamayı unutmayın

3. **Input Validation:**

   - ⚠️ Minimal input doğrulama
   - ✅ **Çözüm:** Tüm kullanıcı inputlarını validate edin

4. **Veritabanı Erişimi:**
   - ⚠️ Veritabanı dosyası şifrelenmemiş
   - ✅ **Çözüm:** SQLCipher kullanın

### 🛡️ Güvenlik İyileştirmeleri (TODO)

```cpp
// ❌ ŞU ANKİ HAL (Güvensiz)
bool authenticate_user_db(const char *username, const char *password) {
    // Düz metin şifre karşılaştırması
    if (strcmp(db_password, password) == 0) { ... }
}

// ✅ ÖNERİLEN (Güvenli)
#include <openssl/sha.h>

bool authenticate_user_db(const char *username, const char *password) {
    char hashed_input[65];
    sha256_hash(password, hashed_input);
    if (strcmp(db_password_hash, hashed_input) == 0) { ... }
}
```

### Production Kullanımı İçin Checklist:

- [ ] Şifre hashleme ekle (SHA-256/bcrypt)
- [ ] Input validation güçlendir
- [ ] SQL injection testleri yap
- [ ] Veritabanı şifreleme (SQLCipher)
- [ ] Kullanıcı oturum yönetimi
- [ ] Log dosyası güvenliği
- [ ] Hata mesajlarında hassas bilgi gösterme

---

## 👥 Katkıda Bulunanlar

### Proje Ekibi:

<table>
<tr>
<td align="center">
<strong>Mehmet Ali GÜMÜŞLER</strong><br>
<a href="mailto:mehmetali_gumusler21@erdogan.edu.tr">mehmetali_gumusler21@erdogan.edu.tr</a><br>
<em>Proje Lideri & Baş Geliştirici</em>
</td>
</tr>
<tr>
<td align="center">
<strong>Gökay DERVİSOĞLU</strong><br>
<a href="mailto:gokay_dervisoglu21@erdogan.edu.tr">gokay_dervisoglu21@erdogan.edu.tr</a><br>
<em>Algoritma Geliştirici</em>
</td>
</tr>
<tr>
<td align="center">
<strong>Süleyman Mert ALMALI</strong><br>
<a href="mailto:suleymanmert_almali21@erdogan.edu.tr">suleymanmert_almali21@erdogan.edu.tr</a><br>
<em>Veritabanı & Test Uzmanı</em>
</td>
</tr>
<tr>
<td align="center">
<strong>Ali EMRE</strong><br>
<a href="mailto:ali_emre21@erdogan.edu.tr">ali_emre21@erdogan.edu.tr</a><br>
<em>UI/UX & Dokümantasyon</em>
</td>
</tr>
<tr>
<td align="center">
<strong>Eray Burak ÇAKIR</strong><br>
<a href="mailto:erayburak_cakir21@erdogan.edu.tr">erayburak_cakir21@erdogan.edu.tr</a><br>
<em>Build Sistemi & DevOps</em>
</td>
</tr>
</table>

### Danışman:

- **Uğur CORUH** - Proje Danışmanı

---

## 📄 Lisans

Bu proje **MIT Lisansı** altında lisanslanmıştır.

### MIT License

```
Copyright (c) 2025 Mehmet Ali Gümüşler ve Ekibi

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES, OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
```

Detaylar için `LICENSE` dosyasına bakınız.

---

## 🙏 Teşekkürler

Bu projenin geliştirilmesinde katkıda bulunan herkese teşekkür ederiz:

- 🏢 **Recep Tayyip Erdoğan Üniversitesi** - Altyapı ve destek
- 🧑‍🏫 **Uğur CORUH** - Mentorluk ve rehberlik
- 💻 **Microsoft** - Visual Studio Community Edition
- 🌐 **GitHub** - Versiyon kontrolü ve hosting
- 📚 **Doxygen** - Dokümantasyon araçları
- 🗄️ **SQLite** - Veritabanı motoru
- 🛠️ **CMake** - Build sistemi

---

## 📞 Destek ve İletişim

### Sorunuz mu var?

- 📧 **E-posta:** mehmetali_gumusler21@erdogan.edu.tr
- 🐛 **Issue açın:** [GitHub Issues](https://github.com/mehmetaligumusler/cen429-2025-2026-12-mehmetali-gumusler-cpp/issues)
- 💬 **Tartışma:** [GitHub Discussions](https://github.com/mehmetaligumusler/cen429-2025-2026-12-mehmetali-gumusler-cpp/discussions)

### Katkıda Bulunun

Projeye katkıda bulunmak isterseniz:

1. Fork edin
2. Feature branch oluşturun (`git checkout -b feature/AmazingFeature`)
3. Değişikliklerinizi commit edin (`git commit -m 'Add some AmazingFeature'`)
4. Branch'inizi push edin (`git push origin feature/AmazingFeature`)
5. Pull Request açın

---

## 📚 Ek Kaynaklar

### Dokümantasyon:

- [Mimari Dokümantasyonu](docs/architecture.md)
- [Geliştirici Kılavuzu](docs/developers.md)
- [Güvenlik Politikası](docs/security.md)
- [Basitleştirilmiş Versiyon README](README_SIMPLE.md)
- [Proje Özet Raporu](PROJE_OZET.md)

### Dış Bağlantılar:

- [CMake Documentation](https://cmake.org/documentation/)
- [SQLite Documentation](https://www.sqlite.org/docs.html)
- [Doxygen Manual](https://www.doxygen.nl/manual/)
- [Git Best Practices](https://git-scm.com/book/en/v2)

---

## 🎓 Akademik Bilgi

**Üniversite:** Recep Tayyip Erdoğan Üniversitesi  
**Fakülte:** Mühendislik ve Mimarlık Fakültesi  
**Bölüm:** Bilgisayar Mühendisliği  
**Ders:** CEN429 - Yazılım Mühendisliği Projesi  
**Akademik Yıl:** 2025-2026  
**Dönem:** Güz

---

## 📈 Proje Durumu

| Özellik                        | Durum                    |
| ------------------------------ | ------------------------ |
| ✅ Basit Versiyon (Simple)     | Tamamlandı & Test Edildi |
| ✅ Karmaşık Versiyon (Complex) | Tamamlandı & Test Edildi |
| ✅ SQLite Entegrasyonu         | Çalışıyor                |
| ✅ Windows Build               | Başarılı                 |
| ✅ Linux Build                 | Başarılı                 |
| ⏳ macOS Build                 | Test Edilmedi            |
| ⏳ Unit Tests                  | Devam Ediyor             |
| ⏳ Güvenlik İyileştirmeleri    | Planlı                   |

---

## 📊 Proje Metrikleri

- **Toplam Satır Kodu:** ~4500+ (Her iki versiyon dahil)
- **Dosya Sayısı:** 70+ (Kaynak kod + Script + Dokümantasyon)
- **Commit Sayısı:** 100+ (GitHub geçmişi)
- **Desteklenen Platform:** 3 (Windows, Linux, macOS)
- **Veritabanı Tablosu:** 7
- **Menü Seçeneği:** 30+
- **Algoritma Sayısı (Complex):** 10+

---

---

<p align="center">
  <strong>⭐ Projeyi beğendiyseniz GitHub'da star vermeyi unutmayın! ⭐</strong>
</p>

<p align="center">
  <sub>Made with ❤️ by RTEÜ Computer Engineering Students</sub>
</p>

---

**Son Güncelleme:** 20 Ekim 2025  
**Versiyon:** 2.0 (Dual Version - Complex & Simple)  
**Durum:** ✅ **AKTİF GELİŞTİRME**
