#include <esp_now.h>
#include <WiFi.h>

uint8_t broadcastAddress[] = {0xC0, 0x49, 0xEF, 0x65, 0x4A, 0xB0};

float x;
float y;
float z;

float receivedX;
float receivedY;
float receivedZ;

String success;


typedef struct struct_message {
    float x;
    float y;
    float z;
} struct_message;

struct_message SentMsg;

struct_message ReceivedReadings;

esp_now_peer_info_t peerInfo;

void OnDataSent(const uint8_t *mac_addr, esp_now_send_status_t status) {
  Serial.print("\r\nLast Packet Send Status:\t");
  Serial.println(status == ESP_NOW_SEND_SUCCESS ? "Delivery Success" : "Delivery Fail");
  if (status ==0){
    success = "Delivery Success :)";
  }
  else{
    success = "Delivery Fail :(";
  }
}

void OnDataRecv(const uint8_t * mac, const uint8_t *incomingData, int len) {
  memcpy(&ReceivedReadings, incomingData, sizeof(ReceivedReadings));
  Serial.print("Bytes received: ");
  Serial.println(len);
  receivedX = ReceivedReadings.x;
  receivedY = ReceivedReadings.y;
  receivedZ = ReceivedReadings.z;
}
 
void setup() {

  Serial.begin(115200); 

  WiFi.mode(WIFI_STA);

  if (esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }
  esp_now_register_send_cb(OnDataSent);
  
  memcpy(peerInfo.peer_addr, broadcastAddress, 6);
  peerInfo.channel = 0;  
  peerInfo.encrypt = false;
  
  if (esp_now_add_peer(&peerInfo) != ESP_OK){
    Serial.println("Failed to add peer");
    return;
  }
  esp_now_register_recv_cb(OnDataRecv);
}
 
void loop() {
  getReadings();
 
  SentMsg.x = x;
  SentMsg.y = y;
  SentMsg.z = z;

  esp_err_t result = esp_now_send(broadcastAddress, (uint8_t *) &SentMsg, sizeof(SentMsg));
   
  if (result == ESP_OK) {
    Serial.println("Sent with success");
  }
  else {
    Serial.println("Error sending the data");
  }
  Display();
  delay(10000);
}
void getReadings(){
  x = 10;
  y = 22;
  z = 20;
}

void Display(){ 
  Serial.println("INCOMING READINGS");
  Serial.print("x: ");
  Serial.print(ReceivedReadings.x);
  Serial.print("y: ");
  Serial.print(ReceivedReadings.y);
  Serial.print("z: ");
  Serial.print(ReceivedReadings.z);
  Serial.println();
}