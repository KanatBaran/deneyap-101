# 012 - Basit Dijital Su Terazisi (Dahili RGB LED Destekli)

Bu projede ekstra kablo veya harici modül kullanmadan, Deneyap Kart V2 Type-C üzerindeki dahili **LSM6DSM** hareket sensörünün (IMU) `X` ve `Y` eksenlerindeki ivme değerlerini karşılaştırarak yüzeyin düz olup olmadığını kontrol eden, durumu hem **Seri Monitör**'de gösteren hem de dahili **RGB LED** ile anlık görsel geri bildirim (düzken **yeşil**, eğikken **kırmızı**) veren bir dijital su terazisi yapacağız.

<br>

## Proje Künyesi

| Özellik | Detay |
| :--- | :--- |
| **Gerekli Kart** | Deneyap Kart V2 Type-C |
| **Ekstra Donanım** | Yok (yalnızca USB Type-C kablosu) |
| **Kullanılan Dahili Donanım** | Dahili 6 eksenli hareket sensörü (`LSM6DSM` IMU), dahili adreslenebilir RGB LED (`RGBLED`), Seri Port (`UART` / `Serial`) |
| **Gerekli Kütüphane** | `deneyap.h`, `lsm6dsm.h` (Deneyap kart paketi ile birlikte gelir) |
| **Kullanılan Fonksiyon** | `Serial.begin()`, `Serial.print()`, `Serial.println()`, `IMU.begin()`, `IMU.readFloatAccelX()`, `IMU.readFloatAccelY()`, `neopixelWrite()`, `fabs()`, `delay()`, `rgbAyarla()` |

<br>

## Öğrenme Hedefleri

Bu projeyi tamamladığınızda şunları öğreneceksiniz:

- Karmaşık trigonometrik açı hesaplarına girmeden `X` (sağ–sol) ve `Y` (ileri–geri) eksenlerindeki ivme bileşenlerini doğrudan bir tolerans eşiğiyle (`EGIM_ESIGI = 0.15f`) karşılaştırarak eğim yönünü belirlemeyi,
- Mantıksal `&&` (VE) operatörü ile `fabs()` fonksiyonunu birleştirerek her iki eksenin de aynı anda tolerans aralığında (`±0.15 g`) olup olmadığını (`bool tamDuz`) sınamayı,
- Deneyap Kart V2 Type-C üzerindeki tek pinli adreslenebilir dahili RGB LED'i (`RGBLED`) `neopixelWrite()` ile sürerek IMU ve Seri Port ile hiçbir pin çakışması yaşamadan görsel durum göstergesi oluşturmayı,
- `EGIM_ESIGI` sabitini değiştirerek su terazisinin hassasiyetini kullanım amacına göre kalibre etmeyi.

<br>

## Bağlantı

Deneyap Kart V2 Type-C'yi USB Type-C kablosuyla bilgisayara bağlamanız yeterlidir. **LSM6DSM** hareket sensörü ve adreslenebilir **RGB LED** kartın üzerinde yerleşik olarak bulunduğundan harici devre kurulumu gerekmez. Kodu yükledikten sonra kartı ölçmek istediğiniz yüzeye koyarak veya elinizde hafifçe eğerek LED renginin ve Seri Monitör çıktısının değişimini gözlemleyebilirsiniz.

<br>

## Beklenen Çıktı

Kodu karta yükledikten sonra **Seri Monitör**'ü **115200 baud** hızında açtığınızda:

1. Dahili RGB LED başlangıçta sıfırlanır, IMU sensörü başlatılır ve ayarlanan tolerans eşiği (`+/- 0.15 g`) ekrana yazdırılır.
2. Her `150 ms`'de bir `X` ve `Y` eksenlerinin ivme değerleri ile yön durumları (`DUZ`, `SAGA EGIK`, `SOLA EGIK`, `ILERI EGIK`, `GERI EGIK`) güncellenir.
3. Kart hem `X` hem `Y` ekseninde `±0.15 g` aralığındaysa dahili RGB LED **yeşil** yanar (`[TAM DUZ / YESIL]`); herhangi bir yöne eğildiğinde **kırmızı** yanar (`[EGIK / KIRMIZI]`).

```text
=== Proje 012: Basit Dijital Su Terazisi (RGB LED Destekli) ===
Tolerans Esigi: +/- 0.15 g
Tam Duz: YESIL LED  |  Egik: KIRMIZI LED

X: 0.01 (DUZ)  |  Y: -0.02 (DUZ)  ==> [TAM DUZ / YESIL]
X: 0.34 (SAGA EGIK)  |  Y: 0.03 (DUZ)  ==> [EGIK / KIRMIZI]
X: -0.28 (SOLA EGIK)  |  Y: 0.24 (ILERI EGIK)  ==> [EGIK / KIRMIZI]
X: 0.04 (DUZ)  |  Y: -0.31 (GERI EGIK)  ==> [EGIK / KIRMIZI]
```

<br>

## Kod (`012_kod.cpp`)

Projenin koduna klasördeki [`012_kod.cpp`](./012_kod.cpp) dosyasından ulaşabilirsiniz.
