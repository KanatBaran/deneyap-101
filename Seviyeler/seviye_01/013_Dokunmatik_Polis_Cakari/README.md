# 013 - Dokunmatik Polis Çakarı (Kapasitif Dokunma)

Bu projede ekstra kablo veya harici buton kullanmadan, Deneyap Kart V2 Type-C üzerindeki dahili kapasitif dokunma pinini (`A0`) `touchRead()` fonksiyonu ile okuyarak parmak dokunuşunu algılayan ve dokunulduğu sürece dahili **RGB LED** üzerinden **kırmızı–mavi polis çakarı** efekti üreten bir uygulama yapacağız.

<br>

## Proje Künyesi

| Özellik | Detay |
| :--- | :--- |
| **Gerekli Kart** | Deneyap Kart V2 Type-C |
| **Ekstra Donanım** | Yok (yalnızca USB Type-C kablosu) |
| **Kullanılan Dahili Donanım** | Dahili kapasitif dokunma pini (`A0`), dahili adreslenebilir RGB LED (`RGBLED`), Seri Port (`UART` / `Serial`) |
| **Gerekli Kütüphane** | `deneyap.h` (Deneyap kart paketi ile birlikte gelir) |
| **Kullanılan Fonksiyon** | `Serial.begin()`, `Serial.print()`, `Serial.println()`, `touchRead()`, `neopixelWrite()`, `delay()` |

<br>

## Öğrenme Hedefleri

Bu projeyi tamamladığınızda şunları öğreneceksiniz:

- Deneyap Kart V2 Type-C üzerindeki kapasitif dokunma pininden (`A0`) `touchRead()` fonksiyonu ile anlık dokunma değerini okumayı,
- ESP32-S3 tabanlı kartta dokunma algılandığında okunan kapasitif değerin yükseldiğini Seri Monitör üzerinden gözlemlemeyi,
- Boşta ve dokunurken okunan değerlerin ortalamasına göre bir eşik değeri (`DOKUNMA_ESIGI = 40000`) belirleyerek `if / else` koşuluyla karar vermeyi,
- Dahili adreslenebilir RGB LED'i (`RGBLED`) `neopixelWrite()` ile sürerek kırmızı ve mavi renkler arasında belirli aralıklarla (`CAKAR_SURESI_MS = 150 ms`) geçiş yapmayı.

<br>

## Bağlantı

Deneyap Kart V2 Type-C'yi USB Type-C kablosuyla bilgisayara bağlamanız yeterlidir. Kapasitif dokunma pini (`A0`) ve adreslenebilir **RGB LED** kartın üzerinde yerleşik olarak bulunduğundan harici devre kurulumu gerekmez. Kodu yükledikten sonra kart üzerindeki **`A0`** pinine parmağınızla dokunarak polis çakarı efektini başlatabilir, elinizi çektiğinizde LED'in söndüğünü gözlemleyebilirsiniz.

<br>

## Beklenen Çıktı

Kodu karta yükledikten sonra **Seri Monitör**'ü **115200 baud** hızında açtığınızda:

1. Dahili RGB LED başlangıçta söner ve başlangıç bilgilendirme mesajı Seri Monitör'e yazdırılır.
2. `A0` pininden okunan anlık kapasitif değer sürekli olarak `A0 Degeri: ...` biçiminde Seri Monitör'de görüntülenir.
3. `A0` pinine dokunulmadığında değer `40000` eşiğinin altında kalır ve dahili RGB LED kapalı tutulur.
4. `A0` pinine dokunulduğunda okunan değer `40000` eşiğinin üzerine çıkar ve dahili RGB LED `150 ms` aralıklarla sırayla **kırmızı** ve **mavi** yanıp söner.

```text
========================================
Proje 013: Dokunmatik Polis Cakari
Cakari calistirmak icin A0 pinine dokunun!
========================================
A0 Degeri: 24510
A0 Degeri: 24485
A0 Degeri: 68320
A0 Degeri: 71240
A0 Degeri: 24530
```

<br>

## Kod (`013_kod.cpp`)

Projenin koduna klasördeki [`013_kod.cpp`](./013_kod.cpp) dosyasından ulaşabilirsiniz.
