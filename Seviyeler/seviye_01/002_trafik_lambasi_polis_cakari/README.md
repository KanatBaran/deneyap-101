# 002 - Trafik Lambası ve Polis Çakarı

Bu projede ekstra kablo veya parça kullanmadan, yalnızca Deneyap Kart V2 Type-C üzerindeki dahili RGB LED ile sıralı olarak trafik lambası ve polis çakarı senaryoları oluşturacağız.

<br>

## Proje Künyesi

| Özellik | Detay |
| :--- | :--- |
| **Gerekli Kart** | Deneyap Kart V2 Type-C |
| **Ekstra Donanım** | Yok (yalnızca USB Type-C kablosu) |
| **Kullanılan Dahili Donanım** | Dahili adreslenebilir RGB LED (`RGBLED`) |
| **Gerekli Kütüphane** | `deneyap.h` (Deneyap kart paketi ile birlikte gelir) |
| **Kullanılan Fonksiyon** | `neopixelWrite()`, `delay()`, `rgbAyarla()`, `tumRenkleriKapat()` |
| **Kullanılan Yapı** | `for` döngüsü |

<br>

## Öğrenme Hedefleri

Bu projeyi tamamladığınızda şunları öğreneceksiniz:

- RGB renk kanallarının birlikte kullanılarak farklı renkler oluşturabildiğini,
- Dahili adreslenebilir RGB LED'in renk geçişlerini adım adım ve sıralı şekilde yönetmeyi,
- Fonksiyon kavramını ve yardımcı fonksiyonlar (`rgbAyarla()`, `tumRenkleriKapat()`) yazıp çağırarak tekrarlayan işlemleri düzenli yazmayı,
- `for` döngüsüyle aynı işlemi belirli sayıda tekrarlamayı (ör. polis çakarını 4 kez yaktırmak),
- Farklı `delay()` süreleriyle animasyon hızını ve ritmini ayarlamayı.

<br>

## Bağlantı

Deneyap Kart V2 Type-C'yi USB Type-C kablosuyla bilgisayara bağlamanız yeterlidir.

<br>

## Beklenen Çıktı

Kodu karta yüklediğinizde Deneyap Kart V2 Type-C üzerindeki dahili RGB LED:

1. Sırasıyla **kırmızı**, **sarı** (kırmızı + yeşil) ve **yeşil** yanarak trafik lambası döngüsünü çalıştırır.
2. Ardından **kırmızı** ve **mavi** kanallar hızlı aralıklarla sırayla yanıp sönerek polis çakarı efekti oluşturur.
3. Kısa bir beklemeden sonra tüm döngü baştan tekrarlanır.

<p align="center">
  <img src="./docs/calisma_prensibi.gif" alt="Dahili RGB LED ile trafik lambası ve polis çakarı döngüsü" width="520">
  <br>
  <em>Trafik lambası renk geçişleri ve ardından gelen polis çakarı efekti</em>
</p>

<br>

## Kod (`002_kod.cpp`)

Projenin koduna klasördeki [`002_kod.cpp`](./002_kod.cpp) dosyasından ulaşabilirsiniz.