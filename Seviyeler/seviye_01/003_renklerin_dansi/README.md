# 003 - Renklerin Dansı (Nefes Efekti)

Bu projede ekstra kablo veya parça kullanmadan, yalnızca Deneyap Kart v2 Type-C üzerindeki dahili RGB LED ile yumuşak parlaklık artış-azalışı (nefes efekti) ve sırayla renk geçişleri oluşturacağız.

<br>

## Proje Künyesi

| Özellik | Detay |
| :--- | :--- |
| **Gerekli Kart** | Deneyap Kart v2 Type-C |
| **Ekstra Donanım** | Yok (yalnızca USB Type-C kablosu) |
| **Kullanılan Dahili Donanım** | Dahili adreslenebilir RGB LED (`RGBLED`) |
| **Gerekli Kütüphane** | `deneyap.h` (Deneyap kart paketi ile birlikte gelir) |
| **Kullanılan Fonksiyon** | `neopixelWrite()`, `delay()`, `rgbAyarla()`, `tumRenkleriKapat()`, `nefesEfekti()` |
| **Kullanılan Yapı** | `for` döngüsü |

<br>

## Öğrenme Hedefleri

Bu projeyi tamamladığınızda şunları öğreneceksiniz:

- Parlaklık değerini kademeli artırıp azaltarak nefes efekti oluşturmayı,
- `for` döngüsüyle artan ve azalan sayı serileri üretmeyi,
- Yardımcı fonksiyonlar (`rgbAyarla()`, `tumRenkleriKapat()`, `nefesEfekti()`) yazarak tekrarlayan animasyon adımlarını düzenli yönetmeyi,
- Farklı RGB renk oranlarını birleştirerek renkli nefes geçişleri tasarlamayı,
- `delay()` süresiyle nefes alma-verme hızını ayarlamayı.

<br>

## Bağlantı

Deneyap Kart v2 Type-C'yi USB Type-C kablosuyla bilgisayara bağlamanız yeterlidir.

<br>

## Beklenen Çıktı

Kodu karta yüklediğinizde Deneyap Kart v2 Type-C üzerindeki dahili RGB LED:

1. Sırasıyla **kırmızı**, **yeşil** ve **mavi** renklerde parlaklığı yumuşakça artırıp azaltarak nefes efekti verir.
2. Ardından **sarı**, **camgöbeği** ve **mor** renk karışımlarıyla nefes döngüsünü sürdürür.
3. Kısa bir beklemeden sonra tüm döngü baştan tekrarlanır.

<br>

## Kod (`003_kod.cpp`)

Projenin koduna klasördeki [`003_kod.cpp`](./003_kod.cpp) dosyasından ulaşabilirsiniz.