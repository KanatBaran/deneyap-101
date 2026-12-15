# 010 - Kartın Gizli Sensörü: Hareketi Gör!

Bu projede ekstra kablo veya harici modül kullanmadan, Deneyap Kart V2 Type-C üzerindeki dahili **LSM6DSM** 6 eksenli hareket sensöründen (IMU) 3 eksenli ivme verilerini (`X`, `Y`, `Z`) okuyacak ve kartın hangi yöne eğildiğini **Seri Monitör** üzerinden canlı olarak izleyeceğiz.

<br>

## Proje Künyesi

| Özellik | Detay |
| :--- | :--- |
| **Gerekli Kart** | Deneyap Kart V2 Type-C |
| **Ekstra Donanım** | Yok (yalnızca USB Type-C kablosu) |
| **Kullanılan Dahili Donanım** | Dahili 6 eksenli hareket sensörü (`LSM6DSM` IMU), Seri Port (`UART` / `Serial`) |
| **Gerekli Kütüphane** | `deneyap.h`, `lsm6dsm.h` (Deneyap kart paketi ile birlikte gelir) |
| **Kullanılan Fonksiyon** | `Serial.begin()`, `Serial.print()`, `Serial.println()`, `IMU.begin()`, `IMU.readFloatAccelX()`, `IMU.readFloatAccelY()`, `IMU.readFloatAccelZ()`, `delay()`, `yonBelirle()` |

<br>

## Öğrenme Hedefleri

Bu projeyi tamamladığınızda şunları öğreneceksiniz:

- Kart üzerindeki dahili **LSM6DSM** hareket sensörünü `IMU.begin()` ile başlatmayı ve bağlantı kontrolü (`IMU_SUCCESS`) yapmayı,
- `readFloatAccelX()`, `readFloatAccelY()` ve `readFloatAccelZ()` fonksiyonlarıyla 3 eksendeki ivme/yerçekimi bileşenlerini **`g` cinsinden** okumayı,
- Karmaşık açı hesaplarına girmeden belirlenen bir eşik değeri (`EGIM_ESIGI = 0.35f`) ile kartın düz, sağa/sola/öne/arkaya eğik veya ters durduğunu tespit etmeyi,
- `Serial.print(deger, 2)` kullanarak ondalıklı sensör verilerini virgülden sonra 2 basamakla düzenli biçimde Seri Monitör'e yazdırmayı.

<br>

## Bağlantı

Deneyap Kart V2 Type-C'yi USB Type-C kablosuyla bilgisayara bağlamanız yeterlidir. **LSM6DSM** hareket sensörü kartın üzerinde yerleşik olarak bulunduğundan harici kablo veya devre kurulumu gerekmez. Kodu yükledikten sonra kartı elinizde sağa, sola, öne, arkaya eğerek veya ters çevirerek değerlerin değişimini gözlemleyebilirsiniz.

<br>

## Beklenen Çıktı

Kodu karta yükledikten sonra **Seri Monitör**'ü **115200 baud** hızında açtığınızda:

1. Dahili IMU sensörü başlatılır ve başlangıç mesajı yazdırılır.
2. Her `250 ms`'de bir `X`, `Y`, `Z` eksenlerinin anlık ivme değerleri ve hesaplanan duruş yönü ekrana yazdırılır.
3. Kart masada düz dururken yerçekimi `Z` ekseninde yaklaşık `1.00` olarak okunur (`Durum: Duz`); kartı farklı yönlere eğdiğinizde veya ters çevirdiğinizde durum metni anında güncellenir.

```text
=== Proje 010: Hareketi Gor (Yon Destekli) ===
X: 0.01 | Y: -0.02 | Z: 1.00  -->  Durum: Duz
X: 0.58 | Y: 0.03 | Z: 0.81  -->  Durum: Saga Egik (X+)
X: -0.62 | Y: -0.01 | Z: 0.78  -->  Durum: Sola Egik (X-)
X: 0.04 | Y: 0.54 | Z: 0.84  -->  Durum: One Egik (Y+)
X: -0.03 | Y: -0.51 | Z: 0.85  -->  Durum: Arkaya Egik (Y-)
X: 0.02 | Y: -0.05 | Z: -0.98  -->  Durum: Ters Duruyor
```

<br>

## Kod (`010_kod.cpp`)

Projenin koduna klasördeki [`010_kod.cpp`](./010_kod.cpp) dosyasından ulaşabilirsiniz.
