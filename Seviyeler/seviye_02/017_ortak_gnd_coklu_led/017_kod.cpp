/*
 * Deneyap 101 - Proje 017: Ortak GND Hattı ve Çoklu LED (Trafik Lambası & PWM)
 * Seviye   : Seviye 2 (Temel Elektronik ve Harici Bileşenler)
 * Donanım  : Deneyap Kart V2 Type-C, Breadboard, 3x LED (Kırmızı, Sarı, Yeşil), 3x 220 Ω Direnç
 * Konu     : Ortak GND şeridi kullanımı, çoklu dijital çıkış ve harici pinlerde PWM parlaklık kontrolü
 */

// Deneyap Kart V2 Type-C'ye özel pin isimlerini (A0, A1, A2 vb.) ve donanım tanımlarını koda dahil eder.
#include "deneyap.h"

// Harici LED'lerin bağlı olduğu Deneyap Kart V2 Type-C pinleri
constexpr uint8_t KIRMIZI_LED_PIN = A0; // Kırmızı LED'in 220 Ω direnç üzerinden bağlı olduğu pin
constexpr uint8_t SARI_LED_PIN    = A1; // Sarı LED'in 220 Ω direnç üzerinden bağlı olduğu pin
constexpr uint8_t YESIL_LED_PIN   = A2; // Yeşil LED'in 220 Ω direnç üzerinden bağlı olduğu pin

// Trafik lambası aşamalarındaki bekleme süreleri (milisaniye cinsinden: 1000 ms = 1 saniye)
constexpr unsigned long KIRMIZI_SURE_MS = 3000; // Kırmızı ışık 3 saniye yanar
constexpr unsigned long SARI_SURE_MS    = 1000; // Sarı ışık 1 saniye yanar
constexpr unsigned long YESIL_SURE_MS   = 2000; // Yeşil ışık 2 saniye yanar

// Tüm LED'leri tek seferde söndüren yardımcı fonksiyon.
// Her aşamada 3 satır kodu tekrar yazmak yerine bu fonksiyonu çağırırız.
void tumLedleriKapat() {
  analogWrite(KIRMIZI_LED_PIN, 0); // Kırmızı LED'e 0 (kapalı) sinyali gönder
  analogWrite(SARI_LED_PIN, 0);    // Sarı LED'e 0 (kapalı) sinyali gönder
  analogWrite(YESIL_LED_PIN, 0);   // Yeşil LED'e 0 (kapalı) sinyali gönder
}

void setup() {
  // Bilgisayardaki Seri Monitör ile haberleşmeyi 115200 hızında başlatır
  Serial.begin(115200);

  // LED'lerin bağlı olduğu A0, A1 ve A2 pinlerini dışarıya sinyal verecek şekilde ÇIKIŞ (OUTPUT) yapar
  pinMode(KIRMIZI_LED_PIN, OUTPUT);
  pinMode(SARI_LED_PIN, OUTPUT);
  pinMode(YESIL_LED_PIN, OUTPUT);

  // Kart açıldığında istenmeyen bir ışık yanmaması için başlangıçta tüm LED'leri kapatır
  tumLedleriKapat();
  Serial.println("Proje 017 Basladi: Trafik Lambasi ve PWM Nefes Efekti");
}

void loop() {
  // =========================================================================
  // BÖLÜM 1: TRAFİK LAMBASI SENARYOSU (Çoklu Çıkış Yönetimi)
  // =========================================================================

  // 1. Aşama: Sadece Kırmızı yanar (Dur)
  Serial.println("[Trafik Lambasi] KIRMIZI - Dur");
  tumLedleriKapat();                 // Önceki aşamadan açık kalan LED varsa kapat
  analogWrite(KIRMIZI_LED_PIN, 255); // 255 = Tam parlaklık (digitalWrite HIGH ile aynı etki)
  delay(KIRMIZI_SURE_MS);            // 3 saniye bekle

  // 2. Aşama: Kırmızı yanarken Sarı da açılır (Hazırlan)
  Serial.println("[Trafik Lambasi] KIRMIZI + SARI - Hazirlan");
  analogWrite(SARI_LED_PIN, 255);    // Kırmızıyı kapatmadan Sarı LED'i de tam parlaklıkta aç
  delay(SARI_SURE_MS);               // 1 saniye bekle

  // 3. Aşama: Sadece Yeşil yanar (Geç)
  Serial.println("[Trafik Lambasi] YESIL - Gec");
  tumLedleriKapat();                 // Kırmızı ve Sarıyı kapat
  analogWrite(YESIL_LED_PIN, 255);   // Yeşil LED'i tam parlaklıkta aç
  delay(YESIL_SURE_MS);              // 2 saniye bekle

  // Bölüm 2'ye geçmeden önce tüm LED'leri kapatıp yarım saniye bekle
  tumLedleriKapat();
  delay(500);

  // =========================================================================
  // BÖLÜM 2: HARİCİ PINLERDE PWM NEFES EFEKTİ (0 - 255 Parlaklık Geçişi)
  // =========================================================================
  Serial.println("[PWM Modu] Sirali Nefes Efekti Basliyor...");

  // 3 LED pinini tek bir dizi (array) içinde toplayarak döngüyle sırayla kontrol ediyoruz
  uint8_t ledPinleri[3] = {KIRMIZI_LED_PIN, SARI_LED_PIN, YESIL_LED_PIN};

  // Dış döngü: Sırasıyla 0 (Kırmızı), 1 (Sarı) ve 2 (Yeşil) indeksindeki LED'i seçer
  for (int i = 0; i < 3; i++) {

    // İç döngü 1: Seçili LED'in parlaklığını 0'dan 255'e 5'er 5'er artır (nefes alma)
    for (int parlaklik = 0; parlaklik <= 255; parlaklik += 5) {
      analogWrite(ledPinleri[i], parlaklik);
      delay(15); // Geçişin gözle yumuşak görünmesi için kısa bekleme
    }

    // İç döngü 2: Seçili LED'in parlaklığını 255'ten 0'a 5'er 5'er azalt (nefes verme)
    for (int parlaklik = 255; parlaklik >= 0; parlaklik -= 5) {
      analogWrite(ledPinleri[i], parlaklik);
      delay(15);
    }
  }

  // Tüm döngü başa dönmeden önce yarım saniye bekle
  delay(500);
}