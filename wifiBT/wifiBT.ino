
#include <BluetoothSerial.h>
#include <WiFi.h>
#include <WebServer.h>
const char* nom="WIFIbt";
const char* password="1234567890";
WebServer server(44);
BluetoothSerial bt;
int led =2;
void ledOn(){
  digitalWrite(led,! digitalRead(led));
  server.send(200,"text/plain","OK");
}
void setup() {
 Serial.begin(115200);
 pinMode(led,OUTPUT);
 digitalWrite(led,LOW);
 WiFi.mode(WIFI_AP);
 WiFi.softAP(nom,password);
 server.on("/ledOn",ledOn);
 server.begin();

}

void loop() {
server.handleClient();

}
