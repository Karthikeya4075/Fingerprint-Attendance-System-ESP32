#include <Adafruit_Fingerprint.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <SoftwareSerial.h>

// Pin definitions
#define BUZZER D5

// D7 = RX (sensor TX), D6 = TX (sensor RX)
SoftwareSerial mySerial(D7, D6);
Adafruit_Fingerprint finger = Adafruit_Fingerprint(&mySerial);
LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  Serial.begin(9600);
  lcd.init();
  lcd.backlight();
  pinMode(BUZZER, OUTPUT);
  digitalWrite(BUZZER, LOW);

  lcd.setCursor(0, 0);
  lcd.print("Enroll Finger");
  lcd.setCursor(0, 1);
  lcd.print("Initializing...");
  delay(1000);

  finger.begin(57600);
  if (finger.verifyPassword()) {
    Serial.println("✅ Sensor found!");
    lcd.clear();
    lcd.print("Sensor Ready!");
  } else {
    Serial.println("❌ Sensor not found!");
    lcd.clear();
    lcd.print("Sensor not found");
    while (1);
  }

  delay(2000);
  lcd.clear();
}

void loop() {
  static int id = 1;  // Start from ID 1
  enrollFingerprint(id);
  id++;  
  if (id > 1000) id = 1;  // wrap around
  delay(3000);
}

void enrollFingerprint(uint8_t id) {
  int p = -1;
  Serial.print("Waiting for finger to enroll ID #");
  Serial.println(id);
  lcd.clear();
  lcd.print("ID ");
  lcd.print(id);
  lcd.setCursor(0, 1);
  lcd.print("Place finger");

  // Wait for finger
  while (p != FINGERPRINT_OK) {
    p = finger.getImage();
  }

  p = finger.image2Tz(1);
  if (p != FINGERPRINT_OK) {
    lcd.clear();
    lcd.print("Image error");
    return;
  }

  // Ask to remove finger
  lcd.clear();
  lcd.print("Remove finger");
  buzzShort();   // Beep beep sound
  delay(2000);
  while (finger.getImage() != FINGERPRINT_NOFINGER);

  // Ask to place again
  lcd.clear();
  lcd.print("Place again");
  while (finger.getImage() != FINGERPRINT_OK);
  finger.image2Tz(2);

  // Create model
  p = finger.createModel();
  if (p == FINGERPRINT_OK) {
    lcd.clear();
    lcd.print("Print matched");
  } else {
    lcd.clear();
    lcd.print("Match failed");
    return;
  }

  // Store fingerprint
  p = finger.storeModel(id);
  if (p == FINGERPRINT_OK) {
    lcd.clear();
    lcd.print("Enrolled ID ");
    lcd.print(id);
    buzzLong();   // Long beep on success
    delay(2000);
  } else {
    lcd.clear();
    lcd.print("Store failed");
  }
}

// 🔊 Short beep beep
void buzzShort() {
  for (int i = 0; i < 2; i++) {
    digitalWrite(BUZZER, HIGH);
    delay(120);
    digitalWrite(BUZZER, LOW);
    delay(120);
  }
}

// 🔊 Long beep
void buzzLong() {
  digitalWrite(BUZZER, HIGH);
  delay(600);
  digitalWrite(BUZZER, LOW);
}
