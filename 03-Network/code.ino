#include <WiFi.h>
#include <PubSubClient.h>
const char* ssid = "YOUR_WIFI_NAME";
const char* pass = "YOUR_WIFI_PASS";
const char* mqtt_server = "broker.hivemq.com";
WiFiClient espClient;
PubSubClient client(espClient);
float buffered[10]; int bufCount = 0;

void reconnect(){
  while(!client.connected()){
    if(client.connect("esp32-client")){
      for(int i=0;i<bufCount;i++){
        client.publish("iot/temp", String(buffered[i]).c_str());
      }
      bufCount = 0;
    } else delay(5000);
  }
}
void setup(){
  Serial.begin(115200);
  WiFi.begin(ssid, pass);
  client.setServer(mqtt_server, 1883);
}
void loop(){
  if(WiFi.status() != WL_CONNECTED) WiFi.reconnect();
  if(!client.connected()) reconnect();
  client.loop();
  float temp = 28.5;
  if(client.connected()) client.publish("iot/temp", String(temp).c_str());
  else if(bufCount < 10) buffered[bufCount++] = temp;
  delay(5000);
}
