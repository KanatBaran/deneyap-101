/*
 * Deneyap 101 - Seviye 2 - Proje 016: Breadboard ve Jumper Mantığı (İlk Harici LED)
 * Donanım : Deneyap Kart V2 Type-C, Breadboard, 1x Harici LED, 1x 220 Ω Direnç, Jumper Kablolar
 * Konu    : Breadboard iç bağlantısı, jumper kablo kullanımı, LED kutupları ve dijital çıkış (HIGH/LOW)
 */

// Deneyap Kart V2 Type-C'ye özel pin sabitlerini (örneğin D0) programa dahil eder.
#include "deneyap.h"

// Harici LED'in bağlandığı dijital çıkış pini (220 Ω direnç üzerinden)
constexpr uint8_t HARICI_LED_PIN = D0;

// LED'in yanık ve sönük kalacağı süre (1000 ms = 1 saniye)
constexpr unsigned long BEKLEME_SURESI_MS = 1000;

void setup() {
  // Kart açıldığında bir kez çalışır.
  // HARICI_LED_PIN bacağını dışarıya sinyal verecek çıkış (OUTPUT) olarak ayarlar.
  pinMode(HARICI_LED_PIN, OUTPUT);

  // Başlangıçta LED'in kapalı olduğundan emin oluruz.
  digitalWrite(HARICI_LED_PIN, LOW);
}

void loop() {
  // Kart enerjili olduğu sürece sürekli tekrarlanır.
  // 1. Adım: Pine HIGH (3,3 V) vererek LED'i yak ve 1 saniye bekle
  digitalWrite(HARICI_LED_PIN, HIGH);
  delay(BEKLEME_SURESI_MS);

  // 2. Adım: Pini LOW (0 V) çekerek LED'i söndür ve 1 saniye bekle
  digitalWrite(HARICI_LED_PIN, LOW);
  delay(BEKLEME_SURESI_MS);
}