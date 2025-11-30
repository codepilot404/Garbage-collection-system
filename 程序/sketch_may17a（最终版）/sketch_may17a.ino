#include <U8g2lib.h>  // 包含 U8g2 库
#include <Wire.h>     // 包含 Wire 库（I2C 通信需要）
#include <Adafruit_NeoPixel.h>
#include <WiFi.h>
#include "WiFiClient.h"
#include "Adafruit_MQTT.h"
#include "Adafruit_MQTT_Client.h"
#ifdef __AVR__
#include <avr/power.h> 

#endif
#define WLAN_SSID "stemstar-guest"  //wifi名称
#define WLAN_PASS "stemstarguest"  //wifi密码
#define MQTT_SERVER     "iot.dfrobot.com.cn" //服务器地址，这里使用的是公网所以下面的用户和密码可以随便
#define MQTT_SERVERPORT 1883
#define MQTT_USERNAME    "kmgYuD-NR"//用户名称和密码，用的公网可以不填可随机
#define MQTT_KEY         "zigYuDaHgz"
#define PIN 00 

#define NUMPIXELS 16 
Adafruit_NeoPixel pixels(NUMPIXELS, PIN, NEO_GRB + NEO_KHZ800);

#define DELAYVAL 500 
 
WiFiClient client;
Adafruit_MQTT_Client mqtt(&client, MQTT_SERVER, MQTT_SERVERPORT, MQTT_USERNAME, MQTT_KEY);
Adafruit_MQTT_Publish pub = Adafruit_MQTT_Publish(&mqtt, "H7ZYXDaHR"); // 修改为你的主题

// 初始化U8g2对象，使用GPIO22(SCL)和GPIO23(SDA)
U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, /* reset=*/ U8X8_PIN_NONE, /* clock=*/ 22, /* data=*/ 23);

volatile float floorABCD;
volatile float binABCD;
volatile float distanceA;
volatile float distanceB;
volatile float distanceC;
volatile float distanceD;
volatile float valueA;
volatile float valueB;
volatile float valueC;
volatile float valueD;
const int AE = 300;
const int AB = 300;
const int AC = 400;
const int AD = 400;
const int CE = 500;
const int CD = 300;
const int BD = 400;
const int BC = 350;
const int DE = 400;
const int BE = 400;

float checkdistance_33_32() {
  digitalWrite(33, LOW);
  delayMicroseconds(2);
  digitalWrite(33, HIGH);
  delayMicroseconds(10);
  digitalWrite(33, LOW);
  float distance = pulseIn(32, HIGH) / 58.00;
  delay(10);
  return distance;
}

float checkdistance_13_15() {
  digitalWrite(13, LOW);
  delayMicroseconds(2);
  digitalWrite(13, HIGH);
  delayMicroseconds(10);
  digitalWrite(13, LOW);
  float distance = pulseIn(15, HIGH) / 58.00;
  delay(10);
  return distance;
}

float checkdistance_27_14() {
  digitalWrite(27, LOW);
  delayMicroseconds(2);
  digitalWrite(27, HIGH);
  delayMicroseconds(10);
  digitalWrite(27, LOW);
  float distance = pulseIn(14, HIGH) / 58.00;
  delay(10);
  return distance;
}

float checkdistance_25_36() {
  digitalWrite(25, LOW);
  delayMicroseconds(2);
  digitalWrite(25, HIGH);
  delayMicroseconds(10);
  digitalWrite(25, LOW);
  float distance = pulseIn(36, HIGH) / 58.00;
  delay(10);
  return distance;
}

int getDistance(char from, char to) {
  if (from == 'E') {
    if (to == 'A') return AE;
    if (to == 'B') return BE;
    if (to == 'C') return CE;
    if (to == 'D') return DE;
  }
  if (from == 'A') {
    if (to == 'B') return AB;
    if (to == 'C') return AC;
    if (to == 'D') return AD;
    if (to == 'E') return AE;
  }
  if (from == 'B') {
    if (to == 'A') return AB;
    if (to == 'C') return BC;
    if (to == 'D') return BD;
    if (to == 'E') return BE;
  }
  if (from == 'C') {
    if (to == 'A') return AC;
    if (to == 'B') return BC;
    if (to == 'D') return CD;
    if (to == 'E') return CE;
  }
  if (from == 'D') {
    if (to == 'A') return AD;
    if (to == 'B') return BD;
    if (to == 'C') return CD;
    if (to == 'E') return DE;
  }
  return 0; // 如果两点之间没有直接连接，返回0
}

void permute(String points, int left, int right, String &bestRoute, int &minDistance) {
  if (left == right) {
    // 计算当前排列的总距离
    int distance = 0;
    char current = 'E'; // 从E点出发
    for (int i = 0; i < points.length(); i++) {
      char next = points[i];
      distance += getDistance(current, next);
      current = next;
    }
    distance += getDistance(current, 'E'); // 回到E点

    // 如果当前距离更短，更新最佳路线和最小距离
    if (distance < minDistance) {
      minDistance = distance;
      bestRoute = "E->";
      for (int i = 0; i < points.length(); i++) {
        bestRoute += points[i];
        bestRoute += "->";
      }
      bestRoute += "E";
    }
  } else {
    for (int i = left; i <= right; i++) {
      // 交换字符
      char temp = points[left];
      points.setCharAt(left, points[i]);
      points.setCharAt(i, temp);

      // 递归生成排列
      permute(points, left + 1, right, bestRoute, minDistance);

      // 恢复字符顺序
      temp = points[left];
      points.setCharAt(left, points[i]);
      points.setCharAt(i, temp);
    }
  }
}

void setup(){
  Wire.begin(23, 22); // SDA, SCL
  // 初始化OLED
  u8g2.begin();
  // 设置字体（使用默认字体）
  u8g2.setFont(u8g2_font_helvB10_tf); // 使用Helvetica Bold 10pt字体
  pixels.begin();
  floorABCD = 20.0;
  binABCD = 10.0;
  distanceA = 0.0;
  distanceB = 0.0;
  distanceC = 0.0;
  distanceD = 0.0;
  valueA = 0.0;
  valueB = 0.0;
  valueC = 0.0;
  valueD = 0.0;
  pinMode(33, OUTPUT);
  pinMode(32, INPUT);
  pinMode(13, OUTPUT);
  pinMode(15, INPUT);
  pinMode(27, OUTPUT);
  pinMode(14, INPUT);
  pinMode(25, OUTPUT);
  pinMode(36, INPUT);
  pinMode(05, INPUT);
  Serial.begin(9600);
  WiFi.begin(WLAN_SSID, WLAN_PASS);
  delay(2000);
  Serial.print("Connecting to ");
  Serial.println(WLAN_SSID);
  while(WiFi.status() != WL_CONNECTED)
  {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.println("WiFi connected");
  Serial.println("IP address: ");
  Serial.println(WiFi.localIP());
}

void MQTT_connect()//连接mqtt服务器，5s连接一次
{
  int8_t ret;
  if(mqtt.connected())
  {
    return;
  }
  Serial.print("Connecting to MQTT... ");
  uint8_t retries = 5;//尝试5次
  while((ret = mqtt.connect()) != 0)
  {
    Serial.println(mqtt.connectErrorString(ret));
    Serial.println("Retying MQTT connection in 5 seconds...");
    mqtt.disconnect();
    delay(5000);
    retries--;
    if(retries == 0)//如果五次都没连接上进入死循环
    {
      while(1);
    }
    Serial.println("MQTT Connected!");
  }
}
void loop() {
  pixels.clear();
  // 发送一个10微秒的高电平脉冲到Trig引脚
  distanceA = checkdistance_33_32();
  distanceB = checkdistance_13_15();
  distanceC = checkdistance_27_14();
  distanceD = checkdistance_25_36();
  if (distanceA >= floorABCD) {
    valueA = 0.0;

  } else if (distanceA <= binABCD) {
    valueA = 100.0;
  } else {
    valueA = ((floorABCD - distanceA) / (floorABCD - binABCD)) * 100.0;

  }
  if (distanceB >= floorABCD) {
    valueB = 0.0;

  } else if (distanceB <= binABCD) {
    valueB = 100.0;
  } else {
    valueB = ((floorABCD - distanceB) / (floorABCD - binABCD)) * 100.0;

  }
  if (distanceC >= floorABCD) {
    valueC = 0.0;

  } else if (distanceC <= binABCD) {
    valueC = 100.0;
  } else {
    valueC = ((floorABCD - distanceC) / (floorABCD - binABCD)) * 100.0;

  }
  if (distanceD >= floorABCD) {
    valueD = 0.0;

  } else if (distanceD <= binABCD) {
    valueD = 100.0;
  } else {
    valueD = ((floorABCD - distanceD) / (floorABCD - binABCD)) * 100.0;

  }
  // Serial.print("valued:");
  // Serial.println(valueD);
  if(valueA<35.0){
    pixels.setPixelColor(0, pixels.Color(0, 150, 0));
    pixels.setPixelColor(1, pixels.Color(0, 0, 0));
    pixels.setPixelColor(2, pixels.Color(0, 0, 0));
    pixels.setPixelColor(3, pixels.Color(0, 0, 0));
    pixels.show();
  }
  else if(valueA<70.0){
    pixels.setPixelColor(0, pixels.Color(0, 0, 150));
    pixels.setPixelColor(1, pixels.Color(0, 0, 150));
    pixels.setPixelColor(2, pixels.Color(0, 0, 0));
    pixels.setPixelColor(3, pixels.Color(0, 0, 0));
    pixels.show();
  }
  else if(valueA<100.0){
    pixels.setPixelColor(0, pixels.Color(150, 150, 0));
    pixels.setPixelColor(1, pixels.Color(150, 150, 0));
    pixels.setPixelColor(2, pixels.Color(150, 150, 0));
    pixels.setPixelColor(3, pixels.Color(0, 0, 0));
    pixels.show();
  }
  else{
    pixels.setPixelColor(0, pixels.Color(150, 0, 0));
    pixels.setPixelColor(1, pixels.Color(150, 0, 0));
    pixels.setPixelColor(2, pixels.Color(150, 0, 0));
    pixels.setPixelColor(3, pixels.Color(150, 0, 0));
    pixels.show();
  }
  if(valueB<35.0){
    pixels.setPixelColor(4, pixels.Color(0, 150, 0));
    pixels.setPixelColor(5, pixels.Color(0, 0, 0));
    pixels.setPixelColor(6, pixels.Color(0, 0, 0));
    pixels.setPixelColor(7, pixels.Color(0, 0, 0));
    pixels.show();
  }
  else if(valueB<70.0){
    pixels.setPixelColor(4, pixels.Color(0, 0, 150));
    pixels.setPixelColor(5, pixels.Color(0, 0, 150));
    pixels.setPixelColor(6, pixels.Color(0, 0, 0));
    pixels.setPixelColor(7, pixels.Color(0, 0, 0));
    pixels.show();
  }
  else if(valueB<100.0){
    pixels.setPixelColor(4, pixels.Color(150, 150, 0));
    pixels.setPixelColor(5, pixels.Color(150, 150, 0));
    pixels.setPixelColor(6, pixels.Color(150, 150, 0));
    pixels.setPixelColor(7, pixels.Color(0, 0, 0));
    pixels.show();
  }
  else{
    pixels.setPixelColor(4, pixels.Color(150, 0, 0));
    pixels.setPixelColor(5, pixels.Color(150, 0, 0));
    pixels.setPixelColor(6, pixels.Color(150, 0, 0));
    pixels.setPixelColor(7, pixels.Color(150, 0, 0));
    pixels.show();
  }
  if(valueC<35.0){
    pixels.setPixelColor(8, pixels.Color(0, 150, 0));
    pixels.setPixelColor(9, pixels.Color(0, 0, 0));
    pixels.setPixelColor(10, pixels.Color(0, 0, 0));
    pixels.setPixelColor(11, pixels.Color(0, 0, 0));
    pixels.show();
  }
  else if(valueC<70.0){
    pixels.setPixelColor(8, pixels.Color(0, 0, 150));
    pixels.setPixelColor(9, pixels.Color(0, 0, 150));
    pixels.setPixelColor(10, pixels.Color(0, 0, 0));
    pixels.setPixelColor(11, pixels.Color(0, 0, 0));
    pixels.show();
  }
  else if(valueC<100.0){
    pixels.setPixelColor(8, pixels.Color(150, 150, 0));
    pixels.setPixelColor(9, pixels.Color(150, 150, 0));
    pixels.setPixelColor(10, pixels.Color(150, 150, 0));
    pixels.setPixelColor(11, pixels.Color(0, 0, 0));
    pixels.show();
  }
  else{
    pixels.setPixelColor(8, pixels.Color(150, 0, 0));
    pixels.setPixelColor(9, pixels.Color(150, 0, 0));
    pixels.setPixelColor(10, pixels.Color(150, 0, 0));
    pixels.setPixelColor(11, pixels.Color(150, 0, 0));
    pixels.show();
  }
  if(valueD<35.0){
    pixels.setPixelColor(12, pixels.Color(0, 150, 0));
    pixels.setPixelColor(13, pixels.Color(0, 0, 0));
    pixels.setPixelColor(14, pixels.Color(0, 0, 0));
    pixels.setPixelColor(15, pixels.Color(0, 0, 0));
    pixels.show();
  }
  else if(valueD<70.0){
    pixels.setPixelColor(12, pixels.Color(0, 0, 150));
    pixels.setPixelColor(13, pixels.Color(0, 0, 150));
    pixels.setPixelColor(14, pixels.Color(0, 0, 0));
    pixels.setPixelColor(15, pixels.Color(0, 0, 0));
    pixels.show();
  }
  else if(valueD<100.0){
    pixels.setPixelColor(12, pixels.Color(150, 150, 0));
    pixels.setPixelColor(13, pixels.Color(150, 150, 0));
    pixels.setPixelColor(14, pixels.Color(150, 150, 0));
    pixels.setPixelColor(15, pixels.Color(0, 0, 0));
    pixels.show();
  }
  else{
    pixels.setPixelColor(12, pixels.Color(150, 0, 0));
    pixels.setPixelColor(13, pixels.Color(150, 0, 0));
    pixels.setPixelColor(14, pixels.Color(150, 0, 0));
    pixels.setPixelColor(15, pixels.Color(150, 0, 0));
    pixels.show();
  }
  // 开始绘制
  u8g2.clearBuffer();
  
  // 第一行：居中显示"Full Value Rate"
  drawCenteredString(0, "Full Value Rate");
  
  // 第二行：显示A和B的值
  u8g2.setCursor(5, 30); // x=5, y=30
  u8g2.print("A:");
  u8g2.print(int(valueA));
  u8g2.print("%");
  
  u8g2.setCursor(70, 30); // x=70, y=30
  u8g2.print("C:");
  u8g2.print(int(valueC));
  u8g2.print("%");
  
  // 第三行：显示C和D的值
  u8g2.setCursor(5, 50); // x=5, y=50
  u8g2.print("B:");
  u8g2.print(int(valueB));
  u8g2.print("%");
  
  u8g2.setCursor(70, 50); // x=70, y=50
  u8g2.print("D:");
  u8g2.print(int(valueD));
  u8g2.print("%");
  
  // 发送到屏幕显示
  u8g2.sendBuffer();
  if(valueA == 100 || valueB == 100 || valueC == 100 || valueD ==100){
    String points="";
    if (valueA >= 70) points += 'A';
    if (valueB >= 70) points += 'B';
    if (valueC >= 70) points += 'C';
    if (valueD >= 70) points += 'D';
    // 如果没有点，直接返回E
    if (points.length() == 0) {
      Serial.println("没有有效的点，路线为：E -> E");
      Serial.println("总距离：0");
      delay(100);
      return;
    }

      // 初始化最佳路线和最小距离
    String bestRoute = "";
    int minDistance = INT_MAX;

    // 生成所有排列并计算最短路径
    permute(points, 0, points.length() - 1, bestRoute, minDistance);

    // 输出结果
    Serial.println("最短路线: " + bestRoute);
    Serial.println("总距离: " + String(minDistance));
    Serial.println("请按按钮继续检测。");
    u8g2.clearBuffer();
    u8g2.setFont(u8g2_font_helvB10_tf); 
    u8g2.setCursor(0, 20); 
    u8g2.print(String(bestRoute));
    u8g2.setCursor(0, 50); 
    u8g2.print("minDistance:"+String(minDistance));
    u8g2.sendBuffer();
    
      MQTT_connect();
  Serial.print(F("\nSending val "));
 if(!pub.publish(( "{\"bestRoute\":\"" + bestRoute + "\",\"minDistance\":" + String(minDistance) + "\"}").c_str()))//发布消息
  {
    Serial.println(F("Failed"));
  }else
  {
    Serial.println(F("OK"));
  }
  

  // 延迟一段时间再进行下一次测量
  delay(100);
    while(digitalRead(05) == 0){
      
    }
    for (int i = 0; i < 50; i++) {
    Serial.println();  // 发送 50 个空行
  }
  }
  // 延迟一段时间再进行下一次测量
  delay(100);


}
// 居中显示文本的函数
void drawCenteredString(int y, const char *text) {
  int textWidth = u8g2.getStrWidth(text); // 获取文本宽度
  int x = (128 - textWidth) / 2; // 计算居中位置
  u8g2.setCursor(x, y + 12); // y+12是因为字体基线问题
  u8g2.print(text);
}