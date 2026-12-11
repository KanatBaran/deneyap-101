/*
 * Deneyap 101 - Proje 008: Akıllı Düğme (Kısa / Uzun Basma)
 * Hedef Kitle    : Ortaokul & Lise (Seviye 1 - Sıfır Ekstra Donanım)
 * Dahili Donanım : GPKEY, Seri Port (UART)
 * Konu           : Basılma süresini ölçme ve basit Sonlu Durum Makinesi (FSM) mantığı
 * Not            : Seri Port (RX/TX) aktif olduğu için dahili RGB LED kullanılmaz.
 */

#include "deneyap.h"

constexpr long SERI_HIZ = 115200;                  // Seri Monitör haberleşme hızı (baud rate)
constexpr unsigned long UZUN_BASMA_ESIK_MS = 1000; // 1000 ms (1 sn) ve üzeri basış uzun basma sayılır
constexpr unsigned long DEBOUNCE_SURESI_MS = 50;   // Buton sıçramasını filtreleme süresi
constexpr unsigned long DONGU_GECIKME_MS = 10;     // Döngü için kısa bekleme süresi

// Sonlu Durum Makinesi (FSM) durumları
// 0: BOSTA (Buton serbest, basılma bekleniyor)
// 1: BASILI (Butona basıldı, süre ölçülüyor ve bırakılma bekleniyor)
int butonDurumMakinesi = 0;

unsigned long basmaBaslangicMs = 0;
unsigned long sonIslemMs = 0;
int oncekiButonDurumu = HIGH;

/*
 * basmaSonucunuYazdir(): Buton bırakıldığında toplam basılı kalma süresini
 * eşik değeriyle karşılaştırır ve Seri Monitör'e Kısa veya Uzun Basma komutunu yazar.
 */
void basmaSonucunuYazdir(unsigned long basiliKalmaSuresiMs) {
  Serial.print("Basma Suresi: ");
  Serial.print(basiliKalmaSuresiMs);
  Serial.print(" ms -> Komut: ");

  if (basiliKalmaSuresiMs >= UZUN_BASMA_ESIK_MS) {
    Serial.println("[UZUN BASMA] (Orn: Mod Degistir / Kapat)");
  } else {
    Serial.println("[KISA BASMA] (Orn: Sonraki Oge / Onayla)");
  }
}

void setup() {
  Serial.begin(SERI_HIZ);
  pinMode(GPKEY, INPUT);

  Serial.println("=== Proje 008: Akilli Dugme (Kisa / Uzun Basma - FSM) ===");
  Serial.println("1 saniyeden kisa basarsaniz KISA BASMA,");
  Serial.println("1 saniye ve uzeri basili tutarsaniz UZUN BASMA algilanir.\n");
}

void loop() {
  unsigned long simdiMs = millis();
  int anlikButonDurumu = digitalRead(GPKEY);

  // Durum 0 (BOSTA): Butona basılma anını (HIGH -> LOW geçişini) algıla
  if (butonDurumMakinesi == 0) {
    if (oncekiButonDurumu == HIGH && anlikButonDurumu == LOW &&
        (simdiMs - sonIslemMs >= DEBOUNCE_SURESI_MS)) {
      sonIslemMs = simdiMs;
      basmaBaslangicMs = simdiMs;
      butonDurumMakinesi = 1; // Durumu BASILI olarak güncelle
      Serial.println("Butona basildi, sure olculuyor...");
    }
  }
  // Durum 1 (BASILI): Butonun bırakılma anını (LOW -> HIGH geçişini) algıla
  else if (butonDurumMakinesi == 1) {
    if (oncekiButonDurumu == LOW && anlikButonDurumu == HIGH &&
        (simdiMs - sonIslemMs >= DEBOUNCE_SURESI_MS)) {
      sonIslemMs = simdiMs;
      unsigned long basiliKalmaSuresiMs = simdiMs - basmaBaslangicMs;

      basmaSonucunuYazdir(basiliKalmaSuresiMs);
      butonDurumMakinesi = 0; // Durumu tekrar BOSTA konumuna döndür
    }
  }

  oncekiButonDurumu = anlikButonDurumu;
  delay(DONGU_GECIKME_MS);
}