#include <Arduino.h>
#include <WiFi.h>

String readLineBlocking() {
  String line = "";

  while (true) {
    while (Serial.available() > 0) {
      char c = static_cast<char>(Serial.read());
      if (c == '\r') {
        continue;
      }
      if (c == '\n') {
        return line;
      }
      line += c;
    }
    delay(10);
  }
}

int parsePositiveInt(const String &text) {
  if (text.length() == 0) {
    return -1;
  }

  for (size_t i = 0; i < text.length(); i++) {
    if (!isDigit(text[i])) {
      return -1;
    }
  }

  return text.toInt();
}

bool connectToAccessPoint(const String &ssid, const String &password, bool isOpen) {
  WiFi.disconnect(true, true);
  delay(300);
  WiFi.mode(WIFI_STA);
  delay(100);

  if (isOpen) {
    WiFi.begin(ssid.c_str());
  } else {
    WiFi.begin(ssid.c_str(), password.c_str());
  }

  Serial.printf("Connecting to \"%s\"", ssid.c_str());
  unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED && (millis() - start) < 15000) {
    Serial.print(".");
    delay(500);
  }
  Serial.println();

  return WiFi.status() == WL_CONNECTED;
}

bool hasInternetConnection() {
  if (WiFi.status() != WL_CONNECTED) {
    return false;
  }

  WiFiClient client;
  client.setTimeout(3000);

  if (!client.connect("example.com", 80)) {
    return false;
  }

  client.print("HEAD / HTTP/1.1\r\nHost: example.com\r\nConnection: close\r\n\r\n");

  unsigned long start = millis();
  while (!client.available() && client.connected() && (millis() - start) < 3000) {
    delay(50);
  }

  bool receivedResponse = client.available() > 0;
  client.stop();
  return receivedResponse;
}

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

    Serial.println();
    Serial.println("Press ENTER to connect to one AP, or type anything then ENTER to rescan.");
    String action = readLineBlocking();

    if (action.length() == 0) {
      Serial.printf("Select AP number (1-%d): ", networkCount);
      String selectionText = readLineBlocking();
      int selection = parsePositiveInt(selectionText);

      if (selection < 1 || selection > networkCount) {
        Serial.println("Invalid AP selection.");
      } else {
        int selectedIndex = selection - 1;
        String ssid = WiFi.SSID(selectedIndex);
        bool isOpen = WiFi.encryptionType(selectedIndex) == WIFI_AUTH_OPEN;
        String password = "";

        if (!isOpen) {
          Serial.printf("Enter password for \"%s\": ", ssid.c_str());
          password = readLineBlocking();
        } else {
          Serial.println("Selected AP is open (no password required).");
        }

        bool connected = connectToAccessPoint(ssid, password, isOpen);
        if (connected) {
          Serial.println("WiFi connected.");
          Serial.print("IP address: ");
          Serial.println(WiFi.localIP());

          if (hasInternetConnection()) {
            Serial.println("Internet check: OK");
          } else {
            Serial.println("Internet check: FAILED");
          }
        } else {
          Serial.println("WiFi connection failed.");
        }

        Serial.println("Disconnecting and returning to scan mode...");
        WiFi.disconnect(true, true);
        delay(300);
      }
    }
  }

  WiFi.scanDelete();
  delay(5000);
}
