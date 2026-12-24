# 015 - Kablosuz Radar ve BLE Yayını (Seviye 1 Finali)

**Seviye 1 (Sıfır Ekstra Donanım)** serisinin bu final projesinde, Deneyap Kart V2 Type-C üzerindeki dahili **2.4 GHz Wi-Fi** ve **Bluetooth 5 Low Energy (BLE)** kablosuz haberleşme donanımlarını keşfedeceğiz. Seri Monitör üzerinden çalışan etkileşimli bir komut menüsü (`1`, `2`, `3`) ile çevredeki Wi-Fi ağlarını sinyal güçleri (`RSSI`) ve şifreleme durumlarıyla birlikte tarayacak, aynı zamanda kartımızı `"Deneyap-Kart-015"` adıyla telefonlardan görünür bir BLE yayını yapacak şekilde kontrol edeceğiz. Dahili **RGB LED** ise kablosuz çalışma durumunu anlık olarak gösterecek (Wi-Fi taramasında **yeşil**, BLE yayınında **mavi**, beklemede **kapalı**).

<br>

## Proje Künyesi

| Özellik | Detay |
| :--- | :--- |
| **Gerekli Kart** | Deneyap Kart V2 Type-C |
| **Ekstra Donanım** | Yok (yalnızca USB Type-C kablosu) |
| **Kullanılan Dahili Donanım** | Dahili 2.4 GHz Wi-Fi modülü, dahili Bluetooth 5 LE (BLE) modülü, dahili adreslenebilir RGB LED (`RGBLED`), Seri Port (`UART` / `Serial`) |
| **Gerekli Kütüphane** | `deneyap.h`, `WiFi.h`, `BLEDevice.h`, `BLEUtils.h`, `BLEServer.h` (Deneyap / ESP32 kart paketi ile dahili gelir) |
| **Kullanılan Fonksiyon** | `Serial.begin()`, `Serial.available()`, `Serial.read()`, `WiFi.mode()`, `WiFi.disconnect()`, `WiFi.scanNetworks()`, `WiFi.SSID()`, `WiFi.RSSI()`, `WiFi.encryptionType()`, `WiFi.scanDelete()`, `BLEDevice::init()`, `BLEDevice::createServer()`, `BLEDevice::getAdvertising()`, `BLEDevice::startAdvertising()`, `BLEDevice::stopAdvertising()`, `neopixelWrite()` |

<br>

## Öğrenme Hedefleri

Bu projeyi tamamladığınızda şunları öğreneceksiniz:

- `Serial.available()` ve `Serial.read()` kullanarak Seri Monitör üzerinden gönderilen kullanıcı komutlarıyla (`1`, `2`, `3`) etkileşimli bir konsol menüsü oluşturmayı ve satır sonu karakterlerini (`\n`, `\r`) filtrelemeyi,
- Wi-Fi donanımını istemci (`WIFI_STA`) moduna alıp `WiFi.scanNetworks()` ile çevredeki 2.4 GHz ağların adını (`SSID`), sinyal gücünü (`RSSI - dBm`) ve açık/şifreli durumunu (`WIFI_AUTH_OPEN`) listelemeyi, ardından `WiFi.scanDelete()` ile RAM'i temizlemeyi,
- `BLEDevice` kütüphanesi ile bir Bluetooth Low Energy sunucusu ve yayın (`Advertising`) paketi hazırlayıp `startAdvertising()` / `stopAdvertising()` fonksiyonlarıyla yayını isteğe bağlı başlatıp durdurmayı,
- Wi-Fi ve Bluetooth aynı 2.4 GHz radyo katmanını paylaştığı için Wi-Fi taraması öncesinde aktif BLE yayınını otomatik kapatarak radyo çakışmasını önlemeyi,
- Dahili RGB LED'i (`RGBLED`) kablosuz mod durum göstergesi olarak kullanmayı (**Yeşil:** Wi-Fi taraması yapılıyor, **Mavi:** BLE yayını aktif, **Sönük:** Bekleme modu).

<br>

## Kablosuz Özellikler ve Kullanım Notları

- **2.4 GHz Wi-Fi Taraması ve RSSI Değeri:** Deneyap Kart V2 üzerindeki Wi-Fi radyosu **2.4 GHz** bandında çalışır (yalnızca 5 GHz yayın yapan modemler listede görünmez). Sinyal gücü **dBm** cinsinden negatif bir sayı olarak ölçülür; değer **`0`'a ne kadar yakınsa sinyal o kadar güçlüdür** (örneğin `-45 dBm` çok güçlü, `-85 dBm` zayıf sinyal demektir).
- **BLE Yayını (Advertising) Görünürlüğü:** Menüden `2` komutunu gönderdiğinizde kart `"Deneyap-Kart-015"` adıyla BLE yayınına başlar ve RGB LED **mavi** yanar. Akıllı telefonunuzun Bluetooth tarama ekranından (veya **nRF Connect** gibi bir BLE tarayıcı uygulamasından) `"Deneyap-Kart-015"` cihazını görebilirsiniz.
- **Radyo Paylaşımı Koruması:** BLE yayını açıkken `1` komutuyla Wi-Fi taraması başlatırsanız, kod anten/radyo çakışmasını önlemek için BLE yayınını otomatik olarak durdurur ve tarama bittiğinde sizi bilgilendirir.

<br>

## Bağlantı

Deneyap Kart V2 Type-C'yi USB Type-C kablosuyla bilgisayara bağlamanız yeterlidir. 2.4 GHz anten, Wi-Fi/BLE birimi ve adreslenebilir **RGB LED** kartın üzerinde yerleşik olarak bulunduğundan harici devre kurulumu gerekmez.

<br>

## Beklenen Çıktı

Kodu karta yükledikten sonra **Seri Monitör**'ü **115200 baud** hızında açtığınızda komut menüsü ekrana gelir. Üstteki metin kutusuna `1`, `2` veya `3` yazıp **Enter** tuşuna basarak özellikleri test edebilirsiniz:

```text
==========================================
  Proje 015: Kablosuz Radar & BLE Yayini  
==========================================
  [1] Cevredeki Wi-Fi Aglarini Tara
  [2] Bluetooth (BLE) Yayinini Baslat
  [3] Bluetooth (BLE) Yayinini Durdur
==========================================
Seciminizi yazip Enter'a basin: 
[Wi-Fi] Cevredeki 2.4 GHz aglar taraniyor...
Toplam 3 ag bulundu:

1) Deneyap_Atolye  |  Sinyal: -48 dBm  |  [Sifreli]
2) Misafir_WiFi  |  Sinyal: -67 dBm  |  [Acik Ag]
3) Ev_Modem_2.4G  |  Sinyal: -79 dBm  |  [Sifreli]

==========================================
  Proje 015: Kablosuz Radar & BLE Yayini  
==========================================
  [1] Cevredeki Wi-Fi Aglarini Tara
  [2] Bluetooth (BLE) Yayinini Baslat
  [3] Bluetooth (BLE) Yayinini Durdur
==========================================
Seciminizi yazip Enter'a basin: 
[BLE] Yayin baslatildi! Cihaz Adi: Deneyap-Kart-015
Telefonunuzun Bluetooth taramasindan bu ismi gorebilirsiniz.

==========================================
  Proje 015: Kablosuz Radar & BLE Yayini  
==========================================
  [1] Cevredeki Wi-Fi Aglarini Tara
  [2] Bluetooth (BLE) Yayinini Baslat
  [3] Bluetooth (BLE) Yayinini Durdur
==========================================
Seciminizi yazip Enter'a basin: 
[BLE] Yayin durduruldu.
```

<br>

## Kod (`015_kod.cpp`)

Projenin koduna klasördeki [`015_kod.cpp`](./015_kod.cpp) dosyasından ulaşabilirsiniz.
