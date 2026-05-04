// Includes the Servo library
#include <Servo.h> 

// Defines Trig and Echo pins from your original setup
const int trigPin = 10;
const int echoPin = 11;

// Defines Pins for the new alert components
const int buzzerPin = 2; // Red wire to Pin 2
const int ledPin = 3;    // LED Anode to Pin 3

// Variables for the duration and the distance
long duration;
int distance;
Servo myServo; 

void setup() {
  pinMode(trigPin, OUTPUT); 
  pinMode(echoPin, INPUT); 
  
  // Set new pins as Output
  pinMode(buzzerPin, OUTPUT);
  pinMode(ledPin, OUTPUT);   
  
  Serial.begin(9600);
  myServo.attach(12); // Servo remains on Pin 12
}

void loop() {
  // Rotates the servo motor from 15 to 165 degrees
  for(int i=15; i<=165; i++){  
    myServo.write(i);
    delay(30);
    distance = calculateDistance();
    
    // Alert logic: Beep and Light up if object is within 40cm
    if(distance > 0 && distance < 40) {
      digitalWrite(buzzerPin, HIGH);
      digitalWrite(ledPin, HIGH);
    } else {
      digitalWrite(buzzerPin, LOW);
      digitalWrite(ledPin, LOW);
    }
    
    // Sends data to Serial for Processing
    Serial.print(i); 
    Serial.print(","); 
    Serial.print(distance); 
    Serial.print("."); 
  }
  
  // Repeats the sweep from 165 back to 15 degrees
  for(int i=165; i>15; i--){  
    myServo.write(i);
    delay(30);
    distance = calculateDistance();

    if(distance > 0 && distance < 40) {
      digitalWrite(buzzerPin, HIGH);
      digitalWrite(ledPin, HIGH);
    } else {
      digitalWrite(buzzerPin, LOW);
      digitalWrite(ledPin, LOW);
    }

    Serial.print(i);
    Serial.print(",");
    Serial.print(distance);
    Serial.print(".");
  }
}

// Function for calculating the distance
int calculateDistance(){ 
  digitalWrite(trigPin, LOW); 
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH); 
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  duration = pulseIn(echoPin, HIGH); 
  distance = duration * 0.034 / 2;
  return distance;
}