// Includes the Servo library 
// radar attacking robot
#include <Servo.h>. 
// Defines Tirg and Echo pins of the Ultrasonic Sensor 
const int trigPin = 11; const int echoPin = 12; 
// Variables for the duration and the distance long duration; 
int distance; 
int p=0; 
// gun state 
Servo myServo; 
// Creates a servo object for controlling the radars servo motor 
Servo angle; 
// Creates a servo object for controlling the gun direction servo motor 
Servo trig; 
// Creates a servo object for controlling the gun shoot servo motor 

void setup() { 
  pinMode(trigPin, OUTPUT); 
  // Sets the trigPin as an Output 
  pinMode(echoPin, INPUT); 
  // Sets the echoPin as an Input 
  Serial.begin(9600);
  myServo.attach(9); 
  angle.attach(5); 
  trig.attach(6); 
  trig.write(100); 
  angle.write(15); 
} 

void loop() { 
  // rotates the servo motor from 0 to 180 degrees 
  for(int i=0;i<=180;i++){ 
    myServo.write(i); 
    delay(20); 
    distance = calculateDistance();

   // Calls a function for calculating the distance measured by the Ultrasonic sensor for each degree 
    if(p==0 && distance > 0 && distance < 30){ 
      shoot(i); 
    } 

    Serial.print(i); 
   // Sends the current degree into the Serial Port 
    Serial.print(","); 
   // Sends addition character right next to the previous value needed later in the Processing IDE for indexing 
    Serial.print(distance); 
   // Sends the distance value into the Serial Port 
    Serial.print("."); 
   // Sends addition character right next to the previous value needed later in the Processing IDE for indexing 
   } 
   
   // Repeats the previous lines from 180 to 0 degrees 
   for(int i=180;i>0;i--){ 
      myServo.write(i); 
      delay(20); 
      distance = calculateDistance(); 
      if(p==0 && distance >0 && distance < 30) { 
        shoot(i); 
      } 

      Serial.print(i); 
      Serial.print(","); 
      Serial.print(distance); 
      Serial.print("."); 
    } 
      
  } 
  // Function for calculating the distance measured by the Ultrasonic sensor 
  int calculateDistance(){ 
    digitalWrite(trigPin, LOW); 
    delayMicroseconds(2); 
    // Sets the trigPin on HIGH state for 10 micro seconds 
    digitalWrite(trigPin, HIGH); 
    delayMicroseconds(10); 
    digitalWrite(trigPin, LOW); 
    duration = pulseIn(echoPin, HIGH); 
    // Reads the echoPin, returns the sound wave travel time in microseconds 
    distance= duration*0.034/2; 
    return distance; 
  } 
  
  int shoot(int a){ 
    for(int i=15 ;i<a; i++) { 
      angle.write(i); 
      delay(15); 
    } 
    p=1; 
    trig.write(70); 
    delay(500); 
    trig.write(100); 
  }