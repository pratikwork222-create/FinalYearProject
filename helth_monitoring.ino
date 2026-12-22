#include<LiquidCrystal.h>
#include <dht11.h>
#define DHT11PIN 7

dht11 DHT11;
LiquidCrystal lcd(12 , 11 , 5 ,4 ,3 ,2);
int Gas = 9;
int redLed = 7;
int greenLed = 6;

void setup() {
Serial.begin(9600);
pinMode(Gas , INPUT);
  
}

void loop() {
    Serial.println();

  int chk = DHT11.read(DHT11PIN);

  Serial.print("Humidity (%): ");
  Serial.println((float)DHT11.humidity, 2);

  Serial.print("Temperature  (C): ");
  Serial.println((float)DHT11.temperature, 2);

  delay(2000);

  if(digitalRead(Gas) == HIGH){
    lcd.setCursor(0,0);
    lcd.print("heart bit detected");
    digitalWrite(7 , HIGH);
    digitalWrite(6, LOW);
    delay(1990);
    lcd.clear();
  }
else{
  lcd.setCursor(0,0);
  lcd.print("place fingure");
  digitalWrite(6, HIGH);
  digitalWrite(7 ,LOW);
  delay(2000);
  lcd.clear();
}
  lcd.setCursor(0,0);
  lcd.print((float)DHT11.temperature, 2);
delay(500);
lcd.clear();

}





