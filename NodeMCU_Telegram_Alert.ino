// ============================================================
//  NodeMCU Telegram Alert Button
//  Hardware: ESP8266 NodeMCU
//  Fix: Uses HTTP POST + JSON body (more reliable than GET URL)
// ============================================================

#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include <WiFiClientSecure.h>

// --- Credentials ---
const char* SSID      = "734 netplus 2.4ghz";
const char* PASSWORD  = "mahipal@123";
const char* BOT_TOKEN = "8978834608:AAE4XS8of-0jLd7X-edD55RaZyD3IxMv_Lw"; // Paste your new token
const char* CHAT_ID   = "5774313448";

// --- Pin Definitions ---
const int BUTTON_PIN = 0;           // GPIO0 — FLASH button (active LOW)
const int LED_PIN    = LED_BUILTIN; // Active LOW on NodeMCU

// --- Timing ---
const unsigned long DEBOUNCE_MS = 50;
const unsigned long COOLDOWN_MS = 3000;

unsigned long lastPressTime = 0;
unsigned long lastSentTime  = 0;
bool          buttonWasHigh = true;

// ----------------------------------------------------------------

void setup() {
  Serial.begin(115200);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, HIGH); // LED off (active LOW)

  Serial.println("\nConnecting to Wi-Fi...");
  WiFi.begin(SSID, PASSWORD);

  while (WiFi.status() != WL_CONNECTED) {
    digitalWrite(LED_PIN, LOW);  delay(100);
    digitalWrite(LED_PIN, HIGH); delay(400);
    Serial.print(".");
  }

  Serial.println("\nWi-Fi connected!");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());
  Serial.println("Ready — press the FLASH button to send an alert.");
}

// ----------------------------------------------------------------

void blinkLED(int times, int onMs = 150, int offMs = 150) {
  for (int i = 0; i < times; i++) {
    digitalWrite(LED_PIN, LOW);  delay(onMs);
    digitalWrite(LED_PIN, HIGH); delay(offMs);
  }
}

// ----------------------------------------------------------------

bool sendTelegramMessage(const String& text) {
  WiFiClientSecure client;
  client.setInsecure(); // Skip SSL cert check (fine for hobby use)

  HTTPClient http;

  String url = String("https://api.telegram.org/bot") + BOT_TOKEN + "/sendMessage";

  Serial.println("Sending Telegram message...");

  if (!http.begin(client, url)) {
    Serial.println("ERROR: Could not begin HTTP connection.");
    return false;
  }

  // Send as JSON POST — most reliable method
  http.addHeader("Content-Type", "application/json");

  // Build JSON body
  String payload = "{\"chat_id\":\"" + String(CHAT_ID) + "\",\"text\":\"" + text + "\"}";

  int httpCode = http.POST(payload);
  String response = http.getString(); // Get full response for debugging
  http.end();

  Serial.printf("HTTP Code: %d\n", httpCode);
  Serial.println("Response: " + response);

  if (httpCode == 200) {
    Serial.println("Message sent successfully!");
    return true;
  } else {
    Serial.printf("ERROR: HTTP %d\n", httpCode);
    return false;
  }
}


void loop() {
  bool buttonIsLow = (digitalRead(BUTTON_PIN) == LOW);
  unsigned long now = millis();

  // Detect falling edge (HIGH → LOW) — start debounce timer
  if (buttonIsLow && buttonWasHigh) {
    lastPressTime = now;
  }

  // Button confirmed stable — check cooldown before sending
  if (buttonIsLow && (now - lastPressTime >= DEBOUNCE_MS)) {
    if (now - lastSentTime >= COOLDOWN_MS) {
      lastSentTime = now;

      bool ok = sendTelegramMessage(
        "🚨 Alert! Button pressed at CGC Landran, Punjab 📍"
      );

      // 3 short blinks = success | 1 long blink = failure
      blinkLED(ok ? 3 : 1, ok ? 150 : 500);
    } else {
      Serial.println("Cooldown active — message not sent.");
    }
  }

  buttonWasHigh = !buttonIsLow;
}
