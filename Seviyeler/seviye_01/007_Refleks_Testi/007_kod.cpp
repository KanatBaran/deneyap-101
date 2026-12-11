/*
 * Deneyap 101 - Proje 007: Refleks Testi (millis() Kronometresi)
 * Hedef Kitle    : Ortaokul & Lise (Seviye 1 - Sıfır Ekstra Donanım)
 * Dahili Donanım : GPKEY, Seri Port (UART)
 * Konu           : delay() kullanmadan millis() ile zaman ölçme ve bloklamayan akış
 * Not            : Seri Port (RX/TX) aktif olduğu için dahili RGB LED kullanılmaz.
 */

#include "deneyap.h"

constexpr long SERI_HIZ = 115200;               // Seri Monitör haberleşme hızı (baud rate)
constexpr unsigned long BEKLEME_SURESI_MS = 2000; // Hedef gelene kadar ortalama bekleme süresi
constexpr unsigned long DEBOUNCE_SURESI_MS = 50;  // Buton sıçramasını filtreleme süresi
constexpr unsigned long DONGU_GECIKME_MS = 10;    // Döngü için kısa bekleme süresi

// Refleks testi durumları (0: Hazırlık/Bekleme, 1: Hedef Aktif - Ölçüm Yapılıyor)
int testDurumu = 0;
unsigned long durumBaslangicMs = 0;
unsigned long hedefBaslangicMs = 0;
unsigned long sonButonIslemMs = 0;
int oncekiButonDurumu = HIGH;

/*
 * yeniTuruBaslat(): Yeni bir refleks turu başlatır ve durum zamanlayıcısını sıfırlar.
 */
void yeniTuruBaslat(unsigned long simdiMs) {
  testDurumu = 0;
  durumBaslangicMs = simdiMs;
  Serial.println("\n--- Yeni Refleks Turu ---");
  Serial.println("'HEMEN BAS!' mesaji gelene kadar bekleyin...");
}

void setup() {
  Serial.begin(SERI_HIZ);
  pinMode(GPKEY, INPUT);

  Serial.println("=== Proje 007: Refleks Testi (millis() Kronometresi) ===");
  Serial.println("delay() kullanmadan millis() ile tepki sureniz (ms) olculur.");
  yeniTuruBaslat(millis());
}

void loop() {
  unsigned long simdiMs = millis();
  int anlikButonDurumu = digitalRead(GPKEY);

  // Durum 0: Hedef sinyali için bloklamadan (delay kullanmadan) bekleme
  if (testDurumu == 0) {
    if (simdiMs - durumBaslangicMs >= BEKLEME_SURESI_MS) {
      testDurumu = 1;
      hedefBaslangicMs = simdiMs;
      Serial.println(">>> HEMEN BAS! (GPKEY'e bas) <<<");
    }
  }

  // Butona basılma anını (HIGH -> LOW geçişini) basit debounce ile algıla
  if (oncekiButonDurumu == HIGH && anlikButonDurumu == LOW &&
      (simdiMs - sonButonIslemMs >= DEBOUNCE_SURESI_MS)) {
    sonButonIslemMs = simdiMs;

    if (testDurumu == 0) {
      // Hedef görünmeden erken basıldı
      Serial.println("Erken bastin! 'HEMEN BAS!' yazisini beklemelisin.");
      yeniTuruBaslat(simdiMs);
    } else if (testDurumu == 1) {
      // Hedef aktifken basıldı: refleks süresini milisaniye cinsinden hesapla
      unsigned long refleksSuresiMs = simdiMs - hedefBaslangicMs;
      Serial.print("Refleks Suren: ");
      Serial.print(refleksSuresiMs);
      Serial.println(" ms");

      durumBaslangicMs = simdiMs;
      yeniTuruBaslat(simdiMs);
    }
  }

  oncekiButonDurumu = anlikButonDurumu;
  delay(DONGU_GECIKME_MS);
}