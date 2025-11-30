#include <WiFi.h>
#include <ESPAsyncWebServer.h>
#include <Adafruit_NeoPixel.h>

#define PIN 00 
#define NUMPIXELS 20 
Adafruit_NeoPixel pixels(NUMPIXELS, PIN, NEO_GRB + NEO_KHZ800);

#define DELAYVAL 500 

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
const char* ssid = "ESP32_AP";  // AP的SSID
const char* password = "12345678";  // AP的密码

// 固定IP配置
IPAddress apIP(192, 168, 4, 1);  // 设置AP的固定IP地址
IPAddress netMsk(255, 255, 255, 0);  // 设置子网掩码

AsyncWebServer server(80);

const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE HTML><html>
<head>
  <meta charset="UTF-8">
  <title>ESP32 Web Server</title>
  <script>
    function refreshDistance() {
      var xhr = new XMLHttpRequest();
      xhr.onreadystatechange = function() {
        if (this.readyState == 4 && this.status == 200) {
           document.getElementById('distanceData').innerHTML = this.responseText;
        }
     };
      xhr.open("GET", "/distance", true);
      xhr.send();
    }
    setInterval(refreshDistance, 1000); // 每1秒刷新一次
  </script>
</head>
<body>
  <h1>传感器数据</h1>
  <p>访问 <a href="/dht">/dht</a> 查看传感器数据</p>
  <p>访问 <a href="/distance">/distance</a> 查看距离数据</p>
  <div id="distanceData">Loading distance data...</div>
</body>
</html>
)rawliteral";

String Merge_Data(void) {
    int Humidity = 50; // 示例数据
    int Temperature = 26; // 示例数据
    String dataBuffer = "<p><h1>传感器数据</h1>";
    dataBuffer += "<b>温度: </b>";
    dataBuffer += String(Temperature);
    dataBuffer += "<br/>";
    dataBuffer += "<b>湿度: </b>";
    dataBuffer += String(Humidity);
    dataBuffer += "</p>";
    return dataBuffer;
}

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
        int distance = 0;
        char current = 'E';
        for (int i = 0; i < points.length(); i++) {
            char next = points[i];
            distance += getDistance(current, next);
            current = next;
        }
        distance += getDistance(current, 'E');

        if (distance < minDistance) {
            minDistance = distance;
            bestRoute = "E -> ";
            for (int i = 0; i < points.length(); i++) {
                bestRoute += points[i];
                bestRoute += " -> ";
            }
            bestRoute += "E";
        }
    } else {
        for (int i = left; i <= right; i++) {
            char temp = points[left];
            points.setCharAt(left, points[i]);
            points.setCharAt(i, temp);

            permute(points, left + 1, right, bestRoute, minDistance);

            temp = points[left];
            points.setCharAt(left, points[i]);
            points.setCharAt(i, temp);
        }
    }
}

void setup(){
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
    if (!WiFi.softAPConfig(apIP, apIP, netMsk)) {
    Serial.println("Failed to configure AP IP address");
    return;
  }

  if (!WiFi.softAP(ssid, password)) {
    Serial.println("Failed to create AP");
    return;
  }
    while (WiFi.status() != WL_CONNECTED) {
        delay(1000);
        Serial.println("Connecting to WiFi...");
    }
    Serial.println("Connected to WiFi");
    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());

    server.on("/", HTTP_GET, [](AsyncWebServer *request) {
        request->send_P(200, "text/html", index_html); // 发送HTML页面
    });

    server.on("/dht", HTTP_GET, [](AsyncWebServer *request) {
        request->send(200, "text/html; charset=utf-8", Merge_Data().c_str());
    });    
    server.on("/distance", HTTP_GET, [](AsyncWebServer *request) {
        String bestRoute = "";
        int minDistance = INT_MAX;
        permute("", 0, 3, bestRoute, minDistance);
        request->send(200, "text/plain", bestRoute + " Distance: " + String(minDistance));
    });
    
    server.begin();
    Serial.println("Web server started");
}

void loop() {
    pixels.clear();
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
    if(valueA<35.0){
        pixels.setPixelColor(0, pixels.Color(0, 150, 0));
        pixels.show();
    }
    else if(valueA<70.0){
        pixels.setPixelColor(0, pixels.Color(0, 0, 150));
        pixels.show();
    }
    else if(valueA<100.0){
        pixels.setPixelColor(0, pixels.Color(150, 150, 0));
        pixels.show();
    }
    else{
        pixels.setPixelColor(0, pixels.Color(150, 0, 0));
        pixels.show();
    }
    if(valueB<35.0){
        pixels.setPixelColor(1, pixels.Color(0, 150, 0));
        pixels.show();
    }
    else if(valueB<70.0){
        pixels.setPixelColor(1, pixels.Color(0, 0, 150));
        pixels.show();
    }
    else if(valueB<100.0){
        pixels.setPixelColor(1, pixels.Color(150, 150, 0));
        pixels.show();
    }
    else{
        pixels.setPixelColor(1, pixels.Color(150, 0, 0));
        pixels.show();
    }
    if(valueC<35.0){
        pixels.setPixelColor(2, pixels.Color(0, 150, 0));
        pixels.show();
    }
    else if(valueC<70.0){
        pixels.setPixelColor(2, pixels.Color(0, 0, 150));
        pixels.show();
    }
    else if(valueC<100.0){
        pixels.setPixelColor(2, pixels.Color(150, 150, 0));
        pixels.show();
    }
    else{
        pixels.setPixelColor(2, pixels.Color(150, 0, 0));
        pixels.show();
    }
    if(valueD<35.0){
        pixels.setPixelColor(3, pixels.Color(0, 150, 0));
        pixels.show();
    }
    else if(valueD<70.0){
        pixels.setPixelColor(3, pixels.Color(0, 0, 150));
        pixels.show();
    }
    else if(valueD<100.0){
        pixels.setPixelColor(3, pixels.Color(150, 150, 0));
        pixels.show();
    }
    else{
        pixels.setPixelColor(3, pixels.Color(150, 0, 0));
        pixels.show();
    }
    if(valueA == 100 || valueB == 100 || valueC == 100 || valueD == 100){
        String points="";
        if (valueA >= 70) points += 'A';
        if (valueB >= 70) points += 'B';
        if (valueC >= 70) points += 'C';
        if (valueD >= 70) points += 'D';
        if (points.length() == 0) {
            Serial.println("没有有效的点，路线为：E -> E");
            Serial.println("总距离：0");
            delay(100);
            return;
        }

        String bestRoute = "";
        int minDistance = INT_MAX;

        permute(points, 0, points.length() - 1, bestRoute, minDistance);

        Serial.println("最短路线: " + bestRoute);
        Serial.println("总距离: " + String(minDistance));
        server.on("/distance", HTTP_GET, [&bestRoute, &minDistance](AsyncWebServer *request) {
            request->send(200, "text/plain", bestRoute + " Distance: " + String(minDistance));
        });
        while(digitalRead(05) == 0){
        }
    }
    delay(100);
}