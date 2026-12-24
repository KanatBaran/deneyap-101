/*
 * Deneyap 101 - Proje 018: Harici Buton ve LED (Pull-up / Pull-down)
 * Seviye   : Seviye 2 (Temel Elektronik ve Harici Bileşenler)
 * Donanım  : Deneyap Kart V2 Type-C, Breadboard, 1x 4 Bacaklı Buton, 1x Harici LED, 1x 220 Ω Direnç, Jumper Kablolar
 * Konu     : Harici dijital giriş, INPUT_PULLUP kullanımı, ters mantık (aktif-LOW) ve floating pin çözümü
 */

// Deneyap Kart V2 Type-C'ye özel pin isimlerini (D0, A0 vb.) programa dahil eder.
#include "deneyap.h"

// Devre şemasına uygun pin ve haberleşme sabitleri
constexpr uint8_t LED_PIN   = D0;               // Harici LED pini (220 Ω direnç üzerinden)
constexpr uint8_t BUTON_PIN = A0;               // Harici buton pini (çapraz diğer bacağı ortak GND'ye bağlı)
constexpr long SERI_HIZ     = 115200;           // Seri Monitör haberleşme hızı (baud rate)
constexpr unsigned long DEBOUNCE_SURESI_MS = 30; // Mekanik buton sıçramasını (bounce) bastırma süresi

// Seri Monitör'e sadece durum değiştiğinde yazmak için önceki durumu saklarız (INPUT_PULLUP'ta serbest durum HIGH'dır)
int oncekiButonDurumu = HIGH;

void setup() {
  Serial.begin(SERI_HIZ);

  pinMode(LED_PIN, OUTPUT);

  // INPUT_PULLUP: Kartın içindeki dahili pull-up direncini aktif ederek pini 3,3 V seviyesinde kararlı tutar.
  // Buton serbestken HIGH (1), basılıp GND'ye çekildiğinde LOW (0) okunur.
  // (Deney: INPUT_PULLUP yerine INPUT yazıp A0 kablosunu boşta bırakırsanız "floating pin" kararsızlığını gözlemleyebilirsiniz.)
  pinMode(BUTON_PIN, INPUT_PULLUP);

  digitalWrite(LED_PIN, LOW);
  Serial.println("=== Proje 018: Harici Buton ve LED (INPUT_PULLUP) ===");
  Serial.println("Butona basiniz...");
}

void loop() {
  int butonDurumu = digitalRead(BUTON_PIN);

  // INPUT_PULLUP bağlantısında butona basıldığında pin GND'ye çekildiği için LOW okunur
  if (butonDurumu == LOW) {
    digitalWrite(LED_PIN, HIGH); // Butona basılıyken harici LED yanar
  } else {
    digitalWrite(LED_PIN, LOW);  // Buton bırakılınca harici LED söner
  }

  // Seri Monitör'ü mesajlarla boğmamak için yalnızca buton durumu değiştiğinde bilgi yazdır
  if (butonDurumu != oncekiButonDurumu) {
    if (butonDurumu == LOW) {
      Serial.println("Buton: BASILDI (LOW)  -> LED: ACIK");
    } else {
      Serial.println("Buton: BIRAKILDI (HIGH) -> LED: KAPALI");
    }
    oncekiButonDurumu = butonDurumu;
    delay(DEBOUNCE_SURESI_MS); // Mekanik kontak sıçramasını (bounce) sönümlemek için kısa bekleme
  }
}
