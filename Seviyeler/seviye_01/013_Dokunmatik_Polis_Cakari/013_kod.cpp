/*
 * Deneyap 101 - Proje 013: Dokunmatik Polis Çakarı
 * Seviye   : Seviye 1 (Sıfır Ekstra Donanım)
 * Donanım  : Deneyap Kart v2 (Dahili Kapasitif Dokunma Pini ve RGB LED)
 * Konu     : touchRead() ile kapasitif dokunma algılama ve eşik değeri kontrolü
 */

#include "deneyap.h"

// Kullanılacak dokunma pini (Kart üzerindeki A0 pini)
constexpr uint8_t DOKUNMA_PINI = A0;

// Dokunma eşik değeri (ESP32-S3'te dokununca değer yükselir)
// Seri Monitör'deki değere bakıp boşta ve dokunurkenki sayının ortasını buraya yazabilirsiniz.
constexpr long DOKUNMA_ESIGI = 40000;

// Kırmızı ve Mavi renklerin yanma süresi (milisaniye)
constexpr unsigned long CAKAR_SURESI_MS = 150;

// Dahili RGB LED parlaklık değeri (0-255 arası)
constexpr uint8_t PARLAKLIK = 100;

void setup() {
  Serial.begin(115200);
  delay(500);

  // Başlangıçta LED'i kapat
  neopixelWrite(RGBLED, 0, 0, 0);

  Serial.println("========================================");
  Serial.println("Proje 013: Dokunmatik Polis Cakari");
  Serial.println("Cakari calistirmak icin A0 pinine dokunun!");
  Serial.println("========================================");
}

void loop() {
  // A0 pininden anlık kapasitif değeri oku
  long anlikDeger = touchRead(DOKUNMA_PINI);

  // Okunan değeri Seri Monitör'de gör (Eşik ayarlamak için)
  Serial.print("A0 Degeri: ");
  Serial.println(anlikDeger);

  // Değer eşikten büyükse (dokunuluyorsa) Kırmızı - Mavi çakar yap
  if (anlikDeger > DOKUNMA_ESIGI) {
    // Kırmızı yak
    neopixelWrite(RGBLED, PARLAKLIK, 0, 0);
    delay(CAKAR_SURESI_MS);

    // Mavi yak
    neopixelWrite(RGBLED, 0, 0, PARLAKLIK);
    delay(CAKAR_SURESI_MS);
  } else {
    // Dokunma yoksa LED'i kapat
    neopixelWrite(RGBLED, 0, 0, 0);
    delay(100);
  }
}
