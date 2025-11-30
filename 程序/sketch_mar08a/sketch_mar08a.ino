#include <WiFi.h>
#include <ESPAsyncWebServer.h>

const char* ssid = "OPPO A56 5G";  // 替换为你的WiFi名称
const char* password = "e6ppi7kp"; // 替换为你的WiFi密码

AsyncWebServer server(80);

// 定义Sharp GP2Y0A21传感器的模拟引脚
const int distancePin = A0;  // 连接传感器的输出引脚

// 定义一个HTML页面的内容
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

String getDistance(void) {
    // 读取传感器的模拟值
    int sensorValue = analogRead(distancePin);

    String distanceBuffer = "<p>";
    if (sensorValue<1200) {
      distanceBuffer += String(0);
    }
    else {
      if (sensorValue>3200) {
        distanceBuffer += String(100);
      }
      else {
        distanceBuffer = String(((sensorValue - 1200) / 20));
      }
    }
    distanceBuffer += " %</p>";
    Serial.println(distanceBuffer);  // 打印调试信息
    return distanceBuffer;
}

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
  
}


