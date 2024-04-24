#include <SPI.h>
#include <mcp2515_can.h>
#include <Arduino.h>

const int spiCSPin = 10;
int ledHIGH = 1;
int ledLOW = 0;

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
}

  unsigned char stmp[1] = {0}; 

void loop() {
  Serial.println("Enter Command:");

  while (Serial.available() == 0) {}

  String command = Serial.readString();
  
  command.trim();

  unsigned char stmp[1] = {0}; 

  if (command == "ON") {
     stmp[0] = 1; 
  } else if (command == "OFF") {
     stmp[0] = 0; 
  }

  CAN.sendMsgBuf(0x43, 0, 1, stmp);

}

