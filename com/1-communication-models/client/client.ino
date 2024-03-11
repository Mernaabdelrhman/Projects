
#include <WiFi.h>
#include <WebServer.h>
#include <WebSocketsClient.h>

const char* ssid = "iPhone";
const char* password = "Merna101!!";

WebSocketsClient webSocket;

void setup() {

  WiFi.begin(ssid, password);
  Serial.begin(115200);
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    delay(500);
  }
  Serial.println();
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

  webSocket.begin("172.20.10.12", 81, "/");

  webSocket.onEvent(webSocketEvent);

  webSocket.setReconnectInterval(5000);
}

void webSocketEvent(WStype_t type, uint8_t* payload, size_t length) {
  if (type == WStype_TEXT) {

    String receivedData = "";
    for (size_t i = 0; i < length; i++) {
      receivedData += (char)payload[i];
    }
    
    Serial.print("Data received: ");
    Serial.println(receivedData);

    webSocket.sendTXT("{\"status\":\"OK\"}");
  }
}


void loop() {
  webSocket.loop();
}