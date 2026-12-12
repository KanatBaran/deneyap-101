# 019 - Potansiyometre ile Analog Okuma ve LED Parlaklığı

Bu projede breadboard üzerine yerleştireceğimiz potansiyometreden **12-bit analog veri (`0–4095`)** okuyacak ve okunan değeri `map()` fonksiyonuyla ölçekleyerek harici LED'in parlaklığını **PWM (`0–255`)** ile kontrol edeceğiz.

<br>

## Proje Künyesi

| Özellik | Detay |
| :--- | :--- |
| **Gerekli Kart** | Deneyap Kart V2 Type-C |
| **Ekstra Donanım** | Breadboard, 1x 10 kΩ potansiyometre, 1x harici LED, 1x 220 Ω direnç, jumper kablolar, USB Type-C kablosu |
| **Kullanılan Dahili Donanım** | Analog giriş pini (`D0`), PWM çıkış pini (`A0`), `3V3`, `GND` ve Seri Port (`Serial`) |
| **Gerekli Kütüphane** | `deneyap.h` (Deneyap kart paketi ile birlikte gelir) |
| **Kullanılan Fonksiyon** | `Serial.begin()`, `Serial.print()`, `Serial.println()`, `pinMode()`, `analogRead()`, `map()`, `constrain()`, `analogWrite()`, `delay()` |
| **Kullanılan Yapı** | `setup()`, `loop()`, sabit tanımları (`constexpr`) |

<br>

## Öğrenme Hedefleri

Bu projeyi tamamladığınızda şunları öğreneceksiniz:

- 3 bacaklı potansiyometreyi breadboard üzerinde doğru satırlara yerleştirip **3,3 V gerilim bölücü** olarak bağlamayı,
- `analogRead()` ile Deneyap Kart'ın **12-bit ADC** çözünürlüğünde (`0–4095`) analog değer okumayı,
- `map()` fonksiyonuyla `0–4095` aralığındaki ham sensör verisini `0–255` PWM parlaklık aralığına dönüştürmeyi,
- `analogWrite()` ile harici LED'in parlaklığını kademeli olarak artırıp azaltmayı,
- Seri Monitör üzerinden ham ADC değerini ve ölçeklenmiş parlaklık değerini eşzamanlı izlemeyi.

<br>

## Bağlantı

Deneyap Kart V2 Type-C'yi USB Type-C kablosuyla bilgisayara bağlamadan önce breadboard üzerinde giriş (potansiyometre) ve çıkış (LED) hatlarını kurun:

> **3,3 V Analog Giriş Uyarısı:** Potansiyometrenin kenar besleme bacağını kesinlikle **`3V3`** pinine bağlayın. Kart üzerindeki `5V` pini yalnızca 5 V ile çalışan harici modüllere güç vermek içindir; Deneyap Kart'ın **sinyal/okuma (GPIO ve ADC) pinleri** ise en fazla **3,3 V** kabul eder ve bu pinlere 5 V uygulanması işlemciye zarar verebilir.

- **Ortak Güç ve Toprak Şeritleri:** Kartın `3V3` pininden breadboard'un `(+)` şeridine, `GND` pininden ise `(-)` şeridine jumper kablo çekin.
- **Potansiyometre (`D0`):** 3 bacağı breadboard'da farklı satırlara takın. Kenar bacaklardan birini `(+)` (`3V3`) şeridine, diğer kenar bacağı `(-)` (`GND`) şeridine, **orta bacağı** ise Deneyap Kart'taki **`D0`** pinine bağlayın. *(Çevirme yönü ters gelirse yalnızca iki kenar kablosunu yer değiştirin.)*
- **Harici LED ve 220 Ω Direnç (`A0`):** Kartın **`A0`** pininden 220 Ω direnç üzerinden LED'in **uzun bacağına (`+` / anot)**, LED'in **kısa bacağını (`-` / katot)** ise ortak `(-)` (`GND`) şeridine bağlayın.

<p align="center">
  <img src="./docs/devre_semasi.svg" alt="Breadboard üzerinde D0 pinine bağlı potansiyometre ve A0 pinine 220 Ω dirençle bağlı harici LED şeması" width="600">
  <br>
  <em>Breadboard üzerinde potansiyometre (3V3 - D0 - GND) ve harici LED (A0 - 220 Ω - GND) bağlantısı</em>
</p>

<br>

## Beklenen Çıktı

Kodu karta yüklediğinizde breadboard üzerindeki devre ve **Seri Monitör** (**115200 baud**) şu şekilde çalışır:

1. Potansiyometrenin düğmesini bir uca çevirdiğinizde okunan değer `0`'a iner ve harici LED tamamen **söner**.
2. Düğmeyi ortalara doğru çevirdikçe LED parlaklığı kademeli olarak **artar**.
3. Düğmeyi diğer uca getirdiğinizde okunan değer `4095`'e ulaşır ve LED **tam parlaklıkta** yanar.

```text
=== Proje 019: Potansiyometre ile Analog Okuma ve LED Parlakligi ===
Pot (D0) ADC: 4095  |  LED Parlaklik (0-255): 255
Pot (D0) ADC: 2835  |  LED Parlaklik (0-255): 176
Pot (D0) ADC: 1273  |  LED Parlaklik (0-255): 79
Pot (D0) ADC: 0     |  LED Parlaklik (0-255): 0
```

<br>

## Kod (`019_kod.cpp`)

Projenin koduna klasördeki [`019_kod.cpp`](./019_kod.cpp) dosyasından ulaşabilirsiniz.