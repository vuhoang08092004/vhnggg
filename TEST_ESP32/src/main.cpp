#include <Arduino.h>
#include <WiFi.h>


const char* ssid = "iPhone";
const char* password = "123123123";

void setup() {
    // Khởi tạo Serial với baudrate 115200
    Serial.begin(115200);
    delay(1000); // Đợi Serial ổn định

    Serial.println("\n--- He thong bat dau khoi dong ---");
    Serial.print("Dang ket noi den WiFi: ");
    Serial.println(ssid);

    // Thiet lap che do Station (STA)
    WiFi.mode(WIFI_STA);
    WiFi.begin(ssid, password);

    // Vong lap kiem tra ket noi
    int attempt = 0;
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
        attempt++;
        
        // Neu qua 20 giay khong ket noi duoc
        if (attempt > 40) {
            Serial.println("\n[Loi] Khong the ket noi WiFi. Vui long kiem tra lai SSID/Password!");
            break;
        }
    }

    if (WiFi.status() == WL_CONNECTED) {
        Serial.println("");
        Serial.println("====================================");
        Serial.println("[Thanh cong] Thiet bi da ket noi mang!");
        Serial.print("Dia chi IP cua ESP32: ");
        Serial.println(WiFi.localIP());
        Serial.print("Cuong do tin hieu (RSSI): ");
        Serial.print(WiFi.RSSI());
        Serial.println(" dBm");
        Serial.println("====================================");
    }
}

void loop() {
    // Trong Tuan 1 chung ta chi can kiem tra ket noi o setup()
    // Giu cho loop trong de thiet bi khong bi treo
}