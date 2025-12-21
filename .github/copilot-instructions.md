---
applyTo: "**"
---

# Proje Yapısı - Değiştirilmesi Yasak Olan Dosyalar

Bu proje yapısında aşağıdaki öğeler birbirine sıkı sıkıya bağlıdır. Bu nedenle **ASLA** değiştirilmemelidir:

## Değiştirilmesi Yasak Öğeler

1. **Klasör İsimleri**
   - `src/`, `docs/`, `assets/`, vb.
   - Bu klasörler `CMakeLists.txt`, `.bat`, `.sh` dosyalarında doğrudan referans edilir

2. **Dosya İsimleri**
   - Tüm dosyalar proje yapılandırmasında kullanılır
   - Özellikle `CMakeLists.txt` ve build scriptleri bu dosyalara bağlıdır

3. **Build & Setup Script Dosyaları** (`.bat` ve `.sh` dosyaları)
   - `0-init-submodules.bat` - Git submodullerini başlatır
   - `0-update-submodules.bat` - Submodülleri günceller
   - `1-configure-git-hooks.bat` - Git hook'larını kurar
   - `2-create-git-ignore.bat` - `.gitignore` dosyası oluşturur
   - `3-install-package-manager.bat` - Paket yöneticisini kurar
   - `4-install-windows-enviroment.bat` - Windows ortamını kurar
   - `4-install-wsl-environment.sh` - WSL ortamını kurar
   - `5-format-code.bat` - Kodu `astyle-options.txt` ile formatlama
   - `7-build-app-*.bat/sh` - Uygulamayı derleme
   - `8-build-test-windows.bat` - Testleri derleme
   - `9-clean-*.bat` - Proje temizleme
   - Bu scriptler sırayla çalışacak şekilde tasarlanmıştır

4. **CMake Yapılandırması**
   - `CMakeLists.txt` - Ana derleme yapılandırması
   - Bu dosya klasör isimleri, dosya yolları ve build işlemlerini tanımlar
   - Tüm `.bat` ve `.sh` dosyaları bu yapılandırmaya dayanır

5. **Doxygen Dokümantasyon Dosyaları**
   - `DoxyfileLibLinux`, `DoxyfileLibWin`
   - `DoxyfileTestLinux`, `DoxyfileTestWin`
   - `mkdocs.yml` - Markdown dokümantasyon yapılandırması
   - Bu dosyalar klasör yollarını ve dosya isimlerini içerir

6. **Diğer Yapılandırma Dosyaları**
   - `astyle-options.txt` - Kod formatlaması ayarları
   - `pre-commit`, `pre-push` - Git hook scriptleri
   - `.gitignore` - Git izleme kuralları

## Neden Değiştirilmemeli?

Tüm bu öğeler aşağıdaki gibi **interconnected** (birbirine bağlı) bir ağ oluşturur:

```
CMakeLists.txt (ana yapılandırma)
    ├─> Klasör yapısını tanımlar (src/, docs/, assets/)
    ├─> Build çıktı dizinlerini belirler
    └─> .bat/.sh scriptleri tarafından referans edilir

Build Scriptleri (.bat/.sh)
    ├─> CMakeLists.txt'i okuyarak derler
    ├─> Klasör isimlerini referans ederler
    ├─> astyle-options.txt'i kullanırlar
    └─> Doxygen dosyalarını çalıştırırlar

Dokümantasyon Dosyaları (Doxyfile*)
    ├─> Klasör yollarını içerir
    ├─> mkdocs.yml ile senkronize olması gerekir
    └─> Build scriptleri tarafından çağrılır
```

Bu nedenle **bu kuralları asla değiştirmeyin**:
- Hiçbir zaman klasör isimlerini değiştirme
- Hiçbir zaman dosya isimlerini değiştirme
- Hiçbir zaman `.bat` dosyalarını değiştirme
- Hiçbir zaman `.sh` dosyalarını değiştirme
- Hiçbir zaman `CMakeLists.txt`'i değiştirme
- Hiçbir zaman `Doxyfile*` dosyalarını değiştirme
- Hiçbir zaman `mkdocs.yml`'i değiştirme
- Klasör yapısını değiştirme

---

# Cursor Davranış Kuralları

## Sadece Prompt'taki Talimatları Yap

Cursor'un yalnızca kullanıcı tarafından verilen prompt'ta belirtilen görevleri yapması gerekir:

1. **ASLA Otomatic Derleme Yapma**
   - Kod yazıldıktan sonra `cmake`, `make`, `.bat` veya `.sh` scriptleri çalıştırmaya çalışma
   - Derlemeler kullanıcı tarafından manuel olarak başlatılacak

2. **ASLA Test Çalıştırma**
   - Test dosyaları yazsanız bile testleri otomatic olarak çalıştırmaya çalışma
   - Testler kullanıcı tarafından manuel olarak başlatılacak

3. **ASLA Build Scriptleri Çalıştırma**
   - `7-build-app-*.bat`, `8-build-test-*.bat`, `9-clean-*.bat` vb. scriptleri otomatic olarak çalıştırmaya çalışma
   - Bu scriptler sadece kullanıcı tarafından manuel olarak çalıştırılacak

4. **ASLA Ek İşlemler Yapma**
   - Kod formatlaması, linting, dokümantasyon oluşturması vb. ekstra işlemler yapma
   - Sadece verilen prompt'ta açıkça istenilen işleri yap

## Yapılması Gereken Yegane İşlem

- Kullanıcının prompt'unda belirtilen kodu yazmak, düzenlemek veya silmek
- Herhangi bir otomatic işlem BAŞLATMA

---

# Kod Dokümantasyon Kuralları

## Doxygen Yorum Satırları Zorunlu

Yazılan tüm kodda Doxygen stilinde yorum satırları eklenmelidir (İngilizce olmalı):

### Fonksiyonlar İçin
```cpp
/// @brief Fonksiyonun kısa açıklaması
/// @param param1 Birinci parametre açıklaması
/// @param param2 İkinci parametre açıklaması
/// @return Dönüş değerinin açıklaması
void functionName(int param1, const std::string& param2);
```

### Sınıflar İçin
```cpp
/// @class ClassName
/// @brief Sınıfın kısa açıklaması
/// Sınıfın detaylı açıklaması ve kullanım örneği
class ClassName
{
public:
    /// @brief Kurucu fonksiyon açıklaması
    ClassName();
};
```

### Değişkenler İçin
```cpp
/// @var variableName
/// @brief Değişkenin açıklaması
int variableName;
```

### Enum İçin
```cpp
/// @enum EnumName
/// @brief Enum'un açıklaması
enum class EnumName
{
    /// @brief İlk seçenek açıklaması
    OPTION_ONE,
    /// @brief İkinci seçenek açıklaması
    OPTION_TWO
};
```

## Doxygen Yorum Kütüphanesi

Bu kurallar proje dokümantasyonu için kullanılan Doxygen dosyaları tarafından işlenir:
- `DoxyfileLibLinux` - Linux kütüphanesi dokümantasyonu
- `DoxyfileLibWin` - Windows kütüphanesi dokümantasyonu
- `DoxyfileTestLinux` - Linux testleri dokümantasyonu
- `DoxyfileTestWin` - Windows testleri dokümantasyonu

---

# Unit Test Kuralları

## Testler Sürekli Güncel Tutulmalı

Yapılan her kod değişikliği, yeni fonksiyon veya sınıf yazımı için **mutlaka** unit testleri yazılmalı veya güncellenmelidir:

### Test Dosyaları Konumu
- `src/tests/carmaintenance/` - CarMaintenance kütüphanesi testleri
- `src/tests/utility/` - Utility kütüphanesi testleri

### Test Yazma İlkeleri
1. **Her fonksiyonun test kodu olmalı** - Tüm public fonksiyonlar test edilmelidir
2. **Her sınıfın test kodu olmalı** - Sınıfların tüm yöntemleri test edilmelidir
3. **Edge case'ler test edilmeli** - Hata durumları, sınır değerleri vb.
4. **Test ismi açıklayıcı olmalı** - Test adı ne test edildiğini açıkça belirtmelidir

### Test Dosyası Formatı
```cpp
/// @brief Test grubu adı
TEST(GroupName, TestName) {
    /// Arrange - Hazırlık
    /// Act - İşlem
    /// Assert - Doğrulama
    ASSERT_TRUE(condition);
}
```

### Test Kategorileri
- **Pozitif testler** - Beklenen davranış testleri
- **Negatif testler** - Hata durumları testleri
- **Sınır testleri** - Edge case'ler ve sınır değerleri

## Ne Zaman Test Güncellenmelidir?

- ✅ Yeni bir fonksiyon yazıldığında
- ✅ Yeni bir sınıf oluşturulduğunda
- ✅ Mevcut bir fonksiyonun davranışı değiştirildiğinde
- ✅ Hata düzeltildiğinde (regression testi)
- ✅ Yeni bir edge case keşfedildiğinde

## Test Framework

Proje Google Test (GTest) kullanmaktadır:
- Test dosyaları: `*_test.cc` veya `*_test.cpp`
- Test çalıştırılması: `8-build-test-windows.bat` veya ilgili Linux script'i ile yapılır