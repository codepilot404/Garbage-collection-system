import java.io.BufferedReader;
import java.io.InputStreamReader;
import java.net.HttpURLConnection;
import java.net.URL;
import java.util.regex.Matcher;
import java.util.regex.Pattern;

public class Esp32DataReceiver {

    public static void main(String[] args) {
        String esp32IpAddress = "http://192.168.3.14"; // ESP32的IP地址
        String distancePath = "/distance"; // ESP32服务器上的距离数据路径
        System.out.println("Ready to recieve data from Firebeetle Esp32.");

        try {
            while (true) {
                URL url = new URL(esp32IpAddress + distancePath);
                HttpURLConnection conn = (HttpURLConnection) url.openConnection();
                conn.setRequestMethod("GET");
                conn.setReadTimeout(5000); // 设置读取超时时间

                BufferedReader in = new BufferedReader(new InputStreamReader(conn.getInputStream()));
                String inputLine;
                StringBuilder response = new StringBuilder();

                while ((inputLine = in.readLine()) != null) {
                    response.append(inputLine);
                }
                in.close();

                // 使用正则表达式移除HTML标签
                String cleanResponse = response.toString();
                String cleanedResponse = cleanResponse.replaceAll("<[^>]*>", "").replaceAll(">", "");

                // 打印结果
                System.out.println(cleanedResponse);

                Thread.sleep(3000); // 每3秒读取一次
            }
        } catch (Exception e) {
            e.printStackTrace();
        }
    }
}
