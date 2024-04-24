#include <SPI.h>
#include <mcp2515_can.h>

const int spiCSPin = 10;
const int ledAPin = 2;
const int ledAPin2 = 3;
unsigned long previousMillis = 0;
const int BLINK_INTERVAL_MS = 100;
boolean ledA2On = false;
boolean ledAOn = false;

mcp2515_can CAN(spiCSPin);

void setup()
{
    Serial.begin(115200);

    while (CAN_OK != CAN.begin(CAN_500KBPS))
    {
        Serial.println("CAN BUS init Failed");
        delay(100);
    }
    Serial.println("CAN BUS Shield Init OK!");

    pinMode(ledAPin, OUTPUT);
}

void loop()
{
    unsigned char len = 0;
    unsigned char buf[1];

    if (CAN_MSGAVAIL == CAN.checkReceive())
    {
        CAN.readMsgBuf(&len, buf);

        unsigned long canId = CAN.getCanId();

        if (canId == 0x43)
        {
            if (buf[0] == 1)
            {
                unsigned long currentMillis = millis();

                if (currentMillis - previousMillis >= BLINK_INTERVAL_MS)
                {
                    previousMillis = currentMillis;

                    if (ledAOn)
                    {
                        digitalWrite(ledAPin, LOW);
                    }
                    else
                    {
                        digitalWrite(ledAPin, HIGH);
                    }

                    ledAOn = !ledAOn;
                }
            }
            else if (buf[0] == 2)
            {
                unsigned long currentMillis = millis();

                if (currentMillis - previousMillis >= BLINK_INTERVAL_MS)
                {
                    previousMillis = currentMillis;

                    if (ledA2On)
                    {
                        digitalWrite(ledAPin2, LOW);
                    }
                    else
                    {
                        digitalWrite(ledAPin2, HIGH);
                    }

                    ledA2On = !ledA2On;
                }
            }
            else if (buf[0] == 3)
            {
                digitalWrite(ledAPin, LOW);
                digitalWrite(ledAPin2, LOW);
                ledAOn = false;
                ledA2On = false;
            }
        }
    }
}
