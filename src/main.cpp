#include <SPI.h>
#include <MFRC522.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <ESP32Servo.h>

#define MOSI_PIN 13
#define MISO_PIN 12
#define SCK_PIN 14
#define SS_PIN 33
#define RST_PIN 0

#define OLED_SDA 21
#define OLED_SCL 22

#define SERVO_PIN 17

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
MFRC522 mfrc522(SS_PIN, RST_PIN);
Servo myServo;

bool isOpen = false;
void tampilOLED(String text);
void setup() {
  Serial.begin(115200);

  SPI.begin(SCK_PIN, MISO_PIN, MOSI_PIN, SS_PIN);
  mfrc522.PCD_Init();

  Wire.begin(OLED_SDA, OLED_SCL);
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.clearDisplay();
  display.setTextSize(2);
  display.setTextColor(WHITE);

  myServo.attach(SERVO_PIN);
  myServo.write(0);

  tampilOLED("Terkunci");
}

void loop() {
  if (!mfrc522.PICC_IsNewCardPresent()) return;
  if (!mfrc522.PICC_ReadCardSerial()) return;

  if (!isOpen) {
    myServo.write(90);
    tampilOLED("Terbuka");
    isOpen = true;
  } else {
    myServo.write(0);
    tampilOLED("Terkunci");
    isOpen = false;
  }

  mfrc522.PICC_HaltA();
  delay(1000);
}

void tampilOLED(String text) {
  display.clearDisplay();
  display.setCursor(0, 20);
  display.println(text);
  display.display();
}
