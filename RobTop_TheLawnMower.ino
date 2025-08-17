#include <CNCShield.h>

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd1(0x27, 16, 2); 

//define motor for movement
#define input1 10
#define input2 11
#define input3 12
#define input4 13
#define pwm1 5
#define pwm2 6
//define motor for features
#define inputBlade 4
#define inputRoller 2
#define pwmFeature1 9
#define pwmFeature2 3

//define relay
#define relay 8

//define input voltage value
#define batteryValue A0


bool statusC = false;
bool statusR = false;


float input_voltage;


void setup() {
  //lcd
  lcd1.init();
  lcd1.backlight();
  
  //motor for movement
  pinMode(input1, OUTPUT);
  pinMode(input2, OUTPUT);
  pinMode(input3, OUTPUT);
  pinMode(input4, OUTPUT);
  pinMode(pwm1, INPUT);
  pinMode(pwm2, INPUT);

  //pinMode(led, OUTPUT);
  
  //motor for features
  pinMode(inputBlade, OUTPUT);
  pinMode(inputRoller, OUTPUT);
  pinMode(pwmFeature1, INPUT);
  pinMode(pwmFeature2, INPUT);
  
  //relay
  pinMode(relay, OUTPUT);

  // battery value
  pinMode(batteryValue, INPUT);
  Serial.begin(9600);
}

void loop() {
  
   float analog_value = analogRead(batteryValue);
   float input_voltage = analog_value * (5.0 / 1023.0);
   float battery;
   
   if (input_voltage < 1.8) {
     battery =0;
   } else if (input_voltage <= 1.88){
   	 battery =10;
   } else if (input_voltage <= 1.96 && input_voltage > 1.88){
   	 battery =20;
   } else if (input_voltage <= 2.04 && input_voltage > 1.96){
   	 battery =30;
   } else if (input_voltage <= 2.12 && input_voltage > 2.04){
   	 battery =40;
   } else if (input_voltage <= 2.20 && input_voltage > 2.12){
   	 battery =50;
   } else if (input_voltage <= 2.28 && input_voltage > 2.20){
   	 battery =60;
   } else if (input_voltage <= 2.36 && input_voltage > 2.28){
   	 battery =70;
   } else if (input_voltage <= 2.44 && input_voltage > 2.36){
   	 battery =80;
   } else if (input_voltage <= 2.48 && input_voltage > 2.44){
   	 battery =90;
   } else {
   	 battery =100;
   }
    lcd1.setCursor(0, 1);
    lcd1.print("Battery = ");
    lcd1.print(battery);
    lcd1.print("%");
    delay(300);

  
  
  if (battery < 90) {
  	lcd1.setCursor(0,0);
  	lcd1.print("Charging battery");
  	delay(1000);
  	lcd1.clear();
  	delay(20);
  	digitalWrite(relay, HIGH); //relay akan menyambungkan arus solar panel kepada charging module
  } else {
  	digitalWrite(relay, LOW);
  }
  
 if (Serial.available() > 0) {
      String input = "";
  while (Serial.available() > 0) {
    int instruksi = Serial.read();
      Serial.println(instruksi);
    
    // Movement Robot
    if (instruksi == '1') {
    // instruksi arah mundur
      analogWrite(pwm1, 255);	
      analogWrite(pwm2, 255);
      digitalWrite(input1, LOW); 
      digitalWrite(input2, HIGH);
      digitalWrite(input3, LOW);
      digitalWrite(input4, HIGH);
    } else if (instruksi == '2') {
      // instruksi arah kanan
      analogWrite(pwm1, 255);
      analogWrite(pwm2, 255);
      digitalWrite(input1, LOW);
      digitalWrite(input2, LOW);
      digitalWrite(input3, HIGH);
      digitalWrite(input4, LOW);
    } else if (instruksi == '3') {
      // instruksi arah maju
      analogWrite(pwm1, 255);
      analogWrite(pwm2, 255);
      digitalWrite(input1, HIGH);
      digitalWrite(input2, LOW);
      digitalWrite(input3, HIGH);
      digitalWrite(input4, LOW);
    } else if (instruksi == '4') {
      // instruksi arah kiri
      analogWrite(pwm1, 255);
      analogWrite(pwm2, 255);
      digitalWrite(input1, HIGH);
      digitalWrite(input2, LOW);
      digitalWrite(input3, LOW);
      digitalWrite(input4, LOW);
     } else if (instruksi == '5') {
      if (statusC == false) {
        statusC = true;
      } else {
        statusC = false;
      }
      if (statusC == true) {
        analogWrite(pwmFeature1, 100);
        digitalWrite(inputBlade, HIGH);
      } else {
        digitalWrite(inputBlade, LOW);
      }
     
      } else if (instruksi == '6') {
      if (statusR == false) {
        statusR = true;
      } else {
        statusR = false;
      }
      if (statusR == true) {
        analogWrite(pwmFeature2, 100);
        digitalWrite(inputRoller, HIGH);
      } else {
        digitalWrite(inputRoller, LOW);
      }
    
      } else {
      analogWrite(pwm1, 100);
      analogWrite(pwm2, 100); 
      digitalWrite(input1, LOW);
      digitalWrite(input2, LOW);
      digitalWrite(input3, LOW);
      digitalWrite(input4, LOW);
      }
    }
  }  
}
    
    
    
    
    
    
    
    
    