#include <LiquidCrystal_I2C.h>
#include <Wire.h>

#define pinLed 27
#define sdaPin 13
#define sclPin 14
#define luxDetector 34
#define buzzer 22

LiquidCrystal_I2C lcd(0x3F, 16, 2);

void setup()
{
  pinMode(pinLed, OUTPUT);
  pinMode(luxDetector, INPUT);
  pinMode(buzzer, OUTPUT);
  Wire.begin(sdaPin, sclPin);
  Serial.begin(115200);
  lcd.init();
  lcd.backlight();
}

void loop()
{
  int a = analogRead(luxDetector);
  Serial.println(a);
  int luzLed = map(a, 0, 3200, 0, 255);
  analogWrite(pinLed, luzLed);
  int percentage = map(a, 3200, 0, 0, 100);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Lux: " + String(percentage) + "%");
  if(percentage == 100)
  {
    digitalWrite(buzzer, HIGH);
  }
  else
  {
    digitalWrite(buzzer, LOW);
  }
  delay(500);
}
