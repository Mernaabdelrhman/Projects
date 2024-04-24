#include <SPI.h>
#include "mcp2515_can.h"
#include<Arduino.h>

const int spiCSPin = 10;
const int ledPin = 2;
boolean ledON = 1;

mcp2515_can CAN(spiCSPin);

void setup()
{
    Serial.begin(115200);
    pinMode(ledPin,OUTPUT);

    while (CAN_OK != CAN.begin(CAN_500KBPS))
    {
        Serial.println("CAN BUS Init Failed");
        delay(100);
    }
    Serial.println("CAN BUS  Init OK!");
}


void loop() {
    if (CAN.checkReceive() == CAN_MSGAVAIL) {
        unsigned char len = 0;
        unsigned char buf[1];

        CAN.readMsgBuf(&len, buf);

        unsigned long canId = CAN.getCanId();

        Serial.println("-----------------------------");
        Serial.print("Data from ID: 0x");
        Serial.println(canId, HEX);

        for (int i = 0; i < len; i++) {
            Serial.print(buf[i]);
            Serial.print("\t");

            if (ledON && buf[i] == 1) {
                digitalWrite(ledPin, HIGH);
                ledON = 0;
                delay(500);
            } else if (!ledON && buf[i] == 0) {
                digitalWrite(ledPin, LOW);
                ledON = 1;
            }
        }
        Serial.println();
    }
}
