# 016 - Breadboard ve Jumper Mantığı (İlk Harici LED)

Bu projede breadboard ve jumper kablolar kullanarak Deneyap Kart V2 Type-C üzerinden ilk harici LED devresini kuracağız; breadboard bağlantı mantığını, LED bacak yönünü ve 220 Ω direncin koruyucu görevini adım adım uygulayacağız.

<br>

## Proje Künyesi

| Özellik | Detay |
| :--- | :--- |
| **Gerekli Kart** | Deneyap Kart V2 Type-C |
| **Ekstra Donanım** | Breadboard, 1x harici LED, 1x 220 Ω direnç, jumper kablolar, USB Type-C kablosu |
| **Kullanılan Dahili Donanım** | Dijital çıkış pini (`D0`) ve `GND` hattı |
| **Gerekli Kütüphane** | `deneyap.h` (Deneyap kart paketi ile birlikte gelir) |
| **Kullanılan Fonksiyon** | `pinMode()`, `digitalWrite()`, `delay()` |
| **Kullanılan Yapı** | `setup()` ve `loop()` sıralı zamanlama yapısı |

<br>

## Öğrenme Hedefleri

Bu projeyi tamamladığınızda şunları öğreneceksiniz:

- Breadboard üzerinde yatay satır bağlantılarının nasıl çalıştığını ve ortadaki oluğun iki yakayı ayırdığını,
- Erkek-erkek jumper kablolarla karttaki pini ve `GND` hattını breadboard satırlarına taşımayı,
- LED'in uzun bacağı (`+` / anot) ile kısa bacağı (`-` / katot) arasındaki yön farkını ayırt etmeyi,
- 220 Ω akım sınırlayıcı direncin LED ve kart pini için neden gerekli olduğunu,
- `pinMode()`, `digitalWrite()` ve `delay()` ile harici LED'i düzenli aralıklarla yakıp söndürmeyi.

<br>

## Bağlantı

Deneyap Kart V2 Type-C'yi USB Type-C kablosuyla bilgisayara bağlayın; breadboard ve jumper kablolarla harici LED ile 220 Ω direnci sırayla bağlayın:

- `D0` pininden jumper kablo ile breadboard'da boş bir satıra geçin.
- 220 Ω direncin bir bacağını `D0` hattının geldiği satıra, diğer bacağını LED'in **uzun bacağının (`+`)** bulunduğu farklı bir satıra takın.
- LED'in **kısa bacağını (`-`)** ayrı bir satıra takın ve jumper kablo ile kartın `GND` pinine bağlayın.

<p align="center">
  <img src="./docs/devre_semasi.svg" alt="Breadboard üzerinde harici LED ve 220 Ω direnç bağlantı şeması" width="600">
  <br>
  <em>Breadboard üzerinde D0 pini, 220 Ω direnç ve harici LED bağlantısı</em>
</p>

<br>

## Beklenen Çıktı

Kodu karta yüklediğinizde breadboard üzerindeki harici LED:

1. `D0` pini `HIGH` olduğunda 220 Ω direnç üzerinden beslenerek **1 saniye** boyunca **yanar**.
2. Ardından `D0` pini `LOW` durumuna geçer ve LED **1 saniye** boyunca **söner**.
3. Bu döngü kart enerjili olduğu sürece düzenli bir ritimle tekrarlanır.

<p align="center">
  <img src="./docs/calisma_prensibi.gif" alt="Breadboard üzerinde yanıp sönen harici LED" width="520">
  <br>
  <em>D0 pinine bağlı harici LED'in 1 saniye aralıklarla yanıp sönmesi</em>
</p>

<br>

## Kod (`016_kod.cpp`)

Projenin koduna klasördeki [`016_kod.cpp`](./016_kod.cpp) dosyasından ulaşabilirsiniz.