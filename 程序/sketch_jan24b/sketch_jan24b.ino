#include <WiFi.h>
#include <ESPAsyncWebServer.h>

const char* ssid = "Rayon";  // 替换为你的WiFi名称
const char* password = "ddyyxx841020"; // 替换为你的WiFi密码

AsyncWebServer server(80);

// 定义Sharp GP2Y0A21传感器的模拟引脚
const int distancePin = A0;  // 连接传感器的输出引脚

// 定义一个HTML页面的内容
const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE HTML><html>
<head>
  <meta charset="UTF-8">
  <title>ESP32 Web Server</title>
</head>
<body>
  <h1>传感器数据</h1>
  <p>访问 <a href="/dht">/dht</a> 查看传感器数据</p>
  <p>访问 <a href="/distance">/distance</a> 查看距离数据</p>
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

String getDistance(void) {
    // 读取传感器的模拟值
    int sensorValue = analogRead(distancePin);
    
    // 将模拟值转换为距离（单位：厘米）
    // 注意：这里的转换公式可能需要根据实际情况进行调整
    float distance = (sensorValue * 5.0) / 1024.0;

    String distanceBuffer = "<p><h1>距离数据</h1>";
    distanceBuffer += "<b>距离: </b>";
    distanceBuffer += String(distance);
    distanceBuffer += " cm</p>";
    return distanceBuffer;
}

void setup() {
    Serial.begin(115200);
    WiFi.begin(ssid, password);
    while (WiFi.status() != WL_CONNECTED) {
        delay(1000);
        Serial.println("Connecting to WiFi...");
    }
    Serial.println("Connected to WiFi");
    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());

    // 设置Web服务器的路由
    server.on("/", HTTP_GET, [](AsyncWebServerRequest *request) {
        request->send_P(200, "text/html", index_html); // 发送HTML页面
    });

    server.on("/dht", HTTP_GET, [](AsyncWebServerRequest *request) {
        request->send(200, "text/html; charset=utf-8", Merge_Data().c_str());
    });
    
    server.on("/distance", HTTP_GET, [](AsyncWebServerRequest *request) {
        request->send(200, "text/html; charset=utf-8", getDistance().c_str());
    });
    
    server.begin();
    Serial.println("Web server started");
}

void loop() {
    // 主循环为空，所有操作都在Web服务器回调中完成
}

