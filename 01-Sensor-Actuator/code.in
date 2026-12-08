#include <DHT.h>
#define DHTPIN 2
#define DHTTYPE DHT22
#define LEDPIN 13
DHT dht(DHTPIN, DHTTYPE);
void setup(){
  Serial.begin(9600);
  dht.begin();
  pinMode(LEDPIN, OUTPUT);
}
void loop(){
  float temp = dht.readTemperature();
  Serial.println(temp);
  if(temp > 30) digitalWrite(LEDPIN, HIGH);
  else digitalWrite(LEDPIN, LOW);
  delay(2000);
}
