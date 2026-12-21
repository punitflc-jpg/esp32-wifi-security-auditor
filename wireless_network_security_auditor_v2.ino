
#include <WiFi.h>

// ============================================
// WIRELESS NETWORK SECURITY AUDITOR
// ESP32-S3 - Passive Wi-Fi Scanner
// Serial protocol: Newline-delimited JSON
// Baud rate: 115200
// ============================================

const unsigned long SCAN_INTERVAL = 10000;
unsigned long lastScan = 0;

// Convert Wi-Fi security type into readable text
const char* getSecurityType(wifi_auth_mode_t type) {
  switch (type) {
    case WIFI_AUTH_OPEN:
      return "OPEN";

    case WIFI_AUTH_WEP:
      return "WEP";

    case WIFI_AUTH_WPA_PSK:
      return "WPA";

    case WIFI_AUTH_WPA2_PSK:
      return "WPA2";

    case WIFI_AUTH_WPA_WPA2_PSK:
      return "WPA_WPA2";

    case WIFI_AUTH_WPA3_PSK:
      return "WPA3";

    case WIFI_AUTH_WPA2_WPA3_PSK:
      return "WPA2_WPA3";

    default:
      return "UNKNOWN";
  }
}

// Risk classification
const char* getRiskLevel(wifi_auth_mode_t type) {
  switch (type) {
    case WIFI_AUTH_OPEN:
      return "CRITICAL";

    case WIFI_AUTH_WEP:
      return "CRITICAL";

    case WIFI_AUTH_WPA_PSK:
      return "REVIEW";

    case WIFI_AUTH_WPA_WPA2_PSK:
      return "REVIEW";

    case WIFI_AUTH_WPA2_PSK:
      return "LOW";

    case WIFI_AUTH_WPA3_PSK:
      return "LOW";

    case WIFI_AUTH_WPA2_WPA3_PSK:
      return "LOW";

    default:
      return "REVIEW";
  }
}

// Safely print JSON strings
void printJsonString(const String &value) {
  Serial.print("\"");

  for (unsigned int i = 0; i < value.length(); i++) {
    char c = value[i];

    if (c == '\"' || c == '\\') {
      Serial.print('\\');
      Serial.print(c);
    }
    else if (c == '\n') {
      Serial.print("\\n");
    }
    else if (c == '\r') {
      Serial.print("\\r");
    }
    else if (c == '\t') {
      Serial.print("\\t");
    }
    else if ((uint8_t)c < 0x20) {
      Serial.print(" ");
    }
    else {
      Serial.print(c);
    }
  }

  Serial.print("\"");
}

// Send one network observation to Python
void sendNetworkData(int index) {

  String ssid = WiFi.SSID(index);
  String bssid = WiFi.BSSIDstr(index);

  int rssi = WiFi.RSSI(index);
  int channel = WiFi.channel(index);

  wifi_auth_mode_t security = WiFi.encryptionType(index);

  Serial.print("{\"type\":\"network\",\"ssid\":");
  printJsonString(ssid);

  Serial.print(",\"bssid\":");
  printJsonString(bssid);

  Serial.print(",\"rssi\":");
  Serial.print(rssi);

  Serial.print(",\"channel\":");
  Serial.print(channel);

  Serial.print(",\"security\":");
  printJsonString(getSecurityType(security));

  Serial.print(",\"risk\":");
  printJsonString(getRiskLevel(security));

  Serial.print(",\"observed_ms\":");
  Serial.print(millis());

  Serial.println("}");
}

// Perform passive observation through Wi-Fi scanning
void performScan() {

  int networks = WiFi.scanNetworks(false, true);

  if (networks < 0) {
    Serial.println(
      "{\"type\":\"error\",\"message\":\"WiFi scan failed\"}"
    );

    WiFi.scanDelete();
    return;
  }

  for (int i = 0; i < networks; i++) {
    sendNetworkData(i);
  }

  // Notify Python that this scan has finished
  Serial.print("{\"type\":\"scan_complete\",\"networks\":");
  Serial.print(networks);
  Serial.print(",\"observed_ms\":");
  Serial.print(millis());
  Serial.println("}");

  WiFi.scanDelete();
}

void setup() {

  Serial.begin(115200);

  delay(1500);

  WiFi.mode(WIFI_STA);
  WiFi.disconnect();

  delay(500);

  // Machine-readable startup message
  Serial.println(
    "{\"type\":\"status\",\"message\":\"ESP32 auditor ready\"}"
  );

  lastScan = millis() - SCAN_INTERVAL;
}

void loop() {

  unsigned long currentTime = millis();

  if (currentTime - lastScan >= SCAN_INTERVAL) {

    lastScan = currentTime;

    performScan();
  }

  delay(20);
}
