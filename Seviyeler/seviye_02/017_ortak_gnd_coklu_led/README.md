# 017 - Ortak GND Hattı ve Çoklu LED (Trafik Lambası & PWM)

Bu projede breadboard kenarındaki ortak toprak (`-` / `GND`) şeridini kullanarak Deneyap Kart V2 Type-C üzerinden 3 harici LED'i düzenli şekilde bağlayacağız; çoklu çıkışla trafik lambası akışını ve harici pinlerde PWM (`analogWrite`) ile nefes efektini adım adım uygulayacağız.

<br>

## Proje Künyesi

| Özellik | Detay |
| :--- | :--- |
| **Gerekli Kart** | Deneyap Kart V2 Type-C |
| **Ekstra Donanım** | Breadboard, 3x harici LED (Kırmızı, Sarı, Yeşil), 3x 220 Ω direnç, jumper kablolar, USB Type-C kablosu |
| **Kullanılan Dahili Donanım** | Çıkış/PWM pinleri (`A0`, `A1`, `A2`), `GND` hattı ve Seri Port (`Serial`) |
| **Gerekli Kütüphane** | `deneyap.h` (Deneyap kart paketi ile birlikte gelir) |
| **Kullanılan Fonksiyon** | `Serial.begin()`, `Serial.println()`, `pinMode()`, `analogWrite()`, `delay()`, `tumLedleriKapat()` |
| **Kullanılan Yapı** | `setup()`, `loop()`, yardımcı fonksiyon, dizi (`array`) ve iç içe `for` döngüsü |

<br>

## Öğrenme Hedefleri

Bu projeyi tamamladığınızda şunları öğreneceksiniz:

- Breadboard kenarındaki uzun `(-)` şeridini ortak `GND` hattı olarak kullanıp kablo karmaşasını azaltmayı,
- Birden fazla harici LED için her hatta ayrı 220 Ω akım sınırlayıcı direnç bağlamayı,
- Analog etiketli `A0`, `A1` ve `A2` pinlerinin aynı zamanda dijital/PWM çıkış (`OUTPUT`) olarak da kullanılabildiğini görerek sıralı trafik lambası akışı kurmayı,
- `tumLedleriKapat()` yardımcı fonksiyonu ile tekrar eden kapatma satırlarını tek yerde toplamayı,
- Dizi ve iç içe `for` döngüsü kullanarak harici pinlerde `analogWrite()` (0–255) ile PWM parlaklık geçişi oluşturmayı.

<br>

## Bağlantı

Deneyap Kart V2 Type-C'yi USB Type-C kablosuyla bilgisayara bağlayın; breadboard kenarındaki ortak `(-)` şeridini kurup 3 LED ve 220 Ω dirençleri sırayla bağlayın:

- Kartın `GND` pininden jumper kablo ile breadboard kenarındaki uzun `(-)` şeridine geçerek **ortak GND hattını** oluşturun.
- **Kırmızı LED:** `A0` pininden 220 Ω direnç üzerinden LED'in **uzun bacağına (`+`)**, **kısa bacağını (`-`)** ise ortak `(-)` şeridine bağlayın.
- **Sarı LED:** `A1` pininden 220 Ω direnç üzerinden LED'in **uzun bacağına (`+`)**, **kısa bacağını (`-`)** ise ortak `(-)` şeridine bağlayın.
- **Yeşil LED:** `A2` pininden 220 Ω direnç üzerinden LED'in **uzun bacağına (`+`)**, **kısa bacağını (`-`)** ise ortak `(-)` şeridine bağlayın.

<p align="center">
  <img src="./docs/devre_semasi.svg" alt="Breadboard üzerinde ortak GND hattı ile A0, A1, A2 pinlerine bağlı 3 LED ve 220 Ω direnç şeması" width="600">
  <br>
  <em>Breadboard üzerinde ortak GND hattı, A0-A1-A2 pinleri, 220 Ω dirençler ve 3 harici LED bağlantısı</em>
</p>

<br>

## Beklenen Çıktı

Kodu karta yüklediğinizde breadboard üzerindeki 3 LED ve Seri Monitör (`115200` baud) şu sırayla çalışır:

1. **Kırmızı LED (`A0`)** tam parlaklıkta (`255`) **3 saniye** boyunca yanar (`[Trafik Lambasi] KIRMIZI - Dur`).
2. Kırmızı yanmaya devam ederken **Sarı LED (`A1`)** de açılır ve ikisi birlikte **1 saniye** yanar (`[Trafik Lambasi] KIRMIZI + SARI - Hazirlan`).
3. Kırmızı ve Sarı söner; **Yeşil LED (`A2`)** **2 saniye** boyunca yanar (`[Trafik Lambasi] YESIL - Gec`).
4. Tüm LED'ler **0,5 saniye** kapalı kaldıktan sonra **PWM nefes efekti** başlar (`[PWM Modu] Sirali Nefes Efekti Basliyor...`); Kırmızı, Sarı ve Yeşil LED'ler sırayla parlaklığını `0 → 255 → 0` aralığında (`5`'er adımla, `15 ms` aralıkla) yumuşakça değiştirip söner.
5. **0,5 saniye** beklemenin ardından tüm döngü baştan tekrarlanır.

```text
Proje 017 Basladi: Trafik Lambasi ve PWM Nefes Efekti
[Trafik Lambasi] KIRMIZI - Dur
[Trafik Lambasi] KIRMIZI + SARI - Hazirlan
[Trafik Lambasi] YESIL - Gec
[PWM Modu] Sirali Nefes Efekti Basliyor...
```

<br>

## Kod (`017_kod.cpp`)

Projenin koduna klasördeki [`017_kod.cpp`](./017_kod.cpp) dosyasından ulaşabilirsiniz.