
#include <Adafruit_NeoPixel.h>
#ifdef __AVR__
 #include <avr/power.h> 
#endif

#define PIN 00 

#define NUMPIXELS 20 
Adafruit_NeoPixel pixels(NUMPIXELS, PIN, NEO_GRB + NEO_KHZ800);

#define DELAYVAL 500 

// 定义超声波传感器的引脚
const int trigPin = 33;  // Trig引脚连接到GPIO 33
const int echoPin = 32;  // Echo引脚连接到GPIO 32

void setup() {
  // 初始化串口通信
  Serial.begin(9600);
  pixels.begin(); 
  // 设置Trig引脚为输出，Echo引脚为输入
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
}

void loop() {
  pixels.clear();
  // 发送一个10微秒的高电平脉冲到Trig引脚
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  
  // 读取Echo引脚的高电平持续时间
  long duration = pulseIn(echoPin, HIGH);
  
  // 计算距离（单位：厘米）
  // 声速为340米/秒，即每微秒0.034厘米
  // 由于声音需要往返，所以距离为持续时间的一半
  float distance = duration * 0.034 / 2;
  
  // 通过串口输出距离
  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");
  if(distance>15){
    pixels.setPixelColor(4, pixels.Color(0, 150, 0));
    pixels.show();
  }
  else if(distance>13){
    pixels.setPixelColor(4, pixels.Color(0, 0, 150));
    pixels.show();
  }
  else if(distance>10){
    pixels.setPixelColor(4, pixels.Color(150, 150, 0));
    pixels.show();
  }
  else{
    pixels.setPixelColor(4, pixels.Color(150, 0, 0));
    pixels.show();
  }
  // 延迟一段时间再进行下一次测量
  delay(500);
}