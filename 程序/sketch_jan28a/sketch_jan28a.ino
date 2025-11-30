#include <SoftwareSerial.h>

SoftwareSerial mySerial(3,1);

void setup(){
  mySerial.begin(115200);
  Serial.begin(115200);
}

void loop(){
  Serial.print(mySerial.readString());
  delay(1000);

}
