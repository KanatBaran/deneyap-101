/*
 * Deneyap 101 - Proje 020: 3,3 V Mantık Seviyesi ve Gerilim Bölücü
 * Seviye   : Seviye 2 (Temel Elektronik ve Harici Bileşenler)
 * Donanım  : Deneyap Kart v2, Breadboard, 1 kΩ ve 2 kΩ (veya seri 3x 1 kΩ) Direnç
 * Konu     : Ohm yasası, gerilim bölücü hesabı, 3,3 V mantık seviyesi pin koruması
 */

#include "deneyap.h"

// Pin ve haberleşme sabitleri
constexpr uint8_t BOLUCU_OKUMA_PIN = D0;        // Gerilim bölücü orta noktasının bağlı olduğu analog pin
constexpr long SERI_HIZ = 115200;               // Seri Monitör haberleşme hızı (baud rate)
constexpr unsigned long OKUMA_ARALIGI_MS = 500; // Yarım saniyede bir ölçüm yazdır

// Deneyap Kart v2 (ESP32-S3) 12-bit ADC ve 3,3 V referans sabitleri
constexpr float ADC_MAKS_DEGER = 4095.0f;       // 12-bit ADC çözünürlüğü (0 - 4095)
constexpr float REFERANS_VOLTAJ = 3.30f;        // Kartın 3,3 V çalışma ve ölçüm sınırı

void setup() {
  Serial.begin(SERI_HIZ);
  delay(1500); // Seri Monitör bağlantısı oturana kadar başlangıç mesajlarının kaçmaması için bekle

  pinMode(BOLUCU_OKUMA_PIN, INPUT);

  Serial.println("=== Proje 020: 3,3 V Mantik Seviyesi ve Gerilim Bolucu ===");
  Serial.println("5V -> 3.3V gerilim bolucu cikisi D0 pininden okunuyor...\n");
}

void loop() {
  // 1. D0 pininden 12-bit ham dijital değeri (0 - 4095) oku
  int hamAdcDegeri = analogRead(BOLUCU_OKUMA_PIN);

  // 2. Ham ADC değerini gerçek voltaj (V) karşılığına dönüştür
  float olculenVoltaj = (hamAdcDegeri / ADC_MAKS_DEGER) * REFERANS_VOLTAJ;

  // 3. Değerleri Seri Monitör'e biçimli şekilde yazdır
  Serial.print("Ham ADC (0-4095): ");
  Serial.print(hamAdcDegeri);
  Serial.print("  |  Hesaplanan Voltaj: ");
  Serial.print(olculenVoltaj, 2);
  Serial.print(" V  ->  Durum: ");

  if (olculenVoltaj >= 2.00f && olculenVoltaj <= 3.35f) {
    Serial.println("GUVENLI 3.3V MANTIK SEVIYESI (HIGH)");
  } else if (olculenVoltaj < 0.80f) {
    Serial.println("DUSUK SEVIYE (LOW / GND)");
  } else {
    Serial.println("ARA DEGER (Esik Disi)");
  }

  delay(OKUMA_ARALIGI_MS);
}
