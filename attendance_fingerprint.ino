#include <Adafruit_Fingerprint.h>
#include <LiquidCrystal_I2C.h>
#include <SoftwareSerial.h>

#define BUZZER D5  // 🔊 buzzer pin

// D7 = RX (sensor TX), D6 = TX (sensor RX)
SoftwareSerial mySerial(D7, D6);
Adafruit_Fingerprint finger = Adafruit_Fingerprint(&mySerial);
LiquidCrystal_I2C lcd(0x27, 16, 2);

// 🧾 Fingerprint ID to name mapping
String names[] = {
  "",          // index 0 unused
  "Karthikeya",      // ID 1
  "Bhavya",    // ID 2
  "Punith",    // ID 3
};

void setup() {
  Serial.begin(9600);
  lcd.init();
  lcd.backlight();

  pinMode(BUZZER, OUTPUT);
  digitalWrite(BUZZER, LOW);

  lcd.setCursor(0, 0);
  lcd.print("FingerPrint");
  lcd.setCursor(0, 1);
  lcd.print("System");
  delay(1500);
  lcd.clear();
  lcd.print("Checking sensor...");

  finger.begin(57600);
  delay(1000);

  if (finger.verifyPassword()) {
    lcd.clear();
    lcd.print("Sensor Ready!");
    Serial.println("✅ Fingerprint sensor detected!");
  } else {
    lcd.clear();
    lcd.print("Sensor Error!");
    Serial.println("❌ Sensor not found!");
    while (1);
  }

  delay(1500);
  lcd.clear();
  lcd.print("Place Finger...");
}

void loop() {
  uint8_t result = getFingerprintID();
  if (result != 0) {
    delay(2500);
    lcd.clear();
    lcd.print("Place Finger...");
  }
}

uint8_t getFingerprintID() {
  uint8_t p = finger.getImage();
  if (p != FINGERPRINT_OK) return 0;

  p = finger.image2Tz();
  if (p != FINGERPRINT_OK) return 0;

  p = finger.fingerFastSearch();

  if (p == FINGERPRINT_OK) {
    int id = finger.fingerID;
    Serial.print("Matched ID: ");
    Serial.println(id);

    lcd.clear();
    lcd.setCursor(0, 0);

    if (id < sizeof(names) / sizeof(names[0])) {
      lcd.print(names[id]);
      lcd.setCursor(0, 1);
      lcd.print("Marked Present!");
      buzz();
      Serial.print("Welcome ");
      Serial.print(names[id]);
      Serial.println(" - Attendance Marked ✅");
    } else {
      lcd.print("Welcome User!");
      lcd.setCursor(0, 1);
      lcd.print("Attendance Marked.");
      Serial.println("Welcome User - Attendance Marked ✅");
    }

    digitalWrite(BUZZER, LOW);
    return id;
  }

  else if (p == FINGERPRINT_NOTFOUND) {
    Serial.println("No match found!");
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Access Denied!");
    buzzError();
    delay(2000);
  }

  return 0;
}

void buzzError() {
  for (int i = 0; i < 2; i++) {
    digitalWrite(BUZZER, HIGH);
    delay(150);
    digitalWrite(BUZZER, LOW);
    delay(150);
  }
}
void buzz() {
  for (int i = 0; i < 1; i++) {
    digitalWrite(BUZZER, HIGH);
    delay(500);
    digitalWrite(BUZZER, LOW);
  }
}