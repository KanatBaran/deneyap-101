/*
 * Deneyap 101 - Proje 019: Potansiyometre ile Analog Okuma ve LED Parlaklığı
 * Ekstra Donanım : Breadboard, Potansiyometre, Harici LED, 220 Ω direnç, jumper kablolar
 * Dahili Donanım : Seri Port (UART), ADC ve PWM pinleri
 * Konu           : 12-bit ADC (0–4095) okuma, map() ile ölçekleme ve PWM parlaklık kontrolü
 * Not            : Potansiyometreyi yalnızca 3,3 V hattından besleyin; analog girişe 3,3 V üzeri gerilim vermeyin.
 */

#include "deneyap.h"

// Fiziksel bağlantıya göre pin tanımları
constexpr uint8_t POT_PIN = D0;        // Potansiyometre orta bacağı (3,3 V max analog giriş)
constexpr uint8_t LED_PIN = A0;        // Harici LED + 220 Ω direnç hattı (PWM çıkışı)

// Ölçekleme ve haberleşme sabitleri
constexpr long SERI_HIZ = 115200;
constexpr int ADC_MIN = 0;
constexpr int ADC_MAX = 4095;          // Deneyap Kart 12-bit ADC maksimum değeri
constexpr int PWM_MIN = 0;
constexpr int PWM_MAX = 255;           // 8-bit PWM maksimum parlaklık değeri
constexpr unsigned long DONGU_GECIKME_MS = 50;

void setup() {/*
 * Deneyap 101 - Proje 019: Potansiyometre ile Analog Okuma ve LED Parlaklığı
 * Hedef Kitle    : Ortaokul ileri & Lise (Seviye 2 - Temel Elektronik)
 * Ekstra Donanım : Breadboard, Potansiyometre, Harici LED, 220 Ω direnç, jumper kablolar
 * Dahili Donanım : Seri Port (UART), ADC ve PWM pinleri
 * Konu           : 12-bit ADC (0–4095) okuma, map() ile ölçekleme ve PWM parlaklık kontrolü
 * Not            : Potansiyometreyi yalnızca 3,3 V hattından besleyin; analog girişe 3,3 V üzeri gerilim vermeyin.
 */

#include "deneyap.h"

// Fiziksel bağlantıya göre pin tanımları
constexpr uint8_t POT_PIN = D0;        // Potansiyometre orta bacağı (3,3 V max analog giriş)
constexpr uint8_t LED_PIN = A0;        // Harici LED + 220 Ω direnç hattı (PWM çıkışı)

// Ölçekleme ve haberleşme sabitleri
constexpr long SERI_HIZ = 115200;
constexpr int ADC_MIN = 0;
constexpr int ADC_MAX = 4095;          // Deneyap Kart 12-bit ADC maksimum değeri
constexpr int PWM_MIN = 0;
constexpr int PWM_MAX = 255;           // 8-bit PWM maksimum parlaklık değeri
constexpr unsigned long DONGU_GECIKME_MS = 50;

void setup() {
  Serial.begin(SERI_HIZ);
  pinMode(LED_PIN, OUTPUT);
  analogWrite(LED_PIN, PWM_MIN);

  Serial.println("=== Proje 019: Potansiyometre ile Analog Okuma ve LED Parlakligi ===");
}

void loop() {
  // 1. Potansiyometreden 0–4095 arası 12-bit analog değeri oku
  int hamAdcDegeri = analogRead(POT_PIN);

  // 2. Okunan 0–4095 aralığını PWM parlaklık aralığına (0–255) haritala
  int parlaklik = map(hamAdcDegeri, ADC_MIN, ADC_MAX, PWM_MIN, PWM_MAX);
  parlaklik = constrain(parlaklik, PWM_MIN, PWM_MAX);

  // 3. Hesaplanan parlaklığı harici LED'e PWM sinyali olarak uygula
  analogWrite(LED_PIN, parlaklik);

  // 4. Anlık değerleri Seri Monitör'e yazdır
  Serial.print("Pot (D0) ADC: ");
  Serial.print(hamAdcDegeri);
  Serial.print("  |  LED Parlaklik (0-255): ");
  Serial.println(parlaklik);

  delay(DONGU_GECIKME_MS);
}
  Serial.begin(SERI_HIZ);
  pinMode(LED_PIN, OUTPUT);
  analogWrite(LED_PIN, PWM_MIN);

  Serial.println("=== Proje 019: Potansiyometre ile Analog Okuma ve LED Parlakligi ===");
}

void loop() {
  // 1. Potansiyometreden 0–4095 arası 12-bit analog değeri oku
  int hamAdcDegeri = analogRead(POT_PIN);

  // 2. Okunan 0–4095 aralığını PWM parlaklık aralığına (0–255) haritala
  int parlaklik = map(hamAdcDegeri, ADC_MIN, ADC_MAX, PWM_MIN, PWM_MAX);
  parlaklik = constrain(parlaklik, PWM_MIN, PWM_MAX);

  // 3. Hesaplanan parlaklığı harici LED'e PWM sinyali olarak uygula
  analogWrite(LED_PIN, parlaklik);

  // 4. Anlık değerleri Seri Monitör'e yazdır
  Serial.print("Pot (D0) ADC: ");
  Serial.print(hamAdcDegeri);
  Serial.print("  |  LED Parlaklik (0-255): ");
  Serial.println(parlaklik);

  delay(DONGU_GECIKME_MS);
}