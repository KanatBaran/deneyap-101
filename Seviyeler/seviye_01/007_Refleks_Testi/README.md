# 007 - Refleks Testi (millis() Kronometresi)

Bu projede ekstra kablo veya parça kullanmadan, Deneyap Kart üzerindeki dahili **GPKEY** butonu ve **Seri Port** ile **`delay()` kullanmadan `millis()` fonksiyonuyla** zaman ölçen bir refleks testi yapacağız.

<br>

## Proje Künyesi

| Özellik | Detay |
| :--- | :--- |
| **Gerekli Kart** | Deneyap Kart |
| **Ekstra Donanım** | Yok (yalnızca USB kablosu) |
| **Kullanılan Dahili Donanım** | Dahili buton (`GPKEY`), Seri Port (`UART` / `Serial`) |
| **Gerekli Kütüphane** | `deneyap.h` (Deneyap kart paketi ile birlikte gelir) |
| **Kullanılan Fonksiyonlar** | `millis()`, `Serial.begin()`, `Serial.print()`, `Serial.println()`, `pinMode()`, `digitalRead()`, `delay()`, `yeniTuruBaslat()` |

<br>

## Öğrenme Hedefleri

Bu projeyi tamamladığınızda şunları öğreneceksiniz:

- `delay()` yerine `millis()` kullanarak işlemciyi kilitlemeyen (**bloklamayan / non-blocking**) zamanlama kurmayı,
- İki zaman anı arasındaki farkla (`simdiMs - hedefBaslangicMs`) milisaniye düzeyinde süre ölçmeyi,
- Bekleme ve ölçüm aşamalarını ayırarak temel bir durum akışı oluşturmayı,
- Bloklamayan zamanlama mantığının web sunucuları, sensör zamanlamaları ve FreeRTOS gibi ileri konulara nasıl temel oluşturduğunu kavramayı.

<br>

## Bağlantı ve Donanım Notu

Deneyap Kart'ı USB kablosuyla bilgisayara bağlamanız yeterlidir. Tepki vermek için kart üzerindeki **GPKEY** butonunu kullanacağız *(RESET ve BOOT butonlarıyla karıştırmayın)*.

> **Pin Paylaşımı Uyarısı:** Seri Port (`RX`/`TX`) aktif olduğu için dahili RGB LED ile birlikte kullanılmamalıdır.

<br>

## Beklenen Çıktı

Kodu yükledikten sonra **Seri Monitör**'ü **115200 baud** hızında açtığınızda:

1. Tur başladığında bekleme mesajı yazdırılır ve `delay()` kullanılmadan zaman takip edilir.
2. Süre dolduğunda `>>> HEMEN BAS! (GPKEY'e bas) <<<` mesajı görünür ve kronometre tutulur.
3. **GPKEY** butonuna bastığınızda tepki süreniz `Refleks Suren: ... ms` biçiminde yazdırılır ve yeni tur başlar; erken basarsanız uyarı mesajı çıkar.

<br>

## Kod (`007_kod.cpp`)

Projenin koduna klasördeki [`007_kod.cpp`](./007_kod.cpp) dosyasından ulaşabilirsiniz.