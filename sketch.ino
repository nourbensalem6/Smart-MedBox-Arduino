#include <Wire.h>
#include <RTClib.h>
#include <LiquidCrystal_I2C.h>

// Components
RTC_DS3231 rtc;
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Pins
const int btnSet = 2;
const int btnPlus = 3;
const int btnMinus = 4;

const int buzzer = 8;
const int redLED = 9;
const int greenLED = 10;

// Reminder time (initially 08:00)
int reminderHour = 8;
int reminderMinute = 0;

bool alarmActive = false;
bool medicationTaken = false;

int lastReminderDay = -1;

void setup() {
  Serial.begin(9600);

  pinMode(btnSet, INPUT_PULLUP);
  pinMode(btnPlus, INPUT_PULLUP);
  pinMode(btnMinus, INPUT_PULLUP);

  pinMode(buzzer, OUTPUT);
  pinMode(redLED, OUTPUT);
  pinMode(greenLED, OUTPUT);

  lcd.init();
  lcd.backlight();

  if (!rtc.begin()) {
    lcd.print("RTC not found!");
    while (1);
  }

  // Set RTC time if it has lost power
  if (rtc.lostPower()) {
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
  }

  lcd.setCursor(0, 0);
  lcd.print("Smart MedBox");
  lcd.setCursor(0, 1);
  lcd.print("System Starting");
  delay(2000);
  lcd.clear();
}

void loop() {
  DateTime now = rtc.now();

  // Change reminder hour
  if (digitalRead(btnSet) == LOW) {
    reminderHour = (reminderHour + 1) % 24;
    delay(300);
  }

  // Change reminder minute
  if (digitalRead(btnPlus) == LOW) {
    reminderMinute = (reminderMinute + 5) % 60;
    delay(300);
  }

  // Reset reminder
  if (digitalRead(btnMinus) == LOW) {
    alarmActive = false;
    medicationTaken = true;
    lastReminderDay = now.day();

    noTone(buzzer);
    digitalWrite(redLED, LOW);
    digitalWrite(greenLED, HIGH);

    delay(300);
  }

  // Check reminder time
  if (now.hour() == reminderHour &&
      now.minute() == reminderMinute &&
      lastReminderDay != now.day()) {

    alarmActive = true;
    medicationTaken = false;
    lastReminderDay = now.day();
  }

  // Alarm
  if (alarmActive && !medicationTaken) {
    tone(buzzer, 1000);
    digitalWrite(redLED, HIGH);
    digitalWrite(greenLED, LOW);
  } else {
    noTone(buzzer);
    digitalWrite(redLED, LOW);
  }

  // LCD display
  lcd.setCursor(0, 0);
  lcd.print("Time: ");

  if (now.hour() < 10) lcd.print("0");
  lcd.print(now.hour());
  lcd.print(":");

  if (now.minute() < 10) lcd.print("0");
  lcd.print(now.minute());

  lcd.print("   ");

  lcd.setCursor(0, 1);
  lcd.print("Next: ");

  if (reminderHour < 10) lcd.print("0");
  lcd.print(reminderHour);
  lcd.print(":");

  if (reminderMinute < 10) lcd.print("0");
  lcd.print(reminderMinute);

  lcd.print("    ");

  delay(200);
}

