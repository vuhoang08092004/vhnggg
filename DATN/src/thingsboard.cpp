#include "thingsboard.h"

// --- CẤU HÌNH THINGSBOARD ---
// Nếu dùng bản demo: "demo.thingsboard.io"
// Nếu test qua Gateway PC: Điền địa chỉ IP của máy tính làm Gateway
const char* mqtt_server = "172.20.10.3"; 
const char* access_token = "tokendevice1"; 

WiFiClient espClient;
PubSubClient client(espClient);

bool setup_thingsboard() {
    client.setServer(mqtt_server, 1883);
    if (client.connected()) 
            {
                 return true;  // Trả về true nếu kết nối thành công
            } else 
            {
                return false; // Trả về false nếu thất bại
             }
}

void connect_mqtt() {
  while (!client.connected()) {
    Serial.print("Attempting MQTT connection...");
    // mqtt_user chính là Access Token bạn lấy từ Web
    if (client.connect("ESP32_Device", access_token, NULL)) {
      Serial.println("CONNECTED");
    } else {
      Serial.print("failed, rc=");
      Serial.print(client.state());
      Serial.println(" try again in 5 seconds");
      delay(5000);
    }
  }
}

void tb_loop() {
    if (!client.connected()) {
        connect_mqtt();
    }
    client.loop();
}

void send_telemetry(float temp, float hum, int co2) {
    if (!client.connected()) {
        connect_mqtt();
    }

    // Tạo chuỗi JSON (ThingsBoard yêu cầu định dạng này)
    JsonDocument doc;;
    doc["temperature"] = temp;
    doc["humidity"] = hum;
    doc["co2"] = co2;

    char buffer[256];
    serializeJson(doc, buffer);

    // Topic mặc định để gửi dữ liệu lên ThingsBoard
    bool success = client.publish("v1/devices/me/telemetry", buffer);
    
    if(success) {
        Serial.print("Sent to ThingsBoard: ");
        Serial.println(buffer);
    } else {
        Serial.println("Failed to send Telemetry!");
    }
}