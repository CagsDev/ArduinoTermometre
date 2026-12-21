#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
const int lm35Pin = A0;


float minTemp = 999.0;
float maxTemp = -999.0;

void setup() {
  Serial.begin(9600);

  
  analogReference(INTERNAL);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("OLED bulunamadi! Adresi 0x3D deneyin."));
    for (;;);
  }
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(15, 25);
  display.println("ISI TEST BASLIYOR");
  display.display();
  delay(1000);
}


void loop() {
  long toplam = 0;
  for (int i = 0; i < 50; i++) {
    toplam += analogRead(lm35Pin);
    delay(5);
  }
  float ortalama = toplam / 50.0;
  float tempC = (ortalama * 110.0) / 1024.0;


  if (tempC < minTemp) minTemp = tempC;
  if (tempC > maxTemp) maxTemp = tempC;

  
  Serial.print("Sicaklik: ");
  Serial.print(tempC, 1);
  Serial.print(" C | Min: ");
  Serial.print(minTemp, 1);
  Serial.print(" C | Max: ");
  Serial.println(maxTemp, 1);


  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("KASA IC SICAKLIK"); // BAŞLIĞI BURAYA YAZABİLİRSİNİZ, BEN KASA İÇİ SICAKLIK YAZDIM SİZ ODA SICAKLIĞI Vb. GİBİ ŞEYLER YAZABİLİRSİNİZ
  display.drawLine(0, 10, 128, 10, SSD1306_WHITE);
  display.setTextSize(3);
  display.setCursor(10, 18);
  display.print(tempC, 1);
  display.setTextSize(1);
  display.print(" o");
  display.setTextSize(2);
  display.print("C");


  int barGenislik = map(constrain((int)tempC, 15, 80), 15, 80, 0, 124);
  display.drawRect(0, 44, 128, 8, SSD1306_WHITE);
  display.fillRect(2, 46, barGenislik, 4, SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 56);
  display.print("MIN: ");
  display.print(minTemp, 1);
  display.print("C");
  display.setCursor(68, 56);
  display.print("MAX: ");
  display.print(maxTemp, 1);
  display.print("C");


  display.display();
  delay(250);
}
//diy.otransistor
