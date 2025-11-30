#include <WiFi.h>
#include <ESPAsyncWebServer.h>

// 设置AP模式的网络名称和密码
const char* ssid = "ESP32_AP";  // AP的SSID
const char* password = "12345678";  // AP的密码

// 固定IP配置
IPAddress apIP(192, 168, 4, 1);  // 设置AP的固定IP地址
IPAddress netMsk(255, 255, 255, 0);  // 设置子网掩码

// 创建异步Web服务器
AsyncWebServer server(80);

void setup() {
  Serial.begin(115200);

  // 创建WiFi热点
  if (!WiFi.softAPConfig(apIP, apIP, netMsk)) {
    Serial.println("Failed to configure AP IP address");
    return;
  }

  if (!WiFi.softAP(ssid, password)) {
    Serial.println("Failed to create AP");
    return;
  }

  // 获取AP的IP地址
  Serial.print("AP IP address: ");
  Serial.println(WiFi.softAPIP());

  // 设置路由和处理函数
  server.on("/", HTTP_GET, [](AsyncWebServerRequest *request) {
    request->send(200, "text/html; charset=utf-8", "<h1>创建成功</h1>");
  });

  // 启动服务器
  server.begin();
  Serial.println("HTTP server started");
}

void loop() {
  // 空循环，异步服务器会自动处理请求
}
