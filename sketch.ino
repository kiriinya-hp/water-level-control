#include <Wire.h>
#include <LiquidCrystal_I2C.h>


#define PIN_ECHO 25
#define PIN_TRIG 26
#define LOWLED 18
#define MIDLED 19
#define HIGHLED 23
#define MOTOR 27

const float TANK_MAX_DISTANCE_CM = 400.0; 

const float TANK_MIN_DISTANCE_CM = 5.0; 


unsigned int level_percentage = 0; 
LiquidCrystal_I2C lcd(0x27, 16, 2);


float mapFloat(float x, float in_min, float in_max, float out_min, float out_max) {
  return (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
}

void setup() {
  
  pinMode(LOWLED, OUTPUT);
  pinMode(MIDLED, OUTPUT);
  pinMode(HIGHLED, OUTPUT);
  pinMode(MOTOR, OUTPUT);

  
  digitalWrite(LOWLED, LOW);
  digitalWrite(MIDLED, LOW);
  digitalWrite(HIGHLED, LOW);
  digitalWrite(MOTOR, LOW);

  Serial.begin(115200);
  pinMode(PIN_TRIG, OUTPUT);
  pinMode(PIN_ECHO, INPUT);
  
 
  lcd.init();
  lcd.backlight();
  lcd.print("Level Monitor");
  lcd.setCursor(0, 1);
  lcd.print("Calibrating...");
  delay(1500);
  lcd.clear();
}

void loop() {
  
  digitalWrite(PIN_TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(PIN_TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(PIN_TRIG, LOW);
  
  
  long duration = pulseIn(PIN_ECHO, HIGH, 30000); 
  
  
  float distance = (duration * 0.0343) / 2;

 
  if (duration == 0) {
    
    level_percentage = 0; 
    distance = TANK_MAX_DISTANCE_CM; 
  } else {
    
    float level_float = mapFloat(distance, TANK_MAX_DISTANCE_CM, TANK_MIN_DISTANCE_CM, 0.0, 100.0);
    
    
    level_percentage = constrain(round(level_float), 0, 100);
  }

 
  
  digitalWrite(LOWLED, HIGH);
  digitalWrite(MIDLED, HIGH);
  digitalWrite(HIGHLED, HIGH);
  digitalWrite(MOTOR, HIGH);

  if (level_percentage < 25) {
    
    digitalWrite(LOWLED,LOW);
    digitalWrite(MOTOR, HIGH); 
  } else if (level_percentage >= 25 && level_percentage < 95) {
    
    digitalWrite(MIDLED,LOW);
    digitalWrite(MOTOR, HIGH); 
  } else { 
    -
    digitalWrite(HIGHLED, LOW);
    
    digitalWrite(MOTOR, LOW); 
  }
  Serial.print("Distance: ");
  Serial.print(distance, 1);
  Serial.print(" cm | Level: ");
  Serial.print(level_percentage);
  Serial.println(" %");

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Water Level: ");
  lcd.print(level_percentage);
  lcd.print("%");

  lcd.setCursor(0, 1);
  lcd.print("Dist: ");
  lcd.print(distance, 1);
  lcd.print(" cm");

  delay(500);
}