/*
 * Deneyap 101 - Proje 012: Basit Dijital Su Terazisi (Dahili RGB LED Destekli)
 * Seviye   : Seviye 1 (Sıfır Ekstra Donanım)
 * Donanım  : Deneyap Kart v2 (Dahili LSM6DSM IMU, Dahili RGB LED, Seri Port)
 * Konu     : Trigonometri olmadan X-Y ekseni karşılaştırma (Sağ / Sol / Düz) ve LED geri bildirimi
 */

#include "deneyap.h"
#include "lsm6dsm.h"

// Dahili 6 eksenli ataletsel ölçüm birimi (IMU) nesnesi
LSM6DSM IMU;

// Haberleşme, zamanlama ve LED sabitleri
constexpr long SERI_HIZ = 115200;               // Seri Monitör haberleşme hızı
constexpr unsigned long OKUMA_ARALIGI_MS = 150; // Hızlı ve akıcı LED tepkisi için 150 ms
constexpr uint8_t LED_PARLAKLIK = 80;           // 0-255 arası göz yormayan parlaklık

// "Düz" (terazide) kabul edilecek tolerans aralığı (g cinsinden).
// Daha hassas bir terazi için 0.08f, daha geniş tolerans için 0.20f yapabilirsiniz.
constexpr float EGIM_ESIGI = 0.15f;

// Dahili adreslenebilir RGB LED rengini ayarlayan yardımcı fonksiyon
void rgbAyarla(uint8_t kirmizi, uint8_t yesil, uint8_t mavi) {
  neopixelWrite(RGBLED, kirmizi, yesil, mavi);
}

void setup() {
  Serial.begin(SERI_HIZ);
  delay(1500); // Seri Monitör bağlantısı oturana kadar başlangıç mesajlarının kaçmaması için bekle

  // Başlangıçta dahili RGB LED'i kapat
  rgbAyarla(0, 0, 0);

  // Dahili LSM6DSM IMU sensörünü başlat
  IMU.begin();

  Serial.println("=== Proje 012: Basit Dijital Su Terazisi (RGB LED Destekli) ===");
  Serial.print("Tolerans Esigi: +/- ");
  Serial.print(EGIM_ESIGI, 2);
  Serial.println(" g");
  Serial.println("Tam Duz: YESIL LED  |  Egik: KIRMIZI LED\n");
}

void loop() {
  // 1. Sensörden X (sağ-sol) ve Y (ileri-geri) eksenlerindeki ivme değerlerini oku
  float egimX = IMU.readFloatAccelX();
  float egimY = IMU.readFloatAccelY();

  // 2. X ekseni karşılaştırması (Sağ / Sol / Düz)
  const char* durumX = "DUZ";
  if (egimX > EGIM_ESIGI) {
    durumX = "SAGA EGIK";
  } else if (egimX < -EGIM_ESIGI) {
    durumX = "SOLA EGIK";
  }

  // 3. Y ekseni karşılaştırması (İleri / Geri / Düz)
  const char* durumY = "DUZ";
  if (egimY > EGIM_ESIGI) {
    durumY = "ILERI EGIK";
  } else if (egimY < -EGIM_ESIGI) {
    durumY = "GERI EGIK";
  }

  // 4. İki eksenin de eşik içinde olup olmadığını kontrol et
  bool tamDuz = (fabs(egimX) <= EGIM_ESIGI && fabs(egimY) <= EGIM_ESIGI);

  // 5. Dahili RGB LED ile anlık görsel geri bildirim ver
  if (tamDuz) {
    rgbAyarla(0, LED_PARLAKLIK, 0); // Tam düz / terazide -> YEŞİL
  } else {
    rgbAyarla(LED_PARLAKLIK, 0, 0); // Eğik -> KIRMIZI
  }

  // 6. Sonuçları Seri Monitör'e yazdır
  Serial.print("X: ");
  Serial.print(egimX, 2);
  Serial.print(" (");
  Serial.print(durumX);
  Serial.print(")  |  Y: ");
  Serial.print(egimY, 2);
  Serial.print(" (");
  Serial.print(durumY);
  Serial.print(")");

  if (tamDuz) {
    Serial.println("  ==> [TAM DUZ / YESIL]");
  } else {
    Serial.println("  ==> [EGIK / KIRMIZI]");
  }

  delay(OKUMA_ARALIGI_MS);
}
