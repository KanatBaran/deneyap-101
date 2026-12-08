/*
 * Deneyap 101 - Proje 005: Renk Değiştiren Lamba (Mod Geçişi)
 * Donanım : Deneyap Kart v2 Type-C (Ekstra donanım gerekmez)
 * Konu    : Değişken/sayaç mantığı, basit buton debounce ve mod geçişi
 */

#include "deneyap.h"

constexpr uint8_t PARLAKLIK = 150;       // 0-255 arası güvenli LED parlaklık değeri
constexpr int DEBOUNCE_SURESI_MS = 200;  // Butona basıldığında çift okumayı önleyen bekleme süresi
constexpr int DONGU_GECIKME_MS = 20;     // Okuma döngüsü için kısa bekleme süresi

// Geçerli renk modunu tutan sayaç değişkeni (0: Kapalı, 1: Kırmızı, 2: Yeşil, 3: Mavi)
int aktifMod = 0;

void tumRenkleriKapat() {
  // Dahili RGB LED'in tüm renk kanallarını kapatır
  neopixelWrite(RGBLED, 0, 0, 0);
}

void moduUygula(int mod) {
  // Seçili moda göre dahili RGB LED'in rengini ayarlar
  if (mod == 0) {
    tumRenkleriKapat();
  } else if (mod == 1) {
    neopixelWrite(RGBLED, PARLAKLIK, 0, 0); // Kırmızı
  } else if (mod == 2) {
    neopixelWrite(RGBLED, 0, PARLAKLIK, 0); // Yeşil
  } else if (mod == 3) {
    neopixelWrite(RGBLED, 0, 0, PARLAKLIK); // Mavi
  }
}

void setup() {
  // Kart üzerindeki dahili GPKEY butonunu giriş (INPUT) olarak ayarlıyoruz
  pinMode(GPKEY, INPUT);

  // Başlangıçta dahili RGB LED'i kapalı (Mod 0) duruma getiriyoruz
  moduUygula(aktifMod);
}

void loop() {
  // GPKEY butonunun anlık durumunu okuyoruz
  // (Dahili buton pull-up yapısında olduğu için basıldığında LOW, bırakıldığında HIGH okunur)
  int butonDurumu = digitalRead(GPKEY);

  if (butonDurumu == LOW) {
    // Mod sayacını bir artır ve 4'e ulaştığında tekrar 0'a döndür (0 -> 1 -> 2 -> 3 -> 0)
    aktifMod = (aktifMod + 1) % 4;

    // Yeni moda karşılık gelen LED rengini yak
    moduUygula(aktifMod);

    // Mekanik buton sıçramasını (debounce) önlemek ve tek basışta birden fazla mod
    // atlanmasını engellemek için kısa bir süre bekliyoruz
    delay(DEBOUNCE_SURESI_MS);
  }

  delay(DONGU_GECIKME_MS);
}