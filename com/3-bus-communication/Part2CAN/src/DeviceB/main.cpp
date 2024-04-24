#include <SPI.h>
#include <mcp2515_can.h>

const int spiCSPin = 10;
const int ledBPin = 3; 

mcp2515_can CAN(spiCSPin);

void setup() {
    Serial.begin(115200);

    while (CAN_OK != CAN.begin(CAN_500KBPS)) {
        Serial.println("CAN BUS init Failed");
        delay(100);
    }
    Serial.println("CAN BUS Shield Init OK!");

    pinMode(ledBPin, OUTPUT);
}

void loop() {
    unsigned char len = 0;
    unsigned char buf[1];

    if (CAN_MSGAVAIL == CAN.checkReceive()) {
        CAN.readMsgBuf(&len, buf);

        unsigned long canId = CAN.getCanId();

        if (canId == 0x42) {
            if (buf[0] == 1) {
                digitalWrite(ledBPin, HIGH); 
            } else if (buf[0] == 2) {
                digitalWrite(ledBPin, LOW);
            }
        }
    }
}
