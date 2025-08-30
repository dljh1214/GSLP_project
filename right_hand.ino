#include <EEPROM.h>

#include <Servo.h>

#include <SR04.h>

int addr = sizeof(int);
int num = 0;
struct LogEntry {
  float leftD, frontD, rightD;
  int dir; // 'R'6, 'F'8, 'L'4, 'U'2
};
#define motor1pin1 2
#define motor1pin2 3
#define motor2pin1 4
#define motor2pin2 5
#define trigpin 10
#define echopin 11
const int ENA  = A0;
const int ENB = A1;
#define Serv 9
Servo myservo;
float distance;
float duration;
float get_d() {
  digitalWrite(trigpin, LOW);  
	delayMicroseconds(2);  
	digitalWrite(trigpin, HIGH);  
	delayMicroseconds(10);  
	digitalWrite(trigpin, LOW);  
  duration = pulseIn(echopin, HIGH);  
  distance = (duration*.0343)/2;
  return distance;
}
void move() {

  digitalWrite(motor1pin1,HIGH);
  digitalWrite(motor1pin2,LOW);

  digitalWrite(motor2pin1,HIGH);
  digitalWrite(motor2pin2,LOW);
  delay(400);
  digitalWrite(motor2pin1,LOW);
  digitalWrite(motor2pin2,LOW);
  delay(37);
  stop();
  
}
void right() {
  digitalWrite(motor1pin1,LOW);
  digitalWrite(motor1pin2,LOW);
  digitalWrite(motor2pin1,HIGH);
  digitalWrite(motor2pin2,LOW);
  delay(495);
  stop();
}
void right_spot() {
  digitalWrite(motor1pin1,LOW);
  digitalWrite(motor1pin2,HIGH);
  digitalWrite(motor2pin1,HIGH);
  digitalWrite(motor2pin2,LOW);
  delay(300);
  stop();
}
void left() {
  digitalWrite(motor1pin1,HIGH);
  digitalWrite(motor1pin2,LOW);
  digitalWrite(motor2pin1,LOW);
  digitalWrite(motor2pin2,LOW);
  delay(500);
  stop();
}
void left_spot() {
  digitalWrite(motor1pin1,HIGH);
  digitalWrite(motor1pin2,LOW);
  digitalWrite(motor2pin1,LOW);
  digitalWrite(motor2pin2,HIGH);
  delay(300);
  stop();
}
void back() {
  digitalWrite(motor1pin1,LOW);
  digitalWrite(motor1pin2,HIGH);
  digitalWrite(motor2pin1,LOW);
  digitalWrite(motor2pin2,HIGH);
}
void stop() {
  digitalWrite(motor1pin1,LOW);
  digitalWrite(motor1pin2,LOW);

  digitalWrite(motor2pin1,LOW);
  digitalWrite(motor2pin2,LOW);
}
void move_servo(int start, int end) {
  if(start<end) {
    for (int pos = start; pos <= end; pos += 5) {
      myservo.write(pos);
      delay(30);
    }
  }
  else{
    for (int pos = start; pos >= end; pos -= 5) {
      myservo.write(pos);
      delay(30);
    }
  }
  delay(1000);
}
void save_log(float l, float f, float r, int d) {
  LogEntry entry = { l, f, r, d };
  if (addr + sizeof(entry) < EEPROM.length()) {
    EEPROM.put(addr, entry);
    addr += sizeof(entry);
  }
}
float* detect() {
  int val[4] = {90,180,90,0};
  static float d[3];
  for(int i = 0; i<3; i++) {
    move_servo(val[i],val[i+1]);
    d[i] = get_d();
    delay(10);
  }
  move_servo(0,90);
  return d;
}
void setup() {
  delay(10000);
  pinMode(motor1pin1, OUTPUT);
  pinMode(motor1pin2, OUTPUT);
  pinMode(motor2pin1, OUTPUT);
  pinMode(motor2pin2, OUTPUT);
  pinMode(ENA, OUTPUT); 
  pinMode(ENB, OUTPUT);
  pinMode(trigpin, OUTPUT);  
	pinMode(echopin, INPUT);  
  myservo.attach(Serv);
	Serial.begin(9600);  
  myservo.write(90);
  analogWrite(ENA, 255);
  analogWrite(ENB, 255);

} 
void loop() {
  
  float* D = detect();
  float frontD = D[1];
  float leftD = D[0];
  float rightD = D[2];
  Serial.print(D[0]);
  Serial.print("/");
  Serial.print(D[1]);
  Serial.print("/");
  Serial.print(D[2]);
  Serial.print("\n");
  delay(1000);
  int x;
  if (rightD > 20) {
    if(frontD >7) {
      right();
    }
    else{
      back();
      delay(200);
      stop();
      delay(500);
      right();
    }
    delay(1000);
    move();
    x = 6;
    Serial.println("right");
  } 
  else if (frontD > 15) {
    move();
    x = 8;
    Serial.println("front");
  } 
  else if (leftD > 20) {
    if(frontD>7) {
      left();
    }
    else {
      back();
      delay(200);
      stop();
      delay(500);
      left();
    }
    delay(1000);
    move();
    x = 4;
    Serial.println("left");
  } 
  else {
    left_spot();
    delay(500);
    left_spot();
    delay(500);
    x = 2;
    Serial.println("U-turn");
  }
  save_log(leftD, frontD, rightD, x);
  
  delay(200);
  num+=1;
  EEPROM.put(0, num);
  
}
