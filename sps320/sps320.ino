#define ALERT_TIME 60000
#define WARNING_TIME 30000
#define PIN 24

enum DoorStatus {
  CLOSED,
  OPEN,
  WARNING,
  ALERT
};
DoorStatus previousStatus = CLOSED;
unsigned long startTime = 0;

void setup() {
  Serial.begin(115200);
  pinMode(PIN, INPUT_PULLUP);
}

void loop() {
  unsigned long currentTime = millis();
  bool isOpen = digitalRead(PIN) == HIGH;

  if (isOpen && previousStatus == CLOSED) {
    startTime = millis();
  }

  DoorStatus status = get_status(isOpen, currentTime);

  if (status != previousStatus) {
    handle_status(status);
    previousStatus = status;
  }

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