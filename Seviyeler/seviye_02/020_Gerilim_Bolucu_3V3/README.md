# 020 - 3,3 V Mantık Seviyesi ve Gerilim Bölücü Uygulaması

Bu projede Deneyap Kart V2 Type-C üzerindeki **5V** pininden alınan gerilimi, breadboard üzerinde seri bağlayacağımız **3 adet 1 kΩ** dirençten oluşan gerilim bölücü merdiveni ile güvenli **~3,33 V** seviyesine düşürecek ve **D0** analog giriş pininden **12-bit ADC (`0–4095`)** ile okuyarak **Seri Monitör**'de doğrulayacağız.

<br>

## Proje Künyesi

| Özellik | Detay |
| :--- | :--- |
| **Gerekli Kart** | Deneyap Kart V2 Type-C |
| **Ekstra Donanım** | Breadboard, 3x 1 kΩ direnç, jumper kablolar, USB Type-C kablosu, multimetre (opsiyonel) |
| **Kullanılan Dahili Donanım** | Analog giriş pini (`D0`), `5V`, `GND` ve Seri Port (`Serial`) |
| **Gerekli Kütüphane** | `deneyap.h` (Deneyap kart paketi ile birlikte gelir) |
| **Kullanılan Fonksiyon** | `Serial.begin()`, `Serial.print()`, `Serial.println()`, `pinMode()`, `analogRead()`, `delay()` |
| **Kullanılan Yapı** | `setup()`, `loop()`, sabit tanımları (`constexpr`), `float` voltaj dönüşümü ve `if - else if - else` koşul yapısı |

<br>

## Öğrenme Hedefleri

Bu projeyi tamamladığınızda şunları öğreneceksiniz:

- Ohm yasası ve seri bağlı eşit dirençlerde toplam gerilimin eşit kademelerle paylaşıldığını (`~5,00 V → ~3,33 V → ~1,67 V → 0,00 V`) kavramayı,
- 3 adet **1 kΩ** dirençle kurulan gerilim bölücü merdiveninde üst düğümden (`5 V × 2 / 3 ≈ 3,33 V`) güvenli **3,3 V** mantık seviyesi elde etmeyi,
- `analogRead()` fonksiyonuyla **12-bit ADC** değerini (`0–4095`) okuyup `float` hesaplamasıyla voltaj (`V`) karşılığına dönüştürmeyi,
- Dirençleri sökmeden yalnızca okuma kablosunu düğümler arasında taşıyarak `HIGH`, `ARA DEGER` ve `LOW` eşik aralıklarını `if - else if - else` yapısıyla **Seri Monitör** üzerinden canlı gözlemlemeyi,
- İlerleyen projelerde kullanılacak **5 V** çıkışlı sensörleri (özellikle **Proje 024 — HC-SR04** `Echo` pini) karta zarar vermeden bağlamayı.

<br>

## Bağlantı

Deneyap Kart V2 Type-C'yi USB Type-C kablosuyla bilgisayara bağlamadan önce breadboard üzerinde 3 kademeli `1 kΩ` gerilim bölücü merdivenini kurun:

> **3,3 V Mantık Seviyesi Uyarısı:** Deneyap Kart V2 Type-C'nin giriş-çıkış (GPIO ve ADC) pinleri **3,3 V** mantık seviyesiyle çalışır. Kart üzerindeki `5V` çıkışını (veya 5 V sensörlerin sinyal pinlerini) `D0` ya da herhangi bir pine doğrudan bağlamayın; yüksek gerilim işlemciye zarar verebilir. En alttaki direncin `GND` bağlantısı kopuk kalırsa ara düğümlerde doğrudan `5 V` görülür; bu nedenle enerji vermeden önce toprak hattını mutlaka kontrol edin.

- **Ortak Toprak Hattı:** Kartın `GND` pininden breadboard kenarındaki mavi `(-)` şeridine jumper kablo çekin.
- **1. Direnç (`5V` → 1. Düğüm):** Kartın `5V` pininden breadboard'da boş bir satıra geçin. **1. `1 kΩ`** direncin üst bacağını bu `5V` satırına, alt bacağını ise yeni bir satıra (**1. Düğüm — `~3,33 V`**) takın.
- **2. Direnç (1. Düğüm → 2. Düğüm):** **2. `1 kΩ`** direncin üst bacağını **1. Düğüm** satırına, alt bacağını farklı bir satıra (**2. Düğüm — `~1,67 V`**) yerleştirin.
- **3. Direnç (2. Düğüm → `GND`):** **3. `1 kΩ`** direncin üst bacağını **2. Düğüm** satırına, alt bacağını ise ortak mavi `(-)` (`GND`) şeridine bağlayın.
- **Okuma Hattı (`D0`) ve Multimetre Kontrolü (Opsiyonel):** Kartın **`D0`** pininden gelen jumper kabloyu **1. Düğüm** satırına (1. ve 2. direncin birleştiği `~3,33 V` noktasına) takın. *(İsterseniz `D0` kablosunu takmadan önce multimetreyi **DCV 20 (`V⎓`)** kademesine alıp `GND` referansıyla sırasıyla `~5,00 V`, `~3,33 V` ve `~1,67 V` gerilim düşümlerini adım adım ölçebilirsiniz.)*

<p align="center">
  <img src="./docs/devre_semasi.svg" alt="Breadboard üzerinde 3 adet 1 kΩ dirençle kurulan 5 V - 3,3 V gerilim bölücü merdiveni ve D0 okuma şeması" width="600">
  <br>
  <em>Breadboard üzerinde 5V hattı, seri bağlı 3x 1 kΩ gerilim bölücü merdiveni ve D0 analog okuma bağlantısı</em>
</p>

<br>

## Beklenen Çıktı

Kodu karta yüklediğinizde breadboard üzerindeki devre ve **Seri Monitör** (**115200 baud**) şu şekilde çalışır:

1. **`D0`** okuma kablosu **1. Düğüm**'de (1. ve 2. `1 kΩ` direnç arasında, `~3,33 V`) bağlıyken 12-bit ADC üst ölçüm sınırına (`3,30 V` referans → `4095`) ulaşır ve her `500 ms`'de bir `GUVENLI 3.3V MANTIK SEVIYESI (HIGH)` durumu yazdırılır.
2. USB bağlantısını kesip **`D0`** kablosunu dirençleri hiç sökmeden bir alt kademedeki **2. Düğüm**'e (2. ve 3. `1 kΩ` direnç arasına, `~1,67 V`) taşıdığınızda ham ADC değeri yarıya düşer ve durum `ARA DEGER (Esik Disi)` olarak güncellenir.
3. **`D0`** kablosu ortak `(-)` (`GND`) şeridine alındığında ölçülen gerilim `0.00 V` olur ve `DUSUK SEVIYE (LOW / GND)` çıktısı görülür.

```text
=== Proje 020: 3,3 V Mantik Seviyesi ve Gerilim Bolucu ===
5V -> 3.3V gerilim bolucu cikisi D0 pininden okunuyor...

Ham ADC (0-4095): 4095  |  Hesaplanan Voltaj: 3.30 V  ->  Durum: GUVENLI 3.3V MANTIK SEVIYESI (HIGH)
Ham ADC (0-4095): 4095  |  Hesaplanan Voltaj: 3.30 V  ->  Durum: GUVENLI 3.3V MANTIK SEVIYESI (HIGH)
Ham ADC (0-4095): 2072  |  Hesaplanan Voltaj: 1.67 V  ->  Durum: ARA DEGER (Esik Disi)
Ham ADC (0-4095): 0     |  Hesaplanan Voltaj: 0.00 V  ->  Durum: DUSUK SEVIYE (LOW / GND)
```

<br>

## Kod (`020_kod.cpp`)

Projenin koduna klasördeki [`020_kod.cpp`](./020_kod.cpp) dosyasından ulaşabilirsiniz.
