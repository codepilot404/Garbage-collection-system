// Arduino Uno 程序 - 发送 Sharp GP2Y0A21 测距传感器数据
#include <Wire.h>

// 定义Sharp GP2Y0A21传感器的模拟引脚
const int distancePin = A0;  // 连接传感器的输出引脚

void setup() {
  Serial.begin(115200); // 初始化串口通信，设置波特率为115200
}

void loop() {
  // 读取传感器的模拟值
  int sensorValue = analogRead(distancePin);
  
  // 将模拟值转换为距离（单位：厘米）
  // 注意：这里的转换公式可能需要根据实际情况进行调整
  float distance = (sensorValue * 5.0) / 1024.0;

  // 通过串口发送距离值
  Serial.println(distance);
  
  // 等待3秒
  delay(3000);
}

