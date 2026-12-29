#include <SPI.h>
#include <RF24.h>

// ESP32-S3-N16R8
// FSPI: SCK=12, MISO=13, MOSI=11
// NRF #1: CE=9,  CSN=5
// NRF #2: CE=14, CSN=21

RF24 radio(9, 5);
RF24 radio1(14, 21);

unsigned int flag = 0;
unsigned int flagv = 0;
int ch = 45;
int ch1 = 45;

void two() {
  if (flagv == 0) ch1 += 4; else ch1 -= 4;
  if (flag == 0)  ch += 2;  else ch -= 2;

  if ((ch1 > 79) && (flagv == 0)) flagv = 1;
  else if ((ch1 < 2) && (flagv == 1)) flagv = 0;

  if ((ch > 79) && (flag == 0)) flag = 1;
  else if ((ch < 2) && (flag == 1)) flag = 0;

  radio.setChannel(ch);
  radio1.setChannel(ch1);
}

void one() {
  radio1.setChannel(random(80));
  radio.setChannel(random(80));
  delayMicroseconds(random(60));
}

void initSP() {
  SPI.begin(12, 13, 11, -1);

  if (radio.begin()) {
    Serial.println("Radio 1 OK (CE=9, CSN=5)");
    radio.setAutoAck(false);
    radio.stopListening();
    radio.setRetries(0, 0);
    radio.setPALevel(RF24_PA_MAX, true);
    radio.setDataRate(RF24_2MBPS);
    radio.setCRCLength(RF24_CRC_DISABLED);
    radio.startConstCarrier(RF24_PA_MAX, ch);
  } else {
    Serial.println("Radio 1 FAIL");
  }

  if (radio1.begin()) {
    Serial.println("Radio 2 OK (CE=14, CSN=21)");
    radio1.setAutoAck(false);
    radio1.stopListening();
    radio1.setRetries(0, 0);
    radio1.setPALevel(RF24_PA_MAX, true);
    radio1.setDataRate(RF24_2MBPS);
    radio1.setCRCLength(RF24_CRC_DISABLED);
    radio1.startConstCarrier(RF24_PA_MAX, ch1);
  } else {
    Serial.println("Radio 2 FAIL");
  }
}

void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.println("Booting...");
  initSP();
}

void loop() {
  two();   // поменяй на two(); если нужен режим свипа
}
