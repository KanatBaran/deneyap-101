# 008 - Akıllı Düğme (Kısa / Uzun Basma)

Bu projede ekstra kablo veya parça kullanmadan, Deneyap Kart üzerindeki dahili **GPKEY** butonu ve **Seri Port** ile tek bir düğmeden **kısa basma** ve **uzun basma** komutlarını ayırt eden akıllı bir düğme sistemi yapacağız.

<br>

## Proje Künyesi

| Özellik | Detay |
| :--- | :--- |
| **Gerekli Kart** | Deneyap Kart |
| **Ekstra Donanım** | Yok (yalnızca USB kablosu) |
| **Kullanılan Dahili Donanım** | Dahili buton (`GPKEY`), Seri Port (`UART` / `Serial`) |
| **Gerekli Kütüphane** | `deneyap.h` (Deneyap kart paketi ile birlikte gelir) |
| **Kullanılan Fonksiyonlar** | `millis()`, `Serial.begin()`, `Serial.print()`, `Serial.println()`, `pinMode()`, `digitalRead()`, `delay()`, `basmaSonucunuYazdir()` |

<br>

## Öğrenme Hedefleri

Bu projeyi tamamladığınızda şunları öğreneceksiniz:

- Bir düğmenin **basılma anı (`HIGH -> LOW`)** ile **bırakılma anı (`LOW -> HIGH`)** arasındaki süreyi `millis()` ile hesaplamayı,
- Basit bir **Sonlu Durum Makinesi (FSM - Finite State Machine)** kurarak sistemi `BOSTA (0)` ve `BASILI (1)` durumları arasında yönetmeyi,
- Eşik değeri (`UZUN_BASMA_ESIK_MS`) kullanarak tek bir fiziksel butondan iki farklı kullanıcı komutu üretmeyi,
- Kulaklık, akıllı saat ve beyaz eşya gibi tek tuşlu gerçek cihaz arayüzlerinin temel çalışma mantığını kavramayı.

<br>

## Bağlantı ve Donanım Notu

Deneyap Kart'ı USB kablosuyla bilgisayara bağlamanız yeterlidir. Komut göndermek için kart üzerindeki **GPKEY** butonunu kullanacağız *(RESET ve BOOT butonlarıyla karıştırmayın)*.

> **Pin Paylaşımı Uyarısı:** Seri Port (`RX`/`TX`) aktif olduğu için dahili RGB LED ile birlikte kullanılmamalıdır.

> **Tasarım Önerisi:** Kodu incelemeden veya kendi sürenizi ayarlamadan önce `BOSTA -> (Basıldı) -> BASILI -> (Bırakıldı) -> BOSTA` geçişlerini kağıt üzerinde iki yuvarlak ve oklarla çizerek durum makinesi mantığını somutlaştırabilirsiniz.

<br>

## Beklenen Çıktı

Kodu yükledikten sonra **Seri Monitör**'ü **115200 baud** hızında açtığınızda:

1. **GPKEY** butonuna basıp **1 saniyeden kısa** sürede bıraktığınızda:
   ```text
   Butona basildi, sure olculuyor...
   Basma Suresi: 240 ms -> Komut: [KISA BASMA] (Orn: Sonraki Oge / Onayla)