#include "wifi_connect.h"

// Định nghĩa thông số mạng
const char* ssid = "iPhone";
const char* password = "123123123";

void setup_wifi() {
    delay(10);
    Serial.println();
    Serial.print("--- DANG KET NOI WIFI: ");
    Serial.print(ssid);
    Serial.println(" ---");

    WiFi.mode(WIFI_STA);
    WiFi.begin(ssid, password);

    int counter = 0;
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
        counter++;

        if(counter > 60) ESP.restart(); 
    }

    Serial.println("");
    Serial.println("===> WIFI DA KET NOI THANH CONG!");
    Serial.print("Dia chi IP: ");
    Serial.println(WiFi.localIP());
    Serial.println("---------------------------------");
}