#define border 5000

unsigned long startTime = 0;

void setup() {
  Serial.begin(115200);
  pinMode(24, INPUT_PULLUP);
}

void loop() {
  int value = digitalRead(24);
  Serial.println(value);

  if (value == 1) {

    if (startTime == 0) {
      startTime = millis();
    }

    unsigned long currentTime = millis();
    Serial.print("current ");
    Serial.println(currentTime);
    Serial.print("start ");
    Serial.println(startTime);
    int status = open_status(currentTime, startTime);

    if (status == 1) {
      Serial.println("open");
    }
  } else {
    startTime = 0;
  }

  delay(500);
}

int open_status(unsigned long currentTime, unsigned long startTime) {
  if (currentTime - startTime >= border) {
    return 1;
  } else {
    return 0;
  }
}