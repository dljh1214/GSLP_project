#include <EEPROM.h>

struct LogEntry {
  float leftD, frontD, rightD;
  int dir;
};

void setup() {
  Serial.begin(9600);
  int num;
  EEPROM.get(0,num);
  Serial.println(num);
  int addr = sizeof(int);
  LogEntry entry;
  for(int i = 0; i<num; i++) {
    EEPROM.get(addr, entry);
    if (isnan(entry.frontD)) break; 
    Serial.print(entry.leftD);
    Serial.print(",");
    Serial.print(entry.frontD);
    Serial.print(",");
    Serial.print(entry.rightD);
    Serial.print(",");
    Serial.println(entry.dir); 
    addr += sizeof(entry);
  }
}

void loop() {}
