// 定义各点之间的距离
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

// 计算两点之间的距离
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

// 生成所有可能的排列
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
      bestRoute = "E -> ";
      for (int i = 0; i < points.length(); i++) {
        bestRoute += points[i];
        bestRoute += " -> ";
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

void setup() {
  Serial.begin(9600);
  Serial.println("请输入一个包含A、B、C、D的字符串：");
}

void loop() {
  if (Serial.available() > 0) {
    String input = Serial.readString();  // 读取输入的字符串
    input.toUpperCase();  // 将输入转换为大写
    input.trim();  // 去除首尾空格

    // 提取输入中包含的点
    String points = "";
    if (input.indexOf('A') != -1) points += 'A';
    if (input.indexOf('B') != -1) points += 'B';
    if (input.indexOf('C') != -1) points += 'C';
    if (input.indexOf('D') != -1) points += 'D';

    // 如果没有点，直接返回E
    if (points.length() == 0) {
      Serial.println("没有有效的点，路线为：E -> E");
      Serial.println("总距离：0");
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
    Serial.println("请输入下一个字符串：");
  }
}