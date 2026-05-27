#include <LiquidCrystal.h> 
// LCD 
LiquidCrystal lcd(12, 11, 5, 4, 3, 2); 
// Ultrasonic Sensors 
const int trigPin1 = 9; 
const int echoPin1 = 10; 
const int trigPin2 = A2; 
const int echoPin2 = A3; 
// Outputs 
const int buzzer = 6; 
const int greenLED = 7; 
const int yellowLED = 8; 
const int redLED = 13; 
// Vehicle Movement 
const int vehiclePin = A1; 
// Servo 
Servo doorServo; 
// Thresholds 
int safeDistance = 30; 
int warningDistance = 15; 
// Timing 
unsigned long previousMillis = 0; 
const long interval = 300; 
// -------- DISTANCE FUNCTION -------- 
int getDistance(int trigPin, int echoPin) 
{ 
long total = 0; 
for (int i= 0; i < 5; i++) 
58 
{ 
digitalWrite(trigPin, LOW); 
delayMicroseconds(2); 
digitalWrite(trigPin, HIGH); 
delayMicroseconds(10); 
digitalWrite(trigPin, LOW); 
long duration = pulseIn(echoPin, HIGH, 30000); int 
distance = duration * 0.034 / 2; 
if (distance == 0 || distance > 400) 
distance = 400; 
total += distance; 
delay(5); 
} 
return total / 5; 
} 
// 
SAFE 
void safeMode() 
{ 
digitalWrite(greenLED, HIGH); 
digitalWrite(yellowLED, LOW); 
digitalWrite(redLED, LOW); 
noTone(buzzer); 
doorServo.write(0); 
lcd.setCursor(0, 1); 
lcd.print("SAFE MODE 
} 
// -------- WARNING -------- 
void warningMode() 
{ 
"); 
digitalWrite(greenLED, LOW); 
digitalWrite(yellowLED, HIGH); 
digitalWrite(redLED, LOW); 
tone(buzzer, 1000, 150); 
doorServo.write(0); 
lcd.setCursor(0, 1); 
59 
"); 
lcd.print("WARNING ZONE 
} 
// 
DANGER 
void dangerMode() 
{ 
digitalWrite(greenLED, LOW); 
digitalWrite(yellowLED, LOW); 
digitalWrite(redLED, HIGH); 
tone(buzzer, 2000); 
doorServo.write(90); 
lcd.setCursor(0, 1); 
lcd.print("DANGER STOP BUS "); 
} 
// -------- SENSOR ERROR -------- 
void errorMode() 
{ 
digitalWrite(greenLED, LOW); 
digitalWrite(yellowLED, LOW); 
digitalWrite(redLED, HIGH); 
tone(buzzer, 500); 
doorServo.write(0); 
lcd.setCursor(0, 1); 
lcd.print("SENSOR ERROR 
} 
// 
SETUP 
void setup() 
{ 
Serial.begin(9600); 
pinMode(trigPin1, OUTPUT); 
pinMode(echoPin1, INPUT); 
pinMode(trigPin2, OUTPUT); 
pinMode(echoPin2, INPUT); 
pinMode(vehiclePin, INPUT); 
pinMode(buzzer, 
OUTPUT); 
pinMode(greenLED, OUTPUT); 
"); 
60 
pinMode(yellowLED, OUTPUT); 
pinMode(redLED, OUTPUT); 
doorServo.attach(A0); 
doorServo.write(0); 
lcd.begin(16, 2); 
lcd.setCursor(0, 0); 
lcd.print("SMART BUS 
SYSTEM"); 
lcd.setCursor(0, 1); 
lcd.print("INITIALIZING..."); 
delay(2000); 
lcd.clear(); 
} 
// 
LOOP 
void loop() 
{ 
unsigned long currentMillis = millis(); 
if (currentMillis - previousMillis >= interval) 
{ 
previousMillis = currentMillis; 
int d1 = getDistance(trigPin1, echoPin1); int 
d2 = getDistance(trigPin2, echoPin2); 
int vehicleState = digitalRead(vehiclePin); int 
minDistance = min(d1, d2); 
// SERIAL OUTPUT (for IoT / App) 
Serial.print("D1:"); 
Serial.print(d1); Serial.print(" 
D2:"); Serial.print(d2); 
Serial.print(" MIN:"); 
Serial.print(minDistance); 
Serial.print(" VEH:"); 
Serial.println(vehicleState); 
// LCD DISPLAY 
lcd.setCursor(0, 0); 
lcd.print("D:"); 
lcd.print(minDistance); 
lcd.print(" V:"); 
61 
lcd.print(vehicleState); 
lcd.print(" "); 
// 
// Sensor failure 
LOGIC 
if (minDistance >= 400) 
{ 
errorMode(); return; 
} 
// If bus stopped 
if (vehicleState == LOW) 
{ 
safeMode(); return; 
} 
// Bus moving logic 
if (minDistance > safeDistance) 
{ 
safeMode(); 
} 
else if (minDistance <= safeDistance && minDistance > warningDistance) 
{ 
warningMode(); 
} 
else 
{ 
dangerMode(); 
} 
} 
}