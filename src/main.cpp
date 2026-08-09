#include <Arduino.h>
#include <SPI.h>
#include <MFRC522.h>

constexpr uint8_t SS_PIN = 5;
constexpr uint8_t RST_PIN = 21;
constexpr uint8_t SCK_PIN = 18;
constexpr uint8_t MOSI_PIN = 23;
constexpr uint8_t MISO_PIN = 19;

MFRC522 rfid(SS_PIN, RST_PIN);

static void printUid(const MFRC522::Uid &uid) {
  for (byte index = 0; index < uid.size; index++) {
    if (uid.uidByte[index] < 0x10) {
      Serial.print('0');
    }
    Serial.print(uid.uidByte[index], HEX);
    if (index + 1 < uid.size) {
      Serial.print(':');
    }
  }
}

void setup() {
  Serial.begin(115200);
  delay(200);

  SPI.begin(SCK_PIN, MISO_PIN, MOSI_PIN, SS_PIN);
  rfid.PCD_Init();

  Serial.println("RC522 ready. Tap a card to read its UID and tag type.");
}

void loop() {
  if (!rfid.PICC_IsNewCardPresent()) {
    delay(50);
    return;
  }

  if (!rfid.PICC_ReadCardSerial()) {
    delay(50);
    return;
  }

  MFRC522::PICC_Type piccType = rfid.PICC_GetType(rfid.uid.sak);

  Serial.print("Card UID: ");
  printUid(rfid.uid);
  Serial.println();

  Serial.print("Tag type: ");
  Serial.println(rfid.PICC_GetTypeName(piccType));

  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();
  delay(500);
}