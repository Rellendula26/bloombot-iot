#define BLYNK_TEMPLATE_ID "YOUR_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME "My Flower"
#define BLYNK_AUTH_TOKEN "4Ja3LP4lbdNpRQKyk9Zr-rcgS_10OQaS"

#include <Wire.h>
#include <WiFiS3.h>
#include <BlynkSimpleWifi.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

char ssid[] = "Ritu Iphone";
char pass[] = "ritu2626";

LiquidCrystal_I2C lcd(0x27, 16, 2);

Servo servo1, servo2, servo3;

const int SERVO1_PIN = 3;
const int SERVO2_PIN = 9;
const int SERVO3_PIN = 10;

const int TRIG_PIN = 12;
const int ECHO_PIN = 13;
const int LED_PIN = 5;

// Angles
const int CLOSED_ANGLE = 20;
const int HALF_OPEN_ANGLE = 80;
const int OPEN_ANGLE = 140;

int currentAngle = CLOSED_ANGLE;
int targetAngle = CLOSED_ANGLE;

float distance = -1;

// Blynk state
bool bloomOverride = false;
String lcdMessage = "";

// Timing
unsigned long lastDistanceRead = 0;
unsigned long lastServoUpdate = 0;
unsigned long lastLCDUpdate = 0;

const unsigned long DISTANCE_INTERVAL = 300;
const unsigned long SERVO_INTERVAL = 25;
const unsigned long LCD_INTERVAL = 600;

// ----------- FUNCTIONS -----------

float getDistanceCM() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000);
  if (duration == 0) return -1;

  return duration * 0.0343 / 2;
}

void moveServos(int angle) {
  servo1.write(angle);  // pin 3 reversed
  servo2.write(angle);        // pin 9 normal
  servo3.write(angle);        // pin 10 normal
}

void writeLCDLine(int row, String text) {
  lcd.setCursor(0, row);
  lcd.print("                ");
  lcd.setCursor(0, row);
  lcd.print(text.substring(0, 16));
}

// ----------- MORSE -----------

String morseMessage = "";
int morseIndex = 0;
bool morseActive = false;

const int DOT_TIME = 200;
const int DASH_TIME = 600;
const int SYMBOL_GAP = 200;
const int LETTER_GAP = 600;
const int WORD_GAP = 1200;

String morseForChar(char c) {
  c = toupper(c);

  if (c == 'A') return ".-";
  if (c == 'B') return "-...";
  if (c == 'C') return "-.-.";
  if (c == 'D') return "-..";
  if (c == 'E') return ".";
  if (c == 'F') return "..-.";
  if (c == 'G') return "--.";
  if (c == 'H') return "....";
  if (c == 'I') return "..";
  if (c == 'J') return ".---";
  if (c == 'K') return "-.-";
  if (c == 'L') return ".-..";
  if (c == 'M') return "--";
  if (c == 'N') return "-.";
  if (c == 'O') return "---";
  if (c == 'P') return ".--.";
  if (c == 'Q') return "--.-";
  if (c == 'R') return ".-.";
  if (c == 'S') return "...";
  if (c == 'T') return "-";
  if (c == 'U') return "..-";
  if (c == 'V') return "...-";
  if (c == 'W') return ".--";
  if (c == 'X') return "-..-";
  if (c == 'Y') return "-.--";
  if (c == 'Z') return "--..";

  if (c == '1') return ".----";
  if (c == '2') return "..---";
  if (c == '3') return "...--";
  if (c == '4') return "....-";
  if (c == '5') return ".....";
  if (c == '6') return "-....";
  if (c == '7') return "--...";
  if (c == '8') return "---..";
  if (c == '9') return "----.";
  if (c == '0') return "-----";

  return "";
}

void blinkDot() {
  digitalWrite(LED_PIN, HIGH);
  delay(DOT_TIME);
  digitalWrite(LED_PIN, LOW);
  delay(SYMBOL_GAP);
}

void blinkDash() {
  digitalWrite(LED_PIN, HIGH);
  delay(DASH_TIME);
  digitalWrite(LED_PIN, LOW);
  delay(SYMBOL_GAP);
}

void playMorseMessage(String message) {
  morseActive = true;

  for (int i = 0; i < message.length(); i++) {
    char c = message[i];

    if (c == ' ') {
      delay(WORD_GAP);
      continue;
    }

    String pattern = morseForChar(c);

    for (int j = 0; j < pattern.length(); j++) {
      if (pattern[j] == '.') {
        blinkDot();
      } else if (pattern[j] == '-') {
        blinkDash();
      }
    }

    delay(LETTER_GAP);
  }

  digitalWrite(LED_PIN, LOW);
  morseActive = false;
}

void moveFlowerTo(int target) {
  while (currentAngle != target) {
    if (currentAngle < target) currentAngle += 5;
    else if (currentAngle > target) currentAngle -= 5;

    if (abs(currentAngle - target) < 5) {
      currentAngle = target;
    }

    moveServos(currentAngle);
    delay(25);
  }
}

// ----------- BLYNK -----------

BLYNK_WRITE(V0) {
  lcdMessage = param.asStr();

  writeLCDLine(0, lcdMessage);
  writeLCDLine(1, "Opening...");

  moveFlowerTo(OPEN_ANGLE);

  writeLCDLine(1, "Morse playing");

  playMorseMessage(lcdMessage);

  writeLCDLine(1, "Closing...");

  moveFlowerTo(CLOSED_ANGLE);

  digitalWrite(LED_PIN, LOW);

  writeLCDLine(1, "Morse done");
}

BLYNK_WRITE(V1) {
  bloomOverride = param.asInt();
}

// ----------- SETUP -----------

void setup() {
  Serial.begin(9600);

  Wire.begin();

  lcd.init();
  lcd.backlight();

  writeLCDLine(0, "Connecting...");

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);

  servo1.attach(SERVO1_PIN);
  servo2.attach(SERVO2_PIN);
  servo3.attach(SERVO3_PIN);

  moveServos(currentAngle);

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  writeLCDLine(0, "Flower Ready");
  writeLCDLine(1, "Send message");
}

// ----------- LOOP -----------

void loop() {
  Blynk.run();

  unsigned long now = millis();

  if (now - lastDistanceRead >= DISTANCE_INTERVAL) {
    lastDistanceRead = now;

    distance = getDistanceCM();

    if (!bloomOverride) {
      if (distance > 0 && distance <= 10) {
        targetAngle = OPEN_ANGLE;

        if (!morseActive) {
          digitalWrite(LED_PIN, HIGH);
        }
      } 
      else if (distance > 10 && distance <= 25) {
        targetAngle = HALF_OPEN_ANGLE;

        if (!morseActive) {
          digitalWrite(LED_PIN, LOW);
        }
      } 
      else {
        targetAngle = CLOSED_ANGLE;

        if (!morseActive) {
          digitalWrite(LED_PIN, LOW);
        }
      }
    }
  }

  if (bloomOverride) {
    targetAngle = OPEN_ANGLE;

    if (!morseActive) {
      digitalWrite(LED_PIN, HIGH);
    }
  }

  if (now - lastServoUpdate >= SERVO_INTERVAL) {
    lastServoUpdate = now;

    if (currentAngle < targetAngle) {
      currentAngle += 5;
      if (currentAngle > targetAngle) currentAngle = targetAngle;
    } 
    else if (currentAngle > targetAngle) {
      currentAngle -= 5;
      if (currentAngle < targetAngle) currentAngle = targetAngle;
    }

    moveServos(currentAngle);
  }

  if (now - lastLCDUpdate >= LCD_INTERVAL && !morseActive) {
    lastLCDUpdate = now;

    if (lcdMessage.length() > 0) {
      writeLCDLine(0, lcdMessage);
      writeLCDLine(1, "Bloom: " + String(bloomOverride ? "ON" : "AUTO"));
    } else {
      writeLCDLine(0, "Dist: " + String(distance, 1) + " cm");

      if (targetAngle == OPEN_ANGLE) {
        writeLCDLine(1, "Flower: OPEN");
      } else if (targetAngle == HALF_OPEN_ANGLE) {
        writeLCDLine(1, "Flower: HALF");
      } else {
        writeLCDLine(1, "Flower: CLOSED");
      }
    }
  }
}