#include <SPI.h>
#include <MFRC522.h>

#define SS_PIN 5
#define RST_PIN 2

MFRC522 rfid(SS_PIN, RST_PIN);

void setup() {
  SPI.begin(); // Uses default pins: SCK=18, MISO=19, MOSI=23
  rfid.PCD_Init();
  Serial.begin(115200);
  Serial.println("Scan an RFID tag...");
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
}

