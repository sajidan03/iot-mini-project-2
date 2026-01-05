// #include <SPI.h>
// #include <MFRC522.h>
// #include <Wire.h>
// #include <Adafruit_GFX.h>
// #include <Adafruit_SSD1306.h>
// #include <ESP32Servo.h>

// #define MOSI_PIN 13
// #define MISO_PIN 12
// #define SCK_PIN 14
// #define SS_PIN 33
// #define RST_PIN 5

// #define OLED_SDA 21
// #define OLED_SCL 22

// #define SERVO_PIN 17

// #define SCREEN_WIDTH 128
// #define SCREEN_HEIGHT 64

// Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
// MFRC522 mfrc522(SS_PIN, RST_PIN);
// Servo myServo;

// bool isOpen = false;
// void tampilOLED(String text);
// void setup() {
//   Serial.begin(115200);

//   SPI.begin(SCK_PIN, MISO_PIN, MOSI_PIN, SS_PIN);
//   mfrc522.PCD_Init();

//   Wire.begin(OLED_SDA, OLED_SCL);
//   display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
//   display.clearDisplay();
//   display.setTextSize(2);
//   display.setTextColor(WHITE);

//   myServo.attach(SERVO_PIN);
//   myServo.write(0);

//   tampilOLED("Terkunci");
// }

// void loop() {
//   if (!mfrc522.PICC_IsNewCardPresent()) return;
//   if (!mfrc522.PICC_ReadCardSerial()) return;

//   if (!isOpen) {
//     myServo.write(90);
//     tampilOLED("Terbuka");
//     isOpen = true;
//   } else {
//     myServo.write(0);
//     tampilOLED("Terkunci");
//     isOpen = false;
//   }

//   mfrc522.PICC_HaltA();
//   delay(1000);
// }

// void tampilOLED(String text) {
//   display.clearDisplay();
//   display.setCursor(0, 20);
//   display.println(text);
//   display.display();
// }


// #include <SPI.h>
// #include <MFRC522.h>

// #define MOSI_PIN 13
// #define MISO_PIN 12
// #define SCK_PIN 14
// #define SS_PIN 33
// #define RST_PIN 5

// MFRC522 rfid(SS_PIN, RST_PIN);

// byte authorizedUID[4] = {0x25, 0x2C, 0xDB, 0x52};

// void setup() {
//   Serial.begin(115200);

//   SPI.begin(SCK_PIN, MISO_PIN, MOSI_PIN, SS_PIN);
//   rfid.PCD_Init();

//   Serial.println("Tap RFID/NFC Tag on reader");
// }

// void loop() {
//   if (rfid.PICC_IsNewCardPresent()) {
//     if (rfid.PICC_ReadCardSerial()) {
//       MFRC522::PICC_Type piccType = rfid.PICC_GetType(rfid.uid.sak);

//       if (rfid.uid.uidByte[0] == authorizedUID[0] &&
//           rfid.uid.uidByte[1] == authorizedUID[1] &&
//           rfid.uid.uidByte[2] == authorizedUID[2] &&
//           rfid.uid.uidByte[3] == authorizedUID[3] ) {
//         Serial.println("Authorized Tag");
//       }
//       else
//       {
//         Serial.print("Unauthorized Tag with UID:");
//         for (int i = 0; i < rfid.uid.size; i++) {
//           Serial.print(rfid.uid.uidByte[i] < 0x10 ? " 0" : " ");
//           Serial.print(rfid.uid.uidByte[i], HEX);
//         }
//         Serial.println();
//       }

//       rfid.PICC_HaltA();
//       rfid.PCD_StopCrypto1();
//     }
//   }
// }


#include <SPI.h>
#include <MFRC522.h>

#define SS_PIN 33
#define RST_PIN 5

#define SCK_PIN 18
#define MISO_PIN 19
#define MOSI_PIN 23

MFRC522 rfid(SS_PIN, RST_PIN);

void setup() {
  Serial.begin(115200);
  SPI.begin(SCK_PIN, MISO_PIN, MOSI_PIN, SS_PIN);
  rfid.PCD_Init();
  Serial.println("RC522 READY - TAP CARD");
}

void loop() {
  if (!rfid.PICC_IsNewCardPresent()) return;
  if (!rfid.PICC_ReadCardSerial()) return;

  Serial.print("UID: ");
  for (byte i = 0; i < rfid.uid.size; i++) {
    Serial.print(rfid.uid.uidByte[i], HEX);
    Serial.print(" ");
  }
  Serial.println();

  rfid.PICC_HaltA();
}
