# 011 - Sarsıntı / Deprem Dedektörü

Bu projede ekstra kablo veya harici sensör kullanmadan, Deneyap Kart V2 Type-C üzerindeki dahili **LSM6DSM** hareket sensöründen (IMU) ardışık ivme ölçümleri arasındaki ani değişimleri hesaplayacak ve belirlenen eşik değeri aşıldığında **Seri Monitör** üzerinden uyarı veren bir sarsıntı / deprem dedektörü yapacağız.

<br>

## Proje Künyesi

| Özellik | Detay |
| :--- | :--- |
| **Gerekli Kart** | Deneyap Kart V2 Type-C |
| **Ekstra Donanım** | Yok (yalnızca USB Type-C kablosu) |
| **Kullanılan Dahili Donanım** | Dahili 6 eksenli hareket sensörü (`LSM6DSM` IMU), Seri Port (`UART` / `Serial`) |
| **Gerekli Kütüphane** | `deneyap.h`, `lsm6dsm.h` (Deneyap kart paketi ile birlikte gelir) |
| **Kullanılan Fonksiyon** | `Serial.begin()`, `Serial.print()`, `Serial.println()`, `IMU.begin()`, `IMU.readFloatAccelX()`, `IMU.readFloatAccelY()`, `IMU.readFloatAccelZ()`, `fabs()`, `delay()` |

<br>

## Öğrenme Hedefleri

Bu projeyi tamamladığınızda şunları öğreneceksiniz:

- Kartın duruş açısından bağımsız olarak **ani hareket ve titreşimleri** yakalamak için bir önceki ivme ölçümü (`oncekiX`, `oncekiY`, `oncekiZ`) ile güncel ölçüm arasındaki farkı hesaplamayı,
- İlk açılışta yanlış alarm üretilmemesi için `setup()` içinde başlangıç referans değerlerini okumayı,
- `fabs()` fonksiyonu ile eksenlerdeki negatif veya pozitif yönlü değişimlerin **mutlak değerini** alarak toplam sarsıntı şiddetini (`toplamDegisim`) elde etmeyi,
- Eşik değeri (*threshold*, `SARSINTI_ESIGI = 0.35f`) karşılaştırmasıyla alarm tetikleme mantığını kurmayı ve hassasiyeti ihtiyaca göre ayarlamayı.

<br>

## Bağlantı

Deneyap Kart V2 Type-C'yi USB Type-C kablosuyla bilgisayara bağlamanız yeterlidir. **LSM6DSM** hareket sensörü kartın üzerinde yerleşik olarak bulunduğundan harici devre kurulumu gerekmez. Kodu yükledikten sonra kartı düz bir masaya bırakıp masaya hafifçe vurarak veya kartı sarsarak alarm tepkisini test edebilirsiniz.

<br>

## Beklenen Çıktı

Kodu karta yükledikten sonra **Seri Monitör**'ü **115200 baud** hızında açtığınızda:

1. Dahili IMU sensörü başlatılır, başlangıç referans ivme değerleri alınır ve ayarlanan eşik değeri ekrana yazdırılır.
2. Kart sabit dururken her `100 ms`'de bir `Durum: Normal` bilgisi ve anlık değişim miktarı gösterilir.
3. Masaya vurulduğunda veya kart sarsıldığında toplam ivme değişimi `0.35 g` eşiğini aşar, `[ALARM!] SARSINTI ALGILANDI!` uyarısı ve sarsıntı şiddeti ekrana yazdırılır.

```text
=== Proje 011: Sarsinti / Deprem Dedektoru ===
Ayarlanan Esik Degeri: 0.35 g
Sistem izlemede... Karti sabit bir zemine birakin.

Durum: Normal  |  Degisim: 0.01 g
Durum: Normal  |  Degisim: 0.02 g
[ALARM!] SARSINTI ALGILANDI!  |  Siddet: 0.74 g
[ALARM!] SARSINTI ALGILANDI!  |  Siddet: 0.48 g
Durum: Normal  |  Degisim: 0.02 g
```

<br>

## Kod (`011_kod.cpp`)

Projenin koduna klasördeki [`011_kod.cpp`](./011_kod.cpp) dosyasından ulaşabilirsiniz.
