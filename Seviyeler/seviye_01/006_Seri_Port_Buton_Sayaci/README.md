# 006 - Bilgisayarla Konuşan Kart (Buton Sayacı)

Bu projede ekstra kablo veya parça kullanmadan, Deneyap Kart üzerindeki dahili **GPKEY** butonuna her bastığınızda sayacı artırıp sonucu **Seri Port** üzerinden bilgisayardaki Seri Monitör'e biçimli şekilde yazdıracağız.

<br>

## Proje Künyesi

| Özellik | Detay |
| :--- | :--- |
| **Gerekli Kart** | Deneyap Kart |
| **Hedef Kitle / Seviye** | Ortaokul & Lise — Seviye 1 |
| **Ekstra Donanım** | Yok (yalnızca USB kablosu) |
| **Kullanılan Dahili Donanım** | Dahili buton (`GPKEY`), Seri Port (`UART` / `Serial`) |
| **Gerekli Kütüphane** | `deneyap.h` (Deneyap kart paketi ile birlikte gelir) |
| **Kullanılan Fonksiyonlar** | `Serial.begin()`, `Serial.print()`, `Serial.println()`, `pinMode()`, `digitalRead()`, `delay()` |
| **Tahmini Süre / Zorluk** | 25 Dakika — Kolay |

<br>

## Öğrenme Hedefleri

Bu projeyi tamamladığınızda şunları öğreneceksiniz:

- `Serial.begin(115200)` ile mikrodenetleyici ve bilgisayar arasında Seri Port haberleşmesini başlatmayı,
- `Serial.print()` ve `Serial.println()` farkını kullanarak anlaşılır ve biçimli çıktılar oluşturmayı,
- Bir sayaç değişkeni (`butonSayaci`) ile her basışta değeri artırmayı,
- Kod içi hata ayıklama (*debugging*) ve veri izleme için Seri Monitör'ü kullanmayı.

<br>

## Bağlantı ve Donanım Notu

Deneyap Kart'ı USB kablosuyla bilgisayara bağlamanız yeterlidir. Girdi için kart üzerindeki **GPKEY** butonunu kullanacağız *(RESET ve BOOT butonlarıyla karıştırmayın)*.

> **Pin Paylaşımı Uyarısı:** Bu projeden itibaren **Seri Port (`RX`/`TX`)** aktif olduğu için dahili RGB LED ile birlikte kullanılmamalıdır.

<br>

## Beklenen Çıktı

Kodu yükledikten sonra **Seri Monitör**'ü açıp hızı **115200 baud** olarak ayarladığınızda:

1. Kart açıldığında başlangıç mesajı ve `Baslangic Sayaci: 0` görünür.
2. **GPKEY** butonuna 1. kez bastığınızda `Butona basildi! Toplam Basma Sayisi: 1` yazdırılır.
3. Butona her bastığınızda sayaç birer birer artarak Seri Monitör'de listelenir.

<br>

## Sık Karşılaşılan Hatalar

- **Seri Monitör'de anlamsız karakterler görünmesi:** Seri Monitör'deki baud rate değerinin kodun içindeki `115200` ile aynı olduğundan emin olun.
- **Tek basışta sayacın birden fazla artması:** Butonun mekanik sıçraması (*debounce*) veya butonu uzun basılı tutma nedeniyle sayım hızlanabilir; `DEBOUNCE_SURESI_MS` değerini ihtiyacınıza göre ayarlayabilirsiniz.
- **GPKEY pin adı hatası:** Kart paketindeki pin tanımlarını (`pins_arduino.h`) ve seçili kart profilini kontrol edin.

<br>

## Kod (`006_kod.cpp`)

Projenin koduna klasördeki [`006_kod.cpp`](./006_kod.cpp) dosyasından ulaşabilirsiniz.
```[cite: 4, 9]