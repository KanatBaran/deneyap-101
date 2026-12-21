/*
 * Deneyap 101 - Proje 011: Sarsıntı / Deprem Dedektörü
 * Seviye   : Seviye 1 (Sıfır Ekstra Donanım)
 * Donanım  : Deneyap Kart v2 (Dahili LSM6DSM IMU, Seri Port)
 * Konu     : İvmeölçer okuma, eşik değeri (threshold) ve alarm tetikleme mantığı
 */

#include "deneyap.h"
#include "lsm6dsm.h"

// Dahili 6 eksenli ataletsel ölçüm birimi (IMU) nesnesi
LSM6DSM IMU;

// Haberleşme ve zamanlama sabitleri
constexpr long SERI_HIZ = 115200;               // Seri Monitör haberleşme hızı
constexpr unsigned long OKUMA_ARALIGI_MS = 100; // Saniyede 10 kez ölçüm (100 ms)
constexpr unsigned long ALARM_BEKLEME_MS = 500; // Alarm sonrası kısa bekleme

// Sarsıntı algılama eşiği (g cinsinden).
// Daha hassas olması için düşürebilir (örn. 0.20f), daha zor tetiklenmesi için artırabilirsiniz (örn. 0.60f).
constexpr float SARSINTI_ESIGI = 0.35f;

// Bir önceki ölçümdeki eksen değerlerini saklayan değişkenler
float oncekiX = 0.0f;
float oncekiY = 0.0f;
float oncekiZ = 0.0f;

void setup() {
  Serial.begin(SERI_HIZ);
  delay(1500); // Seri Monitör bağlantısı oturana kadar başlangıç mesajlarının kaçmaması için bekle

  // Dahili LSM6DSM IMU sensörünü başlat
  IMU.begin();

  // İlk açılışta yanlış alarm vermemek için başlangıç referans değerlerini oku
  oncekiX = IMU.readFloatAccelX();
  oncekiY = IMU.readFloatAccelY();
  oncekiZ = IMU.readFloatAccelZ();

  Serial.println("=== Proje 011: Sarsinti / Deprem Dedektoru ===");
  Serial.print("Ayarlanan Esik Degeri: ");
  Serial.print(SARSINTI_ESIGI, 2);
  Serial.println(" g");
  Serial.println("Sistem izlemede... Karti sabit bir zemine birakin.\n");
}

void loop() {
  // 1. Sensörden güncel X, Y ve Z eksenlerindeki ivme değerlerini (g cinsinden) oku
  float guncelX = IMU.readFloatAccelX();
  float guncelY = IMU.readFloatAccelY();
  float guncelZ = IMU.readFloatAccelZ();

  // 2. Bir önceki ölçüme göre her eksendeki ani değişim miktarını (mutlak fark) hesapla
  float farkX = fabs(guncelX - oncekiX);
  float farkY = fabs(guncelY - oncekiY);
  float farkZ = fabs(guncelZ - oncekiZ);

  // 3. Üç eksendeki toplam ani sarsıntı şiddetini bul
  float toplamDegisim = farkX + farkY + farkZ;

  // 4. Bir sonraki turda karşılaştırmak üzere güncel değerleri kaydet
  oncekiX = guncelX;
  oncekiY = guncelY;
  oncekiZ = guncelZ;

  // 5. Eşik değeri (threshold) kontrolü ve alarm tetikleme
  if (toplamDegisim > SARSINTI_ESIGI) {
    Serial.print("[ALARM!] SARSINTI ALGILANDI!  |  Siddet: ");
    Serial.print(toplamDegisim, 2);
    Serial.println(" g");
    delay(ALARM_BEKLEME_MS);
  } else {
    Serial.print("Durum: Normal  |  Degisim: ");
    Serial.print(toplamDegisim, 2);
    Serial.println(" g");
    delay(OKUMA_ARALIGI_MS);
  }
}
