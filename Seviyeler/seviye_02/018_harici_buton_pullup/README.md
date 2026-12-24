# 018 - Harici Buton ve LED (Pull-up / Pull-down)

Bu projede breadboard üzerine harici bir buton ve harici bir LED bağlayarak dijital giriş okuma mantığını uygulayacağız; havada kalan (*floating*) pin kararsızlığının neden oluştuğunu öğrenip Deneyap Kart V2 Type-C'nin dahili `INPUT_PULLUP` direnciyle harici direnç gerektirmeden kararlı buton kontrolü yapacağız.

<br>

## Proje Künyesi

| Özellik | Detay |
| :--- | :--- |
| **Gerekli Kart** | Deneyap Kart V2 Type-C |
| **Ekstra Donanım** | Breadboard, 1x 4 bacaklı buton, 1x harici LED, 1x 220 Ω direnç, jumper kablolar, USB Type-C kablosu *(opsiyonel: harici pull-down denemesi için 10 kΩ direnç)* |
| **Kullanılan Dahili Donanım** | Dijital çıkış pini (`D0`), dahili pull-up giriş pini (`A0`), `GND` hattı ve Seri Port (`Serial`) |
| **Gerekli Kütüphane** | `deneyap.h` (Deneyap kart paketi ile birlikte gelir) |
| **Kullanılan Fonksiyon** | `Serial.begin()`, `Serial.println()`, `pinMode()`, `digitalRead()`, `digitalWrite()`, `delay()` |
| **Kullanılan Yapı** | `setup()`, `loop()`, sabit tanımları (`constexpr`), durum takibi (`oncekiButonDurumu`) ve `if - else` koşul yapısı |

<br>

## Öğrenme Hedefleri

Bu projeyi tamamladığınızda şunları öğreneceksiniz:

- Breadboard üzerinde harici buton ve harici LED devresi kurmayı,
- Bir giriş pini boşta bırakıldığında (*floating pin*) çevresel gürültü nedeniyle neden rastgele `HIGH` / `LOW` okuduğunu,
- **Pull-up** ve **Pull-down** dirençlerinin giriş pinini kararlı bir mantık seviyesinde tutma mantığını,
- `pinMode(BUTON_PIN, INPUT_PULLUP)` kullanarak harici direnç eklemeden dahili pull-up direncini aktif etmeyi,
- `INPUT_PULLUP` kullanıldığında mantığın tersine döndüğünü (serbest: `HIGH`, basılı: `LOW`),
- Durum değişikliği takibi (`oncekiButonDurumu`) ile Seri Monitör'ü gereksiz mesajlarla boğmamayı ve kısa bekleme (`DEBOUNCE_SURESI_MS = 30`) ile mekanik buton sıçramasını (*bounce*) bastırmayı.

<br>

## Bağlantı

Deneyap Kart V2 Type-C'yi USB Type-C kablosuyla bilgisayara bağlamadan önce breadboard üzerinde ortak `GND` hattını, harici LED'i ve 4 bacaklı butonu devre şemasındaki gibi kurun:

> **Floating Pin ve Pull-up / Pull-down Notu:** Bir dijital giriş pini (`INPUT`) hiçbir yere bağlanmadan boşta bırakıldığında (*floating pin*) anten gibi davranarak elinizi yaklaştırdığınızda bile rastgele `HIGH` / `LOW` üretir. Pini kararlı tutmak için ya harici **10 kΩ pull-down** direnciyle `GND`'ye çekip butonu `3V3`'e bağlamak ya da kartın içindeki dahili **pull-up** direncini (`INPUT_PULLUP`) açıp butonu doğrudan `GND`'ye bağlamak gerekir. Bu projede ekstra direnç gerektirmeyen **`INPUT_PULLUP`** yöntemini kullanıyoruz.

- **Ortak GND Hattı:** Kartın `GND` pininden siyah jumper kablo ile breadboard'un alt kenarındaki mavi `(-)` şeridine bağlantı yapın.
- **Harici LED ve 220 Ω Direnç (`D0`):** Kartın **`D0`** pininden mavi jumper kablo ile breadboard'da boş bir sütuna geçin. **220 Ω direncin** bir bacağını bu sütuna, diğer bacağını yan taraftaki yeni bir sütuna takın. LED'in **uzun bacağını (`+` / anot)** direncin çıkış sütununa, **kısa bacağını (`-` / katot)** ise doğrudan ortak mavi `(-)` (`GND`) şeridine yerleştirin.
- **Harici Buton (`A0` — Çapraz Bacak Bağlantısı):** 4 bacaklı butonu breadboard orta oluğunun iki yanına (`E` ve `F` satırlarına) oturtun. İçeride birbirine kısa devre olan karşılıklı bacakları karıştırmamak için **çapraz (köşegen) iki bacağı** kullanın: Sol üst bacağın bulunduğu sütunu mavi jumper kablo ile kartın **`A0`** pinine, sağ alt (çapraz) bacağın bulunduğu sütunu ise siyah jumper kablo ile ortak mavi `(-)` (**`GND`**) şeridine bağlayın (`INPUT_PULLUP` aktif olduğu için harici direnç gerekmez).

<p align="center">
  <img src="./docs/devre_semasi.svg" alt="Breadboard üzerinde D0 pinine 220 Ω dirençle bağlı LED ve A0 pinine INPUT_PULLUP ile bağlı harici buton şeması" width="600">
  <br>
  <em>Breadboard üzerinde ortak GND hattı, D0 harici LED (220 Ω) ve A0 dahili pull-up buton bağlantısı</em>
</p>

<br>

## Beklenen Çıktı

Kodu karta yükleyip **Seri Monitör**'ü (**115200 baud**) açtığınızda devre şu şekilde çalışır:

1. Başlangıç mesajı ekrana yazdırılır; butona basılmadığında **`A0`** pini dahili pull-up direnci sayesinde kararlı şekilde **`HIGH`** okunur ve harici LED **kapalı** kalır.
2. Butona basılı tuttuğunuzda **`A0`** pini ortak `GND` hattına çekilerek **`LOW`** okunur ve harici LED **yanar**.
3. Parmağınızı butondan çektiğinizde **`A0`** pini yeniden **`HIGH`** seviyesine döner ve LED **söner**.
4. Seri Monitör'e yalnızca butonun durumu değiştiğinde tek satır bilgi yazdırılır *(kodda `INPUT_PULLUP` yerine `INPUT` yazıp `A0` kablosunu boşta bırakırsanız floating pin nedeniyle mesajların kendi kendine rastgele aktığını gözlemleyebilirsiniz)*:

```text
=== Proje 018: Harici Buton ve LED (INPUT_PULLUP) ===
Butona basiniz...
Buton: BASILDI (LOW)  -> LED: ACIK
Buton: BIRAKILDI (HIGH) -> LED: KAPALI
```

<br>

## Kod (`018_kod.cpp`)

Projenin koduna klasördeki [`018_kod.cpp`](./018_kod.cpp) dosyasından ulaşabilirsiniz.
