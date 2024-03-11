#include <WiFi.h>
#include <WebServer.h>
#include <WebSocketsServer.h>

const char* ssid = "iPhone";
const char* password = "Merna101!!";
char x = 't';  

WebServer server;
WebSocketsServer webSocket = WebSocketsServer(81);


void setup() {

  WiFi.begin(ssid,password);
  Serial.begin(115200);
  while(WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    delay(500);
  }
  Serial.println();
  Serial.print("IP Address (AP): "); Serial.println(WiFi.localIP());
  server.begin();
  webSocket.begin();
  
  webSocket.onEvent(webSocketEvent);
}


void webSocketEvent(uint8_t num, WStype_t type, uint8_t *payload, size_t length)
{
  if(type == WStype_TEXT)
  {
    if(data.type == "heartbeat")
    {
      Serial.println("client is still alive");
    }
    Serial.printf("payload [%u]: %s\n", num, payload);
  }
}

void loop() {
  webSocket.loop();
  server.handleClient();  
  webSocket.broadcastTXT(&x, 1); 
  
}
