# TEST YAZIM VE YAPI KURALLARI

## Genel Kurallar

- Tüm testler **sıfırdan** yazılır, eski testlere güvenilmez.
- Testler **bölüm (module) bazlı** yazılır.
- **Bir bölüm tamamlanmadan** başka bir bölüme **kesinlikle geçilmez**.

## Test Bağımsızlığı

- Her test **tamamen bağımsızdır**.
- Hiçbir test, başka bir testin:
  - Çıktısına
  - Sırasına
  - Ürettiği veriye  
    **bağımlı olamaz**.
- Testler **tek başına** çalıştırıldığında geçmelidir.
- Testler **rastgele sırada** çalıştırıldığında patlamamalıdır.

## Database (SQLite) Kuralları

- Her test **temiz bir database** ile başlar.
- `:memory:` SQLite kullanımı **tercih edilir**.
- Production database **asla kullanılmaz**.
- Testler schema / migration gereksinimini **kendisi karşılar**.

## Setup / Teardown

- Her test için `setup` ve `teardown` **zorunludur**.
- Her test:
  - Kendi verisini oluşturur
  - Kendi verisini temizler
- Global state / singleton yapılar **resetlenir**.
- Açık connection bırakılmaz.

## Test Verisi

- Test verileri:
  - Açık
  - Okunabilir
  - Anlamlı isimlendirilmiş olmalıdır
- Önceden var olduğu varsayılan veri **kullanılamaz**.
- Gereksiz veya fazla veri oluşturulmaz.

## Assertion Kuralları

- Her test **en az bir net assertion** içermelidir.
- Assertion’lar:
  - Test edilen davranışı açıkça doğrulamalıdır
  - Hata durumunda sebebi net göstermelidir
- Anlamsız / boş testler **kabul edilemez**.

## Dosya ve İsimlendirme

- Test klasör yapısı production kod ile **uyumlu** olmalıdır.
- Bir test dosyası **tek sorumluluğu** test eder.
- Test isimleri ne test edildiğini **okuyarak anlatmalıdır**.

## Hata Kuralları

- Bir testin bozulma sebebi **başka bir test olamaz**.
- Sessizce yutulan exception’lar **yasaktır**.
