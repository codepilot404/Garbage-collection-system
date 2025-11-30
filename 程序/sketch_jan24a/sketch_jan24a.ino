// 定义Sharp GP2Y0A21传感器的模拟引脚
const int distancePin = A0;  // 连接传感器的输出引脚

void setup() {
  // 初始化串口通信，设置波特率为9600
  Serial.begin(9600);
  
  // 等待串口通信准备就绪
  while (!Serial) {
    ; // 等待串口连接
  }
}

void loop() {
  // 读取传感器的模拟值
  int sensorValue = analogRead(distancePin);
  
  // 将模拟值转换为距离（单位：厘米）
  // 注意：这里的转换公式可能需要根据实际情况进行调整
  float distance = (sensorValue * 5.0) / 1024.0;

  // 打印距离值到串口监视器
  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  // 等待3秒
  delay(3000);
}

