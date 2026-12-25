#include <WiFi.h>
#include <WebServer.h>
#include <web_page.h>
#include <arduino_secrets.h>

#define ALERT_TIME 60000
#define WARNING_TIME 30000
#define SPS_PIN 24     //使用するボードによって変更される
#define BUZZER_PIN 27  //使用するボードによって変更される

const char* ssid = SSID;
const char* password = PASS;

enum DoorStatus {
  CLOSED,
  OPEN,
  WARNING,
  ALERT
};

bool buzzerState = false;
DoorStatus previousStatus = CLOSED;
unsigned long startTime = 0;
unsigned long buzzer_startTime = 0;

WebServer server(8080);

void setup() {
  Serial.begin(115200);
  pinMode(SPS_PIN, INPUT_PULLUP);
  pinMode(BUZZER_PIN, OUTPUT);

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.println("connecting");
  }
  Serial.println("Connected");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

  server.on("/", HTTP_GET, []() {
    Serial.println("GET /api/status");
    server.send_P(200, "text/html", WEB_PAGE);
  });

  server.on("/api/status", HTTP_GET, []() {
    Serial.println("GET /api/status");
    String json = "{\"status\":" + String((int)previousStatus) + "}";
    server.send(200, "application/json", json);
  });
  server.begin();
}

void loop() {
  server.handleClient();
  sensor_monitor();
}

void sensor_monitor() {
  unsigned long currentTime = millis();
  bool isOpen = digitalRead(SPS_PIN) == HIGH;

  if (isOpen && previousStatus == CLOSED) {
    startTime = millis();
  }

  DoorStatus status = get_status(isOpen, currentTime);

  if (status != previousStatus) {
    handle_status(status);
    previousStatus = status;
  }

  buzzer_status(status);

  delay(100);
}

DoorStatus get_status(bool isOpen, unsigned long currentTime) {
  if (!isOpen) {
    return CLOSED;
  }

  unsigned long elapsed = currentTime - startTime;

  if (elapsed >= ALERT_TIME) {
    return ALERT;
  } else if (elapsed >= WARNING_TIME) {
    return WARNING;
  } else {
    return OPEN;
  }
}

void handle_status(DoorStatus status) {
  switch (status) {
    case CLOSED:
      Serial.println("Door closed");
      break;
    case OPEN:
      Serial.println("Door opened");
      break;
    case WARNING:
      Serial.println("30s after opening");
      break;
    case ALERT:
      Serial.println("60s after opening");
      break;
  }
}

void buzzer_status(DoorStatus status) {
  switch (status) {
    case CLOSED:
    case OPEN:
      digitalWrite(BUZZER_PIN, LOW);
      buzzerState = false;
      buzzer_startTime = millis();
      break;
    case WARNING:
      if (millis() - buzzer_startTime >= 500) {
        buzzer_startTime = millis();
        buzzerState = !buzzerState;
        digitalWrite(BUZZER_PIN, buzzerState);
      }
      break;
    case ALERT:
      if (millis() - buzzer_startTime >= 300) {
        buzzer_startTime = millis();
        buzzerState = !buzzerState;
        digitalWrite(BUZZER_PIN, buzzerState);
      }
      break;
  }
}