/*
 * Deneyap 101 - Proje 015: Kablosuz Radar ve BLE Yayını (Seviye 1 Finali)
 * Seviye   : Seviye 1 (Sıfır Ekstra Donanım)
 * Donanım  : Deneyap Kart v2 (Dahili 2.4 GHz Wi-Fi, Bluetooth 5 LE ve RGB LED)
 * Konu     : WiFi.scanNetworks() ile ağ tarama ve BLEDevice ile Bluetooth yayını
 */

#include "deneyap.h"
#include <WiFi.h>       // Dahili Wi-Fi kütüphanesi
#include <BLEDevice.h>  // Dahili Bluetooth Low Energy (BLE) kütüphanesi
#include <BLEUtils.h>
#include <BLEServer.h>

// Seri Monitör haberleşme hızı
constexpr long SERI_HIZ = 115200;

// Telefonunuzda görünecek Bluetooth cihaz adı
const char* BLE_CIHAZ_ADI = "Deneyap-Kart-015";

// Dahili RGB LED parlaklık değeri (0-255 arası)
constexpr uint8_t PARLAKLIK = 80;

// BLE yayınının açık olup olmadığını takip eden değişken
bool bleYayiniAktif = false;

// Seri Monitör'e komut menüsünü yazdıran yardımcı fonksiyon
void menuyuYazdir() {
  Serial.println("\n==========================================");
  Serial.println("  Proje 015: Kablosuz Radar & BLE Yayini  ");
  Serial.println("==========================================");
  Serial.println("  [1] Cevredeki Wi-Fi Aglarini Tara");
  Serial.println("  [2] Bluetooth (BLE) Yayinini Baslat");
  Serial.println("  [3] Bluetooth (BLE) Yayinini Durdur");
  Serial.println("==========================================");
  Serial.print("Seciminizi yazip Enter'a basin: ");
}

// Çevredeki 2.4 GHz Wi-Fi ağlarını tarayan fonksiyon
void wifiAglariniTara() {
  // Tarama sırasında radyo çakışması olmaması için BLE açıksa geçici olarak kapat
  if (bleYayiniAktif) {
    BLEDevice::stopAdvertising();
    bleYayiniAktif = false;
    Serial.println("\n[BILGI] Wi-Fi taramasi icin BLE yayini durduruldu.");
  }

  // Tarama başladığını göstermek için LED'i YEŞİL yak
  neopixelWrite(RGBLED, 0, PARLAKLIK, 0);
  Serial.println("\n[Wi-Fi] Cevredeki 2.4 GHz aglar taraniyor...");

  // Wi-Fi'yi istemci (Station) moduna al ve mevcut bir bağlantı varsa kes
  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
  delay(100);

  // Taramayı başlat ve bulunan ağ sayısını al
  int agSayisi = WiFi.scanNetworks();

  if (agSayisi == 0) {
    Serial.println("Hic Wi-Fi agi bulunamadi.");
  } else {
    Serial.print("Toplam ");
    Serial.print(agSayisi);
    Serial.println(" ag bulundu:\n");

    for (int i = 0; i < agSayisi; i++) {
      // Sıra numarası ve Ağ Adı (SSID)
      Serial.print(i + 1);
      Serial.print(") ");
      Serial.print(WiFi.SSID(i));

      // Sinyal Gücü (RSSI - dBm cinsinden, 0'a yaklaştıkça sinyal güçlenir)
      Serial.print("  |  Sinyal: ");
      Serial.print(WiFi.RSSI(i));
      Serial.print(" dBm");

      // Şifreleme durumu
      if (WiFi.encryptionType(i) == WIFI_AUTH_OPEN) {
        Serial.println("  |  [Acik Ag]");
      } else {
        Serial.println("  |  [Sifreli]");
      }
      delay(10);
    }
  }

  // Tarama sonuçlarını RAM'den temizle
  WiFi.scanDelete();

  // Bekleme moduna dön (LED kapalı)
  neopixelWrite(RGBLED, 0, 0, 0);
  menuyuYazdir();
}

// Bluetooth Low Energy (BLE) yayınını başlatan fonksiyon
void bleYayininiBaslat() {
  if (bleYayiniAktif) {
    Serial.println("\n[BLE] Yayin zaten aktif!");
  } else {
    BLEDevice::startAdvertising();
    bleYayiniAktif = true;

    // BLE yayınının aktif olduğunu göstermek için LED'i MAVİ yak
    neopixelWrite(RGBLED, 0, 0, PARLAKLIK);

    Serial.print("\n[BLE] Yayin baslatildi! Cihaz Adi: ");
    Serial.println(BLE_CIHAZ_ADI);
    Serial.println("Telefonunuzun Bluetooth taramasindan bu ismi gorebilirsiniz.");
  }
  menuyuYazdir();
}

// Bluetooth Low Energy (BLE) yayınını durduran fonksiyon
void bleYayininiDurdur() {
  if (!bleYayiniAktif) {
    Serial.println("\n[BLE] Yayin zaten kapali.");
  } else {
    BLEDevice::stopAdvertising();
    bleYayiniAktif = false;

    // LED'i kapat
    neopixelWrite(RGBLED, 0, 0, 0);
    Serial.println("\n[BLE] Yayin durduruldu.");
  }
  menuyuYazdir();
}

void setup() {
  Serial.begin(SERI_HIZ);
  delay(1000);

  // Başlangıçta RGB LED'i kapat
  neopixelWrite(RGBLED, 0, 0, 0);

  // BLE donanımını bir kez başlat ve yayın ayarlarını hazırla (henüz yayına başlamaz)
  BLEDevice::init(BLE_CIHAZ_ADI);
  BLEServer* pServer = BLEDevice::createServer();
  BLEAdvertising* pAdvertising = BLEDevice::getAdvertising();
  pAdvertising->setScanResponse(true);

  menuyuYazdir();
}

void loop() {
  // Seri Monitör'den bir karakter geldiyse oku
  if (Serial.available() > 0) {
    char komut = Serial.read();

    // Satır sonu karakterlerini (\n, \r) görmezden gel
    if (komut == '\n' || komut == '\r') {
      return;
    }

    if (komut == '1') {
      wifiAglariniTara();
    } else if (komut == '2') {
      bleYayininiBaslat();
    } else if (komut == '3') {
      bleYayininiDurdur();
    } else {
      Serial.println("\n[HATA] Gecersiz komut! Lutfen sadece 1, 2 veya 3 yazin.");
      menuyuYazdir();
    }
  }
}
