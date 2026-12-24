/*
 * Deneyap 101 - Proje 014: Hafızalı Sıcaklık Takipçisi
 * Seviye   : Seviye 1 (Sıfır Ekstra Donanım)
 * Donanım  : Deneyap Kart v2 (Dahili Sıcaklık Sensörü, Kalıcı Hafıza / NVS ve GPKEY)
 * Konu     : temperatureRead() ile sıcaklık ölçümü ve Preferences (NVS) ile kalıcı veri saklama
 */

#include "deneyap.h"
#include <Preferences.h> // ESP32/Deneyap paketinde dahili gelen kalıcı hafıza (NVS) kütüphanesi

// Ölçüm aralığı (milisaniye cinsinden: 2000 ms = 2 saniye)
constexpr unsigned long OLCUM_ARALIGI_MS = 2000;

// Seri Monitör haberleşme hızı
constexpr long SERI_HIZ = 115200;

// Kalıcı hafıza (NVS) işlemleri için nesne oluşturuyoruz
Preferences hafiza;

// Kayıtlı en yüksek sıcaklık değerini tutacak değişken
float rekorSicaklik = -100.0f;

void setup() {
  Serial.begin(SERI_HIZ);
  delay(1000);

  // Rekoru sıfırlamak için dahili GPKEY butonunu giriş olarak ayarla
  pinMode(GPKEY, INPUT);

  // "sicaklik" adında bir kalıcı hafıza alanı aç (false = hem okuma hem yazma modu)
  hafiza.begin("sicaklik", false);

  // --- KALICI HAFIZAYI (NVS) KODLA SIFIRLAMA (Opsiyonel) ---
  // Hafızadaki kayıtlı rekoru sıfırlamak için aşağıdaki satırlardan birinin
  // başındaki "//" işaretini kaldırıp kodu karta bir kez yükleyin.
  // Sıfırlandıktan sonra satırı tekrar yorum yapıp kodu yeniden yüklemeyi unutmayın!
  //
  //hafiza.remove("rekor"); // Sadece "rekor" anahtarını siler
  //hafiza.clear();         // "sicaklik" alanındaki tüm kayıtları tamamen siler

  // Daha önce kaydedilmiş rekoru hafızadan oku (Eğer hiç kayıt yoksa -100.0 döndürür)
  rekorSicaklik = hafiza.getFloat("rekor", -100.0f);

  Serial.println("================================================");
  Serial.println("Proje 014: Hafizali Sicaklik Takipcisi");
  Serial.println("USB kablosunu cikarip taksaniz bile rekor silinmez!");
  Serial.println("Rekoru sifirlamak icin GPKEY butonuna basin.");
  Serial.println("------------------------------------------------");

  if (rekorSicaklik == -100.0f) {
    Serial.println("Hafizada henuz kayitli bir rekor yok.");
  } else {
    Serial.print("Hafizadan Okunan Eski Rekor: ");
    Serial.print(rekorSicaklik, 1);
    Serial.println(" C");
  }
  Serial.println("================================================\n");
}

void loop() {
  // 1. GPKEY butonuna basıldıysa (basıldığında LOW okunur) kalıcı hafızadaki rekoru sıfırla
  if (digitalRead(GPKEY) == LOW) {
    hafiza.remove("rekor"); // Hafızadaki "rekor" kaydını sil
    rekorSicaklik = -100.0f;
    Serial.println("\n>> [SIFIRLANDI] Kalici hafizadaki sicaklik rekoru silindi!\n");
    delay(1000); // Tek basışta art arda tetiklenmemesi için kısa bekleme
    return;
  }

  // 2. İşlemcinin dahili sıcaklık sensörünü oku (°C cinsinden)
  float anlikSicaklik = temperatureRead();

  // 3. Anlık sıcaklık, kayıtlı rekordan en az 0.1 C yüksekse yeni rekoru kalıcı hafızaya yaz
  if (anlikSicaklik > rekorSicaklik + 0.1f) {
    rekorSicaklik = anlikSicaklik;
    hafiza.putFloat("rekor", rekorSicaklik); // Veriyi silinmeyecek şekilde NVS'ye kaydet

    Serial.print("[YENI REKOR KAYDEDILDI!] ");
  }

  // 4. Anlık ve rekor sıcaklık değerlerini Seri Monitör'e yazdır
  Serial.print("Anlik Sicaklik: ");
  Serial.print(anlikSicaklik, 1);
  Serial.print(" C  |  Tum Zamanlarin Rekoru: ");
  Serial.print(rekorSicaklik, 1);
  Serial.println(" C");

  delay(OLCUM_ARALIGI_MS);
}
