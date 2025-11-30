import java.io.BufferedReader;
import java.io.InputStreamReader;
import java.net.HttpURLConnection;
import java.net.URL;
import javax.swing.*;
import java.awt.event.ActionEvent;
import java.awt.event.ActionListener;
import java.util.regex.Matcher;
import java.util.regex.Pattern;

public class ESP32Receiver extends JFrame {
    private JLabel distanceLabel;
    private String esp32IpAddress = "http://192.168.129.3"; // ESP32的IP地址
    private String distancePath = "/distance"; // ESP32服务器上的距离数据路径

    public ESP32Receiver() {
        setTitle("ESP32 Receiver");
        setSize(300, 200);
        setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE);
        setLocationRelativeTo(null);

        distanceLabel = new JLabel("Loading distance data...");
        add(distanceLabel);

        setVisible(true);

        new Thread(() -> {
            while (true) {
                try {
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
                    String distance = cleanResponse.replaceAll("<[^>]*>", "").replaceAll(">", "");

                    // 更新JLabel显示结果
                    SwingUtilities.invokeLater(() -> distanceLabel.setText("Distance: " + distance));
                } catch (Exception e) {
                    e.printStackTrace();
                }
                try {
                    Thread.sleep(1000); // 每3秒读取一次
                } catch (InterruptedException e) {
                    e.printStackTrace();
                }
            }
        }).start();
    }

    public static void main(String[] args) {
        SwingUtilities.invokeLater(() -> new ESP32Receiver().setVisible(true));
    }
}
