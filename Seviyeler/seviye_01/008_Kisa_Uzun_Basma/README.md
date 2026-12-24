# 008 - Akıllı Düğme (Kısa / Uzun Basma)

Bu projede ekstra kablo veya parça kullanmadan, Deneyap Kart V2 Type-C üzerindeki dahili **GPKEY** butonuna ne kadar süre basılı tutulduğunu `millis()` ile ölçecek ve basit bir **Sonlu Durum Makinesi (FSM)** kurarak tek bir düğmeden **kısa basma** ve **uzun basma** olmak üzere iki farklı komut üreten akıllı bir düğme sistemi yapacağız. Sonuçları **Seri Monitör** üzerinden izleyeceğiz.

<br>

## Proje Künyesi

| Özellik | Detay |
| :--- | :--- |
| **Gerekli Kart** | Deneyap Kart V2 Type-C |
| **Ekstra Donanım** | Yok (yalnızca USB Type-C kablosu) |
| **Kullanılan Dahili Donanım** | Dahili buton (`GPKEY`), Seri Port (`UART` / `Serial`) |
| **Gerekli Kütüphane** | `deneyap.h` (Deneyap kart paketi ile birlikte gelir) |
| **Kullanılan Fonksiyon** | `Serial.begin()`, `Serial.print()`, `Serial.println()`, `pinMode()`, `digitalRead()`, `millis()`, `delay()`, `basmaSonucunuYazdir()` |

<br>

## Öğrenme Hedefleri

Bu projeyi tamamladığınızda şunları öğreneceksiniz:

- Bir düğmenin **basılma anı** (`HIGH -> LOW`) ile **bırakılma anı** (`LOW -> HIGH`) arasındaki süreyi `millis()` ile milisaniye cinsinden hesaplamayı,
- Basit bir **Sonlu Durum Makinesi (FSM - Finite State Machine)** kurarak sistemi `BOSTA (0)` ve `BASILI (1)` durumları arasında yönetmeyi,
- Eşik değeri (`UZUN_BASMA_ESIK_MS = 1000`) kullanarak tek bir fiziksel butondan iki farklı kullanıcı komutu üretmeyi,
- Önceki buton durumunu (`oncekiButonDurumu`) saklayarak geçiş anlarını yakalamayı ve `DEBOUNCE_SURESI_MS` ile mekanik buton sıçramasını (*debounce*) filtrelemeyi,
- Kulaklık, akıllı saat ve beyaz eşya gibi tek tuşlu gerçek cihaz arayüzlerinin temel çalışma mantığını kavramayı.

<br>

## Bağlantı

Deneyap Kart V2 Type-C'yi USB Type-C kablosuyla bilgisayara bağlamanız yeterlidir. Komut göndermek için kart üzerindeki **GPKEY** (kullanıcı butonu) düğmesini kullanacağız *(RESET ve BOOT butonlarıyla karıştırmamaya dikkat edin)*. Kodu incelemeden önce `BOSTA -> (Basıldı) -> BASILI -> (Bırakıldı) -> BOSTA` geçişlerini kağıt üzerinde iki yuvarlak ve oklarla çizerek durum makinesi mantığını somutlaştırabilirsiniz.

<br>

## Beklenen Çıktı

Kodu karta yükledikten sonra **Seri Monitör**'ü **115200 baud** hızında açtığınızda:

1. Başlangıçta proje başlığı ve kısa / uzun basma kuralları ekrana yazdırılır.
2. **GPKEY** butonuna bastığınız anda `Butona basildi, sure olculuyor...` mesajı görünür ve süre ölçümü başlar.
3. Butonu **1 saniyeden kısa** sürede bırakırsanız basılı kalma süresi ve `[KISA BASMA]` komutu yazdırılır.
4. Butonu **1 saniye veya daha uzun** süre basılı tutup bırakırsanız basılı kalma süresi ve `[UZUN BASMA]` komutu yazdırılır.

```text
=== Proje 008: Akilli Dugme (Kisa / Uzun Basma - FSM) ===
1 saniyeden kisa basarsaniz KISA BASMA,
1 saniye ve uzeri basili tutarsaniz UZUN BASMA algilanir.

Butona basildi, sure olculuyor...
Basma Suresi: 240 ms -> Komut: [KISA BASMA] (Orn: Sonraki Oge / Onayla)
Butona basildi, sure olculuyor...
Basma Suresi: 1520 ms -> Komut: [UZUN BASMA] (Orn: Mod Degistir / Kapat)
```

<br>

## Kod (`008_kod.cpp`)

Projenin koduna klasördeki [`008_kod.cpp`](./008_kod.cpp) dosyasından ulaşabilirsiniz.
