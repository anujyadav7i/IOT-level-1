// Task 02 - Timers, NO delay()
unsigned long lastSensor = 0, lastBlink = 0;
int ledState = LOW;

void setup(){
  Serial.begin(9600);
  pinMode(13, OUTPUT);
}

void loop(){
  unsigned long now = millis();
  // Kaam 1: Har 500ms me LED blink
  if(now - lastBlink >= 500){
    lastBlink = now;
    ledState = !ledState;
    digitalWrite(13, ledState);
  }
  // Kaam 2: Har 2000ms me Sensor reading
  if(now - lastSensor >= 2000){
    lastSensor = now;
    Serial.println("Sensor read - Temp: 28.5C");
  }
}
