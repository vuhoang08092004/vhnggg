#include <Arduino.h>
#include "wifi_connect.h"
#include "thingsboard.h"

// Thời gian gửi dữ liệu: 5 giây một lần
unsigned long lastSend = 0;
const long interval = 5000; 

void setup() {
  Serial.begin(115200);
  
  // Kết nối WiFi
  setup_wifi();
  setup_thingsboard();
  Serial.println("--- DEMO GỬI DỮ LIỆU GIẢ LÊN THINGSBOARD ---");
}

void loop() {
  // 1. Kiểm tra kết nối MQTT (Quan trọng nhất)
  // Nếu chưa kết nối hoặc mất mạng, hàm này sẽ tự động kết nối lại
  if (!client.connected()) {
    connect_mqtt(); // Hàm này nằm trong file thingsboard.cpp của bạn
  }

  // 2. Để thư viện PubSubClient duy trì các gói tin ngầm
  client.loop();

  unsigned long now = millis();

  // 3. Gửi dữ liệu định kỳ (ví dụ mỗi 5 giây)
  if (now - lastSend > interval) {
    lastSend = now;

    // TẠO DỮ LIỆU GIẢ
    float fake_temp = random(250, 351) / 10.0;
    float fake_hum = random(40, 91);
    int fake_co2 = random(400, 1001);

    // In ra Serial để theo dõi
    Serial.print("Sending Data -> ");
    Serial.printf("Temp: %.1f, Hum: %.1f, CO2: %d\n", fake_temp, fake_hum, fake_co2);

    // Gửi lên ThingsBoard
    send_telemetry(fake_temp, fake_hum, fake_co2);
  }
}