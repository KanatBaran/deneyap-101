# 001 - Merhaba Deneyap! (LED Yakıp Söndürme)

Bu projede ekstra kablo veya parça kullanmadan, yalnızca Deneyap Kart V2 Type-C üzerindeki dahili RGB LED'i 1 saniye aralıklarla kırmızı renkte yakıp söndüreceğiz.

<br>

## Proje Künyesi

| Özellik | Detay |
| :--- | :--- |
| **Gerekli Kart** | Deneyap Kart V2 Type-C |
| **Ekstra Donanım** | Yok (yalnızca USB Type-C kablosu) |
| **Kullanılan Dahili Donanım** | Dahili adreslenebilir RGB LED (`RGBLED`) |
| **Gerekli Kütüphane** | `deneyap.h` (Deneyap kart paketi ile birlikte gelir) |
| **Kullanılan Fonksiyon** | `neopixelWrite()` (ESP32 Arduino çekirdeği) |

<br>

## Öğrenme Hedefleri

Bu projeyi tamamladığınızda şunları öğreneceksiniz:

* Bir mikrodenetleyici programının yaşam döngüsünü (`setup()` ile `loop()` arasındaki farkı),
* `constexpr` kullanarak kodda temiz ve güvenli sabitler tanımlamayı,
* Deneyap Kart V2 Type-C üzerindeki dahili RGB LED'i `neopixelWrite()` fonksiyonuyla kontrol etmeyi,
* `delay()` fonksiyonuyla milisaniye cinsinden zamanlama yapmayı.

<br>

## Bağlantı

Deneyap Kart V2 Type-C'yi USB Type-C kablosuyla bilgisayara bağlamanız yeterlidir.

<br>

## Beklenen Çıktı

Kodu karta yüklediğinizde Deneyap Kart V2 Type-C üzerindeki dahili RGB LED:

1. **1 saniye** boyunca orta parlaklıkta (`100/255`) **kırmızı** yanar.
2. **1 saniye** boyunca tamamen **söner**.
3. Kartın enerjisi kesilene kadar bu döngü sürekli tekrarlanır.

<p align="center">
  <img src="./docs/calisma_prensibi.gif" alt="Dahili RGB LED'in 1 saniye aralıklarla kırmızı yanıp sönmesi" width="520">
  <br>
  <em>Dahili RGB LED'in 1 saniye aralıklarla kırmızı yanıp sönmesi</em>
</p>

<br>

## Kod (`001_kod.cpp`)

Projenin koduna klasördeki [`001_kod.cpp`](./001_kod.cpp) dosyasından ulaşabilirsiniz.