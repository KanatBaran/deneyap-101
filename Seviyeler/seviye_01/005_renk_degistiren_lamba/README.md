# 005 - Renk Değiştiren Lamba (Mod Geçişi)

Bu projede ekstra kablo veya parça kullanmadan, yalnızca Deneyap Kart v2 Type-C üzerindeki dahili **GPKEY** butonuna her bastığınızda dahili RGB LED'in farklı renk modları arasında geçiş yapmasını sağlayacağız.

<br>

## Proje Künyesi

| Özellik | Detay |
| :--- | :--- |
| **Gerekli Kart** | Deneyap Kart v2 Type-C |
| **Ekstra Donanım** | Yok (yalnızca USB Type-C kablosu) |
| **Kullanılan Dahili Donanım** | Dahili buton (`GPKEY`), dahili adreslenebilir RGB LED (`RGBLED`) |
| **Gerekli Kütüphane** | `deneyap.h` (Deneyap kart paketi ile birlikte gelir) |
| **Kullanılan Fonksiyon** | `pinMode()`, `digitalRead()`, `neopixelWrite()`, `delay()`, `moduUygula()`, `tumRenkleriKapat()` |
| **Kullanılan Yapı** | Değişken/sayaç mantığı (`%` mod alma operatörü), `if-else if` koşul bloğu |

<br>

## Öğrenme Hedefleri

Bu projeyi tamamladığınızda şunları öğreneceksiniz:

- Bir değişken (`aktifMod`) kullanarak sistemin mevcut durumunu hafızada tutmayı ve sayaç mantığı kurmayı,
- Mod alma operatörü (`%`) ile sayaç değerini belirli aralıkta (`0–3`) döngüye sokmayı,
- `if-else if` yapısıyla birden fazla durumu (kapalı, kırmızı, yeşil, mavi) yönetmeyi,
- Fiziksel butonlara basıldığında oluşan mekanik titreşimlerin birden fazla basış gibi algılanmasını önleyen basit **buton debounce** mantığını kavramayı.

<br>

## Bağlantı

Deneyap Kart v2 Type-C'yi USB Type-C kablosuyla bilgisayara bağlamanız yeterlidir. Kontrol için kart üzerindeki **GPKEY** (kullanıcı butonu) düğmesini kullanacağız *(RESET/BOOT butonlarıyla karıştırmamaya dikkat edin)*.

<br>

## Beklenen Çıktı

Kodu karta yüklediğinizde Deneyap Kart v2 Type-C üzerindeki dahili RGB LED:

1. Başlangıçta (`Mod 0`) **kapalı** durumdadır.
2. **GPKEY** butonuna 1. kez bastığınızda (`Mod 1`) **kırmızı** renkte yanar.
3. **GPKEY** butonuna 2. kez bastığınızda (`Mod 2`) **yeşil** renge geçer.
4. **GPKEY** butonuna 3. kez bastığınızda (`Mod 3`) **mavi** renge geçer.
5. **GPKEY** butonuna 4. kez bastığınızda (`Mod 0`) yeniden **kapanır** ve döngü başa döner.

<br>

## Kod (`005_kod.cpp`)

Projenin koduna klasördeki [`005_kod.cpp`](./005_kod.cpp) dosyasından ulaşabilirsiniz.