#include <Servo.h>

#include <Wire.h>

#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27, 16, 2);
Servo motor;
const int trig =9 ;
const int echo = 8;
float d;
float t;


void setup() {
  motor.attach(7);
  pinMode(trig,OUTPUT);
  pinMode(echo,INPUT);
  lcd.init();
  delay(100);
  lcd.backlight();
  delay(100);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("welcome :)");
}

void loop() {
  delay(2000);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("radar :");
  delay(1000);

  for (int angle = 0; angle <= 180; angle += 10) {
    d=distance();
    motor.write(angle);
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(d);
    if(d<=10){
      motor.write(angle);
      lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("object detacted !!!");
    delay(5000);}
  }
  delay(1000);
  for (int angle = 180; angle >= 0; angle -= 10) {
    d=distance();
    motor.write(angle);
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(d);
    if(d<=10){
      motor.write(angle);
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("object detacted !!!");
      delay(5000);
    
  }
}}




float distance(){
  digitalWrite(trig,LOW);
  delayMicroseconds(2);
  digitalWrite(trig,HIGH);
  delayMicroseconds(10);
  digitalWrite(trig,LOW);
  t= pulseIn(echo,HIGH);
  d=(t*0.0343)/2;
  return d;



}
