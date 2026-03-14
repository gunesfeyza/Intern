#include <WiFi.h>
#include <ESPmDNS.h>
#include <WiFiUdp.h>
#include <ArduinoOTA.h>
#include <WebServer.h> // Web sunucusu için yeni kütüphane

const char *ssid = "ssid";
const char *password = "password";

WebServer server(80); // 80 portunda web sunucusu

// Rastgele veri üretme fonksiyonu
String generateRandomData() {
  return "Sıcaklık: " + String(random(20, 35)) + "°C\n" +
         "Basınç: " + String(random(950, 1050)) + "hPa\n" +
         "Rastgele Sayı: " + String(random(1000));
}

void handleRoot() {
  String html = "<!DOCTYPE html><html><head><meta http-equiv='refresh' content='5'></head>";
  html += "<body style='font-family: Arial; background-color: #f0f0f0; padding: 20px;'>";
  html += "<h1>ESP32 OTA Test</h1>";
  html += "<div style='background: white; padding: 20px; border-radius: 10px;'>";
  html += "<h2>Rastgele Sensör Verileri</h2>";
  html += "<pre>" + generateRandomData() + "</pre>";
  html += "<p>Sayfa otomatik 5 saniyede bir yenilenir</p>";
  html += "</div></body></html>";
  
  server.send(200, "text/html", html);
}

void setup() {
  Serial.begin(115200);
  Serial.println("Booting");
  
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  
  while (WiFi.waitForConnectResult() != WL_CONNECTED) {
    Serial.println("Connection Failed! Rebooting...");
    delay(5000);
    ESP.restart();
  }

  // OTA Ayarları
  ArduinoOTA
    .onStart([]() {
      String type;
      if (ArduinoOTA.getCommand() == U_FLASH) {
        type = "sketch";
      } else {
        type = "dosya sistemi";
      }
      Serial.println("Güncelleme başlıyor: " + type);
    })
    .onError([](ota_error_t error) {
      Serial.printf("Hata[%u]: ", error);
      // Hata mesajları...
    });

  ArduinoOTA.begin();

  // Web Sunucusu Ayarları
  server.on("/", handleRoot);
  server.begin();
  
  Serial.println("Hazır");
  Serial.print("IP adresi: ");
  Serial.println(WiFi.localIP());
  Serial.println("Web arayüzüne erişmek için: http://" + WiFi.localIP().toString());
}

void loop() {
  ArduinoOTA.handle();
  server.handleClient(); // Web sunucusu isteklerini işle
}