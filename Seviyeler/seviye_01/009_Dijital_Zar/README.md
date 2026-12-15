# 009 - Dijital Zar (Etkileşimli Mini Oyun)

Bu projede ekstra kablo veya parça kullanmadan, Deneyap Kart V2 Type-C üzerindeki dahili **GPKEY** butonuna her bastığınızda `1–6` arasında rastgele bir zar değeri üreten ve zarın üst yüzünü **Seri Monitör**'de karakterlerle görsel olarak çizen etkileşimli bir mini oyun yapacağız.

<br>

## Proje Künyesi

| Özellik | Detay |
| :--- | :--- |
| **Gerekli Kart** | Deneyap Kart V2 Type-C |
| **Ekstra Donanım** | Yok (yalnızca USB Type-C kablosu) |
| **Kullanılan Dahili Donanım** | Dahili buton (`GPKEY`), Seri Port (`UART` / `Serial`) |
| **Gerekli Kütüphane** | `deneyap.h` (Deneyap kart paketi ile birlikte gelir) |
| **Kullanılan Fonksiyon** | `Serial.begin()`, `Serial.print()`, `Serial.println()`, `pinMode()`, `digitalRead()`, `millis()`, `randomSeed()`, `random()`, `delay()`, `zarAt()`, `zarSonucunuYazdir()` |

<br>

## Öğrenme Hedefleri

Bu projeyi tamamladığınızda şunları öğreneceksiniz:

- `random(1, 7)` fonksiyonunun alt sınırı dahil (`1`), üst sınırı hariç (`7`) tutarak `1–6` aralığında rastgele tam sayı ürettiğini,
- Kart her açıldığında hep aynı sayı dizisinin üretilmemesi için butona basılma anındaki süreyi (`millis()`) `randomSeed()` ile rastgelelik tohumu (*seed*) olarak kullanmayı,
- Kodu görevlerine göre parçalara ayırarak değer döndüren (`int zarAt()`) ve parametre alıp çıktı üreten (`void zarSonucunuYazdir(int gelenSayi)`) kendi fonksiyonlarınızı yazmayı,
- `switch-case` yapısıyla gelen zar sayısına göre Seri Monitör'de karakter tabanlı görsel zar yüzeyi çizmeyi,
- `while` beklemesi ve `DEBOUNCE_SURESI_MS` gecikmesiyle butona basılı tutulduğunda art arda zar atılmasını ve mekanik buton sıçramasını (*debounce*) önlemeyi.

<br>

## Bağlantı

Deneyap Kart V2 Type-C'yi USB Type-C kablosuyla bilgisayara bağlamanız yeterlidir. Zar atmak için kart üzerindeki **GPKEY** (kullanıcı butonu) düğmesini kullanacağız *(RESET ve BOOT butonlarıyla karıştırmamaya dikkat edin)*.

<br>

## Beklenen Çıktı

Kodu karta yükledikten sonra **Seri Monitör**'ü **115200 baud** hızında açtığınızda:

1. Başlangıçta karşılama başlığı ve yönlendirme mesajı ekrana yazdırılır.
2. **GPKEY** butonuna her bastığınızda kaçıncı atış olduğu, `1–6` arasında gelen rastgele zar sayısı ve zarın üst yüzünün çizimi Seri Monitör'de gösterilir.
3. Butonu basılı tutsanız bile bırakana kadar yeni atış yapılmaz; her basıp bırakmada tek bir zar atılır.

```text
=== Proje 009: Dijital Zar Oyunu ===
Zar atmak icin GPKEY butonuna basin!
-------------------------
1. Atis -> Gelen Zar: 5
[o   o]
[  o  ]
[o   o]
-------------------------
2. Atis -> Gelen Zar: 2
[o    ]
[     ]
[    o]
```

<br>

## Kod (`009_kod.cpp`)

Projenin koduna klasördeki [`009_kod.cpp`](./009_kod.cpp) dosyasından ulaşabilirsiniz.
