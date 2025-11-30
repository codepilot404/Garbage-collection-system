// FireBeetle ESP32 程序 - 接收数据并创建Web服务器显示传感器数据
#include <WiFi.h>
#include <ESPAsyncWebServer.h>

const char* ssid = "Rayon";  // 替换为你的WiFi名称
const char* password = "ddyyxx841020"; // 替换为你的WiFi密码

AsyncWebServer server(80);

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

void setup() {
  Serial.begin(115200); // 初始化串口通信，设置波特率为115200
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

  server.on("/distance", HTTP_GET, [](AsyncWebServerRequest *request) {
    if (Serial.available()) {
      String distanceData = Serial.readStringUntil('\n');
      request->send(200, "text/plain", distanceData);
    } else {
      request->send(200, "text/plain", "No data");
    }
  });
  
  server.begin();
  Serial.println("Web server started");
}

void loop() {
  // 主循环为空，所有操作都在Web服务器回调中完成
}

