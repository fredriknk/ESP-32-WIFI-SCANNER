#include <Arduino.h>
#include <WiFi.h>

void setup() {
  Serial.begin(115200);
  delay(1000);

  WiFi.mode(WIFI_STA);
  WiFi.disconnect(true);
  delay(200);

  Serial.println();
  Serial.println("ESP32 WiFi scanner started.");
}

void loop() {
  Serial.println();
  Serial.println("Scanning for access points...");

  int networkCount = WiFi.scanNetworks();
  if (networkCount < 0) {
    Serial.println("Scan failed.");
    delay(3000);
    return;
  }

  if (networkCount == 0) {
    Serial.println("No access points found.");
  } else {
    Serial.printf("Found %d access point(s):\n", networkCount);
    Serial.println("ID  RSSI  CH  ENC  SSID");

    for (int i = 0; i < networkCount; i++) {
      const char *enc = (WiFi.encryptionType(i) == WIFI_AUTH_OPEN) ? "Open" : "Sec";
      Serial.printf("%-3d %-5d %-3d %-4s %s\n",
                    i + 1,
                    WiFi.RSSI(i),
                    WiFi.channel(i),
                    enc,
                    WiFi.SSID(i).c_str());
    }
  }

  WiFi.scanDelete();
  delay(5000);
}
