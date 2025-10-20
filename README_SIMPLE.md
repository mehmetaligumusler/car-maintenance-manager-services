# Car Maintenance Manager - Simplified Edition with SQLite

## 🚗 Proje Hakkında

Bu proje, araba bakım kayıtlarını yönetmek için basitleştirilmiş bir C++ uygulamasıdır. 
Karmaşık algoritmalar (Huffman encoding, XOR linked list, KMP search) kaldırılmış ve 
SQLite veritabanı ile değiştirilmiştir.

## ✨ Özellikler

- ✅ **Kullanıcı Yönetimi**: Login, Register, Guest Mode
- ✅ **Servis Geçmişi**: Bakım kayıtlarını ekleme, görüntüleme, düzenleme, silme
- ✅ **Bakım Hatırlatıcıları**: Zamanında bakım için hatırlatıcılar
- ✅ **Masraf Takibi**: Araba masraflarını kategorilere göre takip
- ✅ **Yakıt Verimliliği**: Yakıt tüketimi ve maliyet analizi
- ✅ **Tanılama Araçları**: Hata kodları ve performans taraması
- ✅ **Parça Durumu**: Araba parçalarının durumunu takip

## 🔄 Değişiklikler (Eski Versiyondan)

### ❌ Kaldırılanlar:
- Huffman encoding/decoding algoritması
- XOR Linked List veri yapısı
- KMP (Knuth-Morris-Pratt) arama algoritması
- Karmaşık hash fonksiyonları
- Binary dosya sıkıştırma

### ✅ Ekleneler:
- SQLite veritabanı entegrasyonu
- Basit ve anlaşılır CRUD işlemleri
- İlişkisel veritabanı yapısı
- Daha temiz ve bakımı kolay kod

## 📋 Gereksinimler

- CMake 3.12 veya üzeri
- C++11 uyumlu derleyici (MSVC, GCC, Clang)
- SQLite3 kütüphanesi

## 🔧 Kurulum

### 1. SQLite Kurulumu

#### Windows:
```batch
# Scoop ile
scoop install sqlite

# veya Chocolatey ile
choco install sqlite -y

# veya otomatik script ile
install_sqlite.bat
```

#### Linux/WSL:
```bash
sudo apt-get update
sudo apt-get install sqlite3 libsqlite3-dev
```

### 2. Projeyi Derleme

#### Windows:
```batch
# Otomatik build
build_simple_app.bat

# veya Manuel
mkdir build_simple
cd build_simple
cmake -G "Visual Studio 16 2019" -A x64 .. -DCMAKE_BUILD_TYPE=Release
cmake --build . --config Release
```

#### Linux/WSL:
```bash
mkdir build_simple
cd build_simple
cmake .. -DCMAKE_BUILD_TYPE=Release
make
```

## 🚀 Kullanım

```batch
# Windows
.\build_simple\build\Release\carmaintenanceapp_simple.exe

# Linux
./build_simple/carmaintenanceapp_simple
```

## 📊 Veritabanı Yapısı

### Tablolar:
1. **users** - Kullanıcı bilgileri
2. **services** - Servis kayıtları
3. **reminders** - Bakım hatırlatıcıları
4. **expenses** - Masraf kayıtları
5. **fuel_records** - Yakıt kayıtları
6. **diagnostics** - Tanılama kayıtları
7. **components** - Parça durum kayıtları

## 🎯 Menü Yapısı

```
Ana Menü
├── 1. User Authentication
│   ├── Login
│   ├── Register
│   └── Guest Mode
├── 2. Service History Tracking
├── 3. Maintenance Reminders
├── 4. Expense Logging
├── 5. Fuel Efficiency Reports
├── 6. Diagnostic Tools
└── 7. Component Status
```

## 📝 Kod Yapısı

```
src/
├── carmaintenance/
│   ├── header/
│   │   └── carmaintenance_simple.h
│   └── src/
│       ├── database.cpp
│       ├── user_authentication_simple.cpp
│       ├── service_history_simple.cpp
│       ├── maintenance_reminders_simple.cpp
│       ├── expense_logging_simple.cpp
│       ├── fuel_efficiency_simple.cpp
│       ├── diagnostic_tool_simple.cpp
│       ├── component_status_simple.cpp
│       └── carmaintenancemenu_simple.cpp
└── carmaintenanceapp/
    └── src/
        └── carmaintenanceapp_simple.cpp
```

## 🔒 Güvenlik Notları

⚠️ **Dikkat**: Bu basitleştirilmiş versiyonda şifreler düz metin olarak saklanmaktadır.
Production kullanımı için:
- SHA-256 veya bcrypt ile şifre hashleme ekleyin
- Input validation yapın
- SQL Injection koruması ekleyin
- Prepared statements kullanın (✅ Zaten kullanılıyor)

## 🐛 Bilinen Sorunlar ve TODO

- [ ] Şifre hashleme ekle
- [ ] Input validation iyileştir
- [ ] Hata yönetimi güçlendir
- [ ] Unit testler ekle
- [ ] Dokümantasyon tamamla

## 👥 Katkıda Bulunanlar

- Mehmet Ali GUMUSLER
- Gökay DERVISOĞLU
- Süleyman Mert ALMALI
- Ali EMRE
- Eray Burak ÇAKIR

## 📄 Lisans

MIT License - Detaylar için LICENSE dosyasına bakınız.

## 📞 İletişim

Sorularınız için issue açabilirsiniz.

---

**Son Güncelleme**: Ekim 2025  
**Versiyon**: 2.0 (Simplified Edition with SQLite)
