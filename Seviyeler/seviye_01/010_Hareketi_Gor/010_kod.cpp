/*
 * Deneyap 101 - Proje 010: Kartın Gizli Sensörü: Hareketi Gör!
 * Seviye   : Seviye 1 (Sıfır Ekstra Donanım)
 * Donanım  : Deneyap Kart v2 Type-C (Dahili LSM6DSM IMU ve Seri Port)
 * Konu     : Dahili IMU kütüphanesi ile yön/eğim okuma
 */

#include "deneyap.h"
#include "lsm6dsm.h"  // Kart üzerindeki dahili 6 eksenli hareket sensörü kütüphanesi

// Sabit ayarlar
constexpr unsigned long SERI_HIZ = 115200;
constexpr unsigned long OKUMA_ARALIGI_MS = 250; // Sensör okuma aralığı (ms)
constexpr float EGIM_ESIGI = 0.35f;             // Eğim algılama hassasiyeti (g cinsinden)

// Dahili hareket sensörü (IMU) nesnesi
LSM6DSM IMU;

// X, Y, Z ivme değerlerine göre kartın duruş yönünü metin olarak döndüren fonksiyon
const char* yonBelirle(float x, float y, float z) {
  if (z < -0.5f) {
    return "Ters Duruyor";
  }

  // En baskın eğim eksenini kontrol et
  if (x > EGIM_ESIGI) {
    return "Saga Egik (X+)";
  }
  if (x < -EGIM_ESIGI) {
    return "Sola Egik (X-)";
  }
  if (y > EGIM_ESIGI) {
    return "One Egik (Y+)";
  }
  if (y < -EGIM_ESIGI) {
    return "Arkaya Egik (Y-)";
  }

  return "Duz";
}

void setup() {
  Serial.begin(SERI_HIZ);
  delay(1500);

  if (IMU.begin() != IMU_SUCCESS) {
    Serial.println("Hata: Dahili LSM6DSM IMU baslatilamadi!");
    while (true) {
      delay(1000);
    }
  }

  Serial.println("=== Proje 010: Hareketi Gor (Yon Destekli) ===");
}

void loop() {
  float ivmeX = IMU.readFloatAccelX();
  float ivmeY = IMU.readFloatAccelY();
  float ivmeZ = IMU.readFloatAccelZ();

  // Seri Monitör için okunaklı yön ve değer çıktısı
  Serial.print("X: ");
  Serial.print(ivmeX, 2);
  Serial.print(" | Y: ");
  Serial.print(ivmeY, 2);
  Serial.print(" | Z: ");
  Serial.print(ivmeZ, 2);
  Serial.print("  -->  Durum: ");
  Serial.println(yonBelirle(ivmeX, ivmeY, ivmeZ));

  delay(OKUMA_ARALIGI_MS);
}
