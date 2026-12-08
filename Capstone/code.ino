// Task 04 - Capstone: Sensor + millis() + MQTT + Dashboard
#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>
#define DHTPIN 4
#define DHTTYPE DHT22
#define LEDPIN 2
DHT dht(DHTPIN, DHTTYPE);
WiFiClient espClient;
PubSubClient client(espClient);
unsigned long lastSensor = 0;
float buffered[10]; int bufCount = 0;

void reconnect(){
  while(!client.connected()){
    if(client.connect("esp32-capstone")){
      for(int i=0;i<bufCount;i++) client.publish("iot/capstone/temp", String(buffered[i]).c_str());
      bufCount = 0;
    } else delay(5000);
  }
}
void setup(){
  Serial.begin(115200);
  dht.begin(); pinMode(LEDPIN, OUTPUT);
  WiFi.begin("YOUR_WIFI_NAME", "YOUR_WIFI_PASS");
  client.setServer("broker.hivemq.com", 1883);
}
void loop(){
  if(WiFi.status() != WL_CONNECTED) WiFi.reconnect();
  if(!client.connected()) reconnect();
  client.loop();
  unsigned long now = millis();
  if(now - lastSensor >= 2000){
    lastSensor = now;
    float temp = dht.readTemperature();
    if(temp > 30) digitalWrite(LEDPIN, HIGH);
    else digitalWrite(LEDPIN, LOW);
    if(client.connected()) client.publish("iot/capstone/temp", String(temp).c_str());
    else if(bufCount < 10) buffered[bufCount++] = temp;
  }
}
