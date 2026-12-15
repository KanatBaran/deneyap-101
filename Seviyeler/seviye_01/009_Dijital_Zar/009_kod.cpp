/*
 * Deneyap 101 - Proje 009: Dijital Zar (Etkileşimli Mini Oyun)
 * Seviye   : Seviye 1 (Sıfır Ekstra Donanım)
 * Donanım  : Deneyap Kart v2 Type-C (GPKEY butonu ve Seri Port)
 * Konu     : Rastgele sayı üretme (random / randomSeed) ve fonksiyon yazma
 */

// Deneyap Kart'ın pin isimlerini (GPKEY gibi) bilgisayara tanıtan kütüphane
#include "deneyap.h"

// Sabit ayarlar
constexpr unsigned long SERI_HIZ = 115200;
constexpr unsigned long DEBOUNCE_SURESI_MS = 200; // Buton sıçramasını önleme süresi

// Değişkenler
int atisSayisi = 0;

// 1 ile 6 arasında rastgele bir zar değeri üreten fonksiyon
int zarAt() {
  // Butona basıldığı anın zamanını (millis) tohum olarak kullanıyoruz.
  // Böylece kart her açıldığında hep aynı sayı dizisini üretmez.
  randomSeed(millis());

  // random(1, 7) komutu 1 dahil, 7 hariç (yani 1, 2, 3, 4, 5 veya 6) sayı üretir.
  return random(1, 7);
}

// Gelen zar sayısını Seri Monitör'de görsel olarak yazdıran fonksiyon
void zarSonucunuYazdir(int gelenSayi) {
  atisSayisi++;

  Serial.println("-------------------------");
  Serial.print(atisSayisi);
  Serial.print(". Atis -> Gelen Zar: ");
  Serial.println(gelenSayi);

  // Zarın üst yüzünü basit karakterlerle çizelim
  switch (gelenSayi) {
    case 1:
      Serial.println("[     ]");
      Serial.println("[  o  ]");
      Serial.println("[     ]");
      break;
    case 2:
      Serial.println("[o    ]");
      Serial.println("[     ]");
      Serial.println("[    o]");
      break;
    case 3:
      Serial.println("[o    ]");
      Serial.println("[  o  ]");
      Serial.println("[    o]");
      break;
    case 4:
      Serial.println("[o   o]");
      Serial.println("[     ]");
      Serial.println("[o   o]");
      break;
    case 5:
      Serial.println("[o   o]");
      Serial.println("[  o  ]");
      Serial.println("[o   o]");
      break;
    case 6:
      Serial.println("[o   o]");
      Serial.println("[o   o]");
      Serial.println("[o   o]");
      break;
  }
}

void setup() {
  // Seri Monitör haberleşmesini 115200 hızında başlat
  Serial.begin(SERI_HIZ);

  // Seri Monitör açılana kadar başlangıç yazılarının kaçmaması için kısa bekleme
  delay(1500);

  // Dahili GPKEY butonunu giriş (INPUT) olarak ayarla
  pinMode(GPKEY, INPUT);

  Serial.println("=== Proje 009: Dijital Zar Oyunu ===");
  Serial.println("Zar atmak icin GPKEY butonuna basin!");
}

void loop() {
  // GPKEY butonuna basıldığında değer LOW olur (pull-up mantığı)
  if (digitalRead(GPKEY) == LOW) {
    int sonuc = zarAt();
    zarSonucunuYazdir(sonuc);

    // Buton bırakılana kadar bekle (basılı tutunca art arda zar atmasın)
    while (digitalRead(GPKEY) == LOW) {
      delay(10);
    }

    // Mekanik buton sıçramasını (debounce) önlemek için kısa bekleme
    delay(DEBOUNCE_SURESI_MS);
  }
}
