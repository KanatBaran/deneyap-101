/*
 * Deneyap 101 - Proje 006: Bilgisayarla Konuşan Kart (Buton Sayacı)
 * Hedef Kitle : Ortaokul & Lise (Seviye 1 - Sıfır Ekstra Donanım)
 * Dahili Donanım : GPKEY, Seri Port (UART)
 * Konu         : Seri Port ekranı (Serial.print / Serial.println), sayaç mantığı ve basit debounce
 * Not          : Seri Port (RX/TX) aktif olduğu için dahili RGB LED kullanılmaz.
 */

#include "deneyap.h"

constexpr long SERI_HIZ = 115200;         // Seri Monitör haberleşme hızı (baud rate)
constexpr int DEBOUNCE_SURESI_MS = 200;   // Tek basışta çoklu sayımı önleyen kısa bekleme süresi
constexpr int DONGU_GECIKME_MS = 20;      // Okuma döngüsü için kısa bekleme süresi

// GPKEY butonuna basılma sayısını tutan sayaç değişkeni
int butonSayaci = 0;

void setup() {
  // Bilgisayar ile Seri Port üzerinden haberleşmeyi başlatıyoruz
  Serial.begin(SERI_HIZ);

  // Kart üzerindeki dahili GPKEY butonunu giriş (INPUT) olarak ayarlıyoruz
  pinMode(GPKEY, INPUT);
  
}

void loop() {
  // GPKEY butonunun anlık durumunu okuyoruz
  int butonDurumu = digitalRead(GPKEY);

  if (butonDurumu == LOW) {
    // Buton sayacını 1 artır
    butonSayaci++;

    // Güncel sayacı Seri Monitör'e biçimli şekilde yazdır
    Serial.print("Butona basildi! Toplam Basma Sayisi: ");
    Serial.println(butonSayaci);

    // Buton sıçramasını (debounce) önlemek ve tek basışta art arda saymasını
    // engellemek için kısa süre bekliyoruz
    delay(DEBOUNCE_SURESI_MS);
  }

  delay(DONGU_GECIKME_MS);
}