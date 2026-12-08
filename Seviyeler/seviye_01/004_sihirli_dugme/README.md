# 004 - Sihirli Düğme (GPKEY Kontrolü)

Bu projede ekstra kablo veya parça kullanmadan, yalnızca Deneyap Kart v2 Type-C üzerindeki dahili **GPKEY** butonunu kullanarak dahili RGB LED'i `if-else` koşul yapısıyla açıp kapatacağız.

<br>

## Proje Künyesi

| Özellik | Detay |
| :--- | :--- |
| **Gerekli Kart** | Deneyap Kart v2 Type-C |
| **Ekstra Donanım** | Yok (yalnızca USB Type-C kablosu) |
| **Kullanılan Dahili Donanım** | Dahili buton (`GPKEY`), dahili adreslenebilir RGB LED (`RGBLED`) |
| **Gerekli Kütüphane** | `deneyap.h` (Deneyap kart paketi ile birlikte gelir) |
| **Kullanılan Fonksiyon** | `pinMode()`, `digitalRead()`, `neopixelWrite()`, `delay()`, `rgbAc()`, `tumRenkleriKapat()` |
| **Kullanılan Yapı** | `if-else` koşul bloğu |

<br>

## Öğrenme Hedefleri

Bu projeyi tamamladığınızda şunları öğreneceksiniz:

- `pinMode(GPKEY, INPUT)` ile kart üzerindeki dahili butonu giriş moduna almayı,
- `digitalRead()` fonksiyonuyla butonun basılı (`LOW`) veya serbest (`HIGH`) olma durumunu okumayı,
- `if-else` karar yapısıyla buton basılıyken (`LOW`) LED'i kapatmayı, basılı değilken (`HIGH`) açık tutmayı,
- Dahili butonlarda kullanılan **pull-up** mantığını (basıldığında `LOW`, bırakıldığında `HIGH` okunması) kavramayı.

<br>

## Bağlantı

Deneyap Kart v2 Type-C'yi USB Type-C kablosuyla bilgisayara bağlamanız yeterlidir. Kontrol için kart üzerindeki **GPKEY** (kullanıcı butonu) düğmesini kullanacağız *(RESET/BOOT butonlarıyla karıştırmamaya dikkat edin)*.

<br>

## Beklenen Çıktı

Kodu karta yüklediğinizde Deneyap Kart v2 Type-C üzerindeki dahili RGB LED:

1. **GPKEY** butonuna basmadığınız sürece (`HIGH`) **yeşil** renkte yanmaya devam eder.
2. **GPKEY** butonuna basılı tuttuğunuz anda (`LOW`) **kapanır**.
3. Parmağınızı butondan çektiğinizde (`HIGH`) yeniden **yanar**.

<br>

## Kod (`004_kod.cpp`)

Projenin koduna klasördeki [`004_kod.cpp`](./004_kod.cpp) dosyasından ulaşabilirsiniz.