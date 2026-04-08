#include <string>
#include <Wire.h>
#include <SPI.h>
#include <MFRC522.h>
#include <Adafruit_SSD1306.h>
#include "Keyboard.h"

Adafruit_SSD1306 display(128, 64, &Wire, -1);

MFRC522 mfrc522;
MFRC522::MIFARE_Key sector0key = {0xA6, 0xA7, 0xA8, 0xA9, 0xAA, 0xAB};

void displayText(const char *msg)
{
  display.clearDisplay();
  display.setCursor(0, 0);
  display.setTextSize(1); // Draw 2X-scale text
  display.setTextColor(SSD1306_WHITE);
  display.print(msg);
  display.display();
}

void waitSerialLoop()
{
  if (!Serial)
    for (;;)
      if (Serial)
        break;
      else
        delay(1000);
}

void setup()
{
  Serial.begin(9600);
  Keyboard.begin();
  pinMode(LED_BUILTIN, OUTPUT);

  // OLED Display
  Wire.setSDA(16);
  Wire.setSCL(17);

  // RC522
  SPI.setMISO(4);
  SPI.setMOSI(3);
  SPI.setSCK(2);
  SPI.setCS(5);
  SPI.begin();

  // 0x3C for 128x64 display
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C))
  {
    Serial.println(F("SSD1306 allocation failed"));
  }

  display.display();
  delay(1000);

  mfrc522.PCD_Init(5, UINT8_MAX);
}

void loop()
{

  if (!mfrc522.PICC_IsNewCardPresent() || !mfrc522.PICC_ReadCardSerial())
  {
    displayText("Pls Present Card");
    return;
  }
  char uid[25] = {0};
  byte pos = 0;
  for (byte i = 0; i < mfrc522.uid.size; i++)
    pos += sprintf(uid + pos, "%02X", mfrc522.uid.uidByte[i]);

  byte buffer[18];
  byte bufferSize = sizeof(buffer);
  mfrc522.PCD_Authenticate(MFRC522::PICC_CMD_MF_AUTH_KEY_A, 1, &sector0key, &(mfrc522.uid));
  MFRC522::StatusCode status = mfrc522.MIFARE_Read(1, buffer, &bufferSize);
  if (status != MFRC522::STATUS_OK)
    return;

  char sid[9];
  for (byte i = 0; i < 8; i++)
    sid[i] = (char)buffer[i + 2];
  sid[8] = '\0';

  Keyboard.print(uid);
  Keyboard.print(";");
  Keyboard.println(sid);

  digitalWrite(LED_BUILTIN, HIGH);
  displayText(sid);

  Serial.print(uid);
  Serial.print(";");
  Serial.print(sid);
  Serial.println(";");

  mfrc522.PICC_HaltA();
  mfrc522.PCD_StopCrypto1();

  while (mfrc522.PICC_IsNewCardPresent() || mfrc522.PICC_ReadCardSerial())
    delay(200);

  delay(300);
  digitalWrite(LED_BUILTIN, LOW);
}