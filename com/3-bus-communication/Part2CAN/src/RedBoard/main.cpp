#include <Wire.h>
#include <SPI.h>
#include <mcp2515_can.h>
#include <Wire.h>
#include "SparkFun_Qwiic_Joystick_Arduino_Library.h"

#define JOYSTICK_ADDR 0x20 
const int spiCSPin = 10;

mcp2515_can CAN(spiCSPin);
int readJoystickAxis(char axis);
JOYSTICK joystick;

void setup()
{
  Serial.begin(9600);
  Wire.begin();

  while (CAN_OK != CAN.begin(CAN_500KBPS))
  {
    Serial.println("CAN BUS init Failed");
    delay(100);
  }
  Serial.println("CAN BUS Shield Init OK!");

  if (joystick.begin() == false)
  {
    Serial.println("Joystick does not appear to be connected. Please check wiring. Freezing...");
    while (1)
      ;
  }
}
unsigned char msg[1] = {0};

void loop()
{
  int x = joystick.getHorizontal();
  int y = joystick.getVertical();

  Serial.print("X: ");
  Serial.print(x);
  Serial.print(", Y: ");
  Serial.println(y);

  if (y >= 0 && y < 486 && x == 514)
  {
    msg[0] = 1;
    CAN.sendMsgBuf(0x43, 0, 1, msg);
    Serial.println("Sent LEFT command to Device A");
  }
  else if (y <= 1023 && y > 486 && x == 514)
  {
    msg[0] = 2;
    CAN.sendMsgBuf(0x43, 0, 1, msg);
    Serial.println("Sent RIGHT command to Device A");
  }
  else if (x == 514 && y == 486)
  {
    msg[0] = 3;
    CAN.sendMsgBuf(0x43, 0, 1, msg);
    Serial.println("Sent MIDDLE command to Device A");
  }

  if (x <= 1023 && x > 514 && y == 486)
  {
    msg[0] = 1;
    CAN.sendMsgBuf(0x42, 0, 1,msg);
    Serial.println("Sent HIGH_BEAM_ON command to Device B");
  }
  else if ((x >= 0 && x < 514 && y == 486))
  {
    msg[0] = 2;
    CAN.sendMsgBuf(0x42, 0, 1, msg);
    Serial.println("Sent HIGH_BEAM_OFF command to Device B");
  }

}
