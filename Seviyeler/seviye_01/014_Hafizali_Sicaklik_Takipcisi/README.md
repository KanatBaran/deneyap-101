# 014 - Hafızalı Sıcaklık Takipçisi (NVS / Preferences)

Bu projede ekstra sensör veya harici bellek modülü kullanmadan, Deneyap Kart V2 Type-C işlemcisinin dahili sıcaklık sensörünü (`temperatureRead()`) okuyarak ölçülen en yüksek sıcaklığı (rekoru) kartın **NVS (Non-Volatile Storage)** kalıcı hafızasına (`Preferences` kütüphanesi ile) kaydedeceğiz. Kartın enerjisi kesilse veya USB kablosu çıkarılıp takılsa bile kaydedilen rekor silinmez; istendiğinde dahili **GPKEY** butonuyla veya kod üzerinden kolayca sıfırlanabilir.

<br>

## Proje Künyesi

| Özellik | Detay |
| :--- | :--- |
| **Gerekli Kart** | Deneyap Kart V2 Type-C |
| **Ekstra Donanım** | Yok (yalnızca USB Type-C kablosu) |
| **Kullanılan Dahili Donanım** | Dahili işlemci sıcaklık sensörü, kalıcı hafıza (`NVS` / Flash), dahili genel amaçlı buton (`GPKEY`), Seri Port (`UART` / `Serial`) |
| **Gerekli Kütüphane** | `deneyap.h`, `Preferences.h` (Deneyap / ESP32 kart paketi ile dahili gelir) |
| **Kullanılan Fonksiyon** | `Serial.begin()`, `Serial.print()`, `Serial.println()`, `pinMode()`, `digitalRead()`, `temperatureRead()`, `hafiza.begin()`, `hafiza.getFloat()`, `hafiza.putFloat()`, `hafiza.remove()`, `hafiza.clear()`, `delay()` |

<br>

## Öğrenme Hedefleri

Bu projeyi tamamladığınızda şunları öğreneceksiniz:

- `temperatureRead()` fonksiyonu ile Deneyap Kart V2 işlemcisinin dahili sıcaklığını °C cinsinden okumayı,
- RAM ile kalıcı hafıza (**NVS – Non-Volatile Storage**) arasındaki farkı ve `Preferences` kütüphanesinin anahtar–değer (`key–value`) mantığıyla nasıl çalıştığını,
- `hafiza.begin("sicaklik", false)` ile bir hafıza alanı (namespace) açıp `getFloat()` / `putFloat()` kullanarak enerji kesilse bile kaybolmayan veri saklamayı,
- Flash hafızanın ömrünü korumak için yalnızca anlamlı bir artış (`anlikSicaklik > rekorSicaklik + 0.1f`) olduğunda yazma işlemi yapmayı,
- Kalıcı hafızadaki kayıtları hem çalışma anında (`GPKEY` butonu + `hafiza.remove()`) hem de kod üzerinden (`hafiza.remove()` / `hafiza.clear()`) güvenli biçimde silmeyi.

<br>

## Kalıcı Hafıza (NVS) ve Hafızayı Silme / Sıfırlama

Normal değişkenler (`float`, `int` vb.) kartın **RAM** belleğinde tutulur; USB kablosunu çektiğinizde veya kartı yeniden başlattığınızda içlerindeki veriler sıfırlanır. **NVS (Non-Volatile Storage)** ise kartın kalıcı **Flash** belleğinde yer alan özel bir alandır ve verileri **alan adı (namespace) → anahtar (key) → değer (value)** yapısında saklar.

Bu projede kullanılan yapı:
- **Alan adı (Namespace):** `"sicaklik"` — `hafiza.begin("sicaklik", false)` ile hem okuma hem yazma modunda açılır (`true` verilirse yalnızca okuma modu olur).
- **Anahtar (Key):** `"rekor"` — `hafiza.putFloat("rekor", rekorSicaklik)` ile kaydedilir, `hafiza.getFloat("rekor", -100.0f)` ile okunur. Daha önce hiç kayıt yapılmamışsa varsayılan değer olarak `-100.0f` döner.

### Hafızayı Sıfırlamanın 2 Yolu

#### 1. Çalışma Anında `GPKEY` Butonu ile Silme (Önerilen)
Kart çalışırken dahili **`GPKEY`** butonuna bastığınızda (`digitalRead(GPKEY) == LOW`):
- `hafiza.remove("rekor")` komutu NVS içindeki `"rekor"` anahtarını kalıcı olarak siler.
- `rekorSicaklik` değişkeni `-100.0f` yapılır, Seri Monitör'de `[SIFIRLANDI]` bilgisi yazdırılır ve bir sonraki ölçüm yeni rekor olarak kaydedilir.

#### 2. Kod Üzerinden Sıfırlama (`remove` ve `clear`)
`setup()` içindeki yorum satırları, hafızayı kodla sıfırlamak için iki farklı yöntem sunar:

- **`hafiza.remove("rekor");`** — Yalnızca `"sicaklik"` alanındaki `"rekor"` anahtarını siler. Aynı alanda başka anahtarlarınız varsa onlara dokunmaz.
- **`hafiza.clear();`** — Açık olan `"sicaklik"` alanındaki (namespace) **tüm** anahtarları ve kayıtları tamamen temizler.

> **Önemli Not:** Kodla sıfırlama yöntemini kullanırsanız, ilgili satırın başındaki `//` işaretini kaldırıp kodu karta **bir kez** yükleyin. Sıfırlama tamamlandıktan sonra o satırı tekrar `//` ile yorum satırına alıp kodu yeniden yükleyin; aksi hâlde kart her açıldığında hafızayı yeniden siler.

<br>

## Bağlantı

Deneyap Kart V2 Type-C'yi USB Type-C kablosuyla bilgisayara bağlamanız yeterlidir. Dahili sıcaklık sensörü, NVS kalıcı hafıza ve `GPKEY` butonu kartın üzerinde yerleşik olarak bulunduğundan harici devre kurulumu gerekmez.

<br>

## Beklenen Çıktı

Kodu karta yükledikten sonra **Seri Monitör**'ü **115200 baud** hızında açtığınızda:

1. Açılışta NVS'de kayıtlı eski bir rekor varsa ekrana yazdırılır; yoksa henüz kayıt olmadığı bildirilir.
2. Her `2 saniyede` bir (`OLCUM_ARALIGI_MS = 2000`) anlık işlemci sıcaklığı ve tüm zamanların rekoru yazdırılır.
3. Anlık sıcaklık kayıtlı rekordan en az `0.1 °C` yüksekse `[YENI REKOR KAYDEDILDI!]` etiketiyle NVS güncellenir.
4. USB kablosunu çıkarıp tekrar taktığınızda en son kaydedilen rekorun korunduğunu görebilir, **`GPKEY`** butonuna basarak rekoru sıfırlayabilirsiniz.

```text
================================================
Proje 014: Hafizali Sicaklik Takipcisi
USB kablosunu cikarip taksaniz bile rekor silinmez!
Rekoru sifirlamak icin GPKEY butonuna basin.
------------------------------------------------
Hafizadan Okunan Eski Rekor: 36.4 C
================================================

Anlik Sicaklik: 35.8 C  |  Tum Zamanlarin Rekoru: 36.4 C
[YENI REKOR KAYDEDILDI!] Anlik Sicaklik: 36.7 C  |  Tum Zamanlarin Rekoru: 36.7 C

>> [SIFIRLANDI] Kalici hafizadaki sicaklik rekoru silindi!

[YENI REKOR KAYDEDILDI!] Anlik Sicaklik: 36.5 C  |  Tum Zamanlarin Rekoru: 36.5 C
```

<br>

## Kod (`014_kod.cpp`)

Projenin koduna klasördeki [`014_kod.cpp`](./014_kod.cpp) dosyasından ulaşabilirsiniz.
