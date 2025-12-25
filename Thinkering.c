#include <ESP8266WiFi.h>
#include <ThingSpeak.h>
#include <Keypad.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

// ====== Wi-Fi and ThingSpeak ======
const char* ssid = "vivo T2 Pro 5G";
const char* password = "dattakalyan";
unsigned long myChannelNumber = 3103200; // e.g., 2374994
const char* myWriteAPIKey = "LPZWYQ66H1A493J2"; // e.g., ABCD1234EFGH5678
WiFiClient client;

// ====== LCD Setup ======
LiquidCrystal_I2C lcd(0x27, 16, 2);

// ====== Keypad Setup ======
const byte ROWS = 4;
const byte COLS = 4;
char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};
byte rowPins[ROWS] = {D3, D5, GPC5, D7};
byte colPins[COLS] = {D0, D8, D9, D10};
Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

// ====== Servo and Buzzer ======
Servo lockServo;
int servoPin = D4;
int buzzerPin = D6;

// ====== Password ======
String setPassword = "1234";
String inputPassword = "";

void setup() {
  Serial.begin(115200);
  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.print("Connecting WiFi...");

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected!");
  lcd.clear();
  lcd.print("WiFi Connected");

  ThingSpeak.begin(client);

  lockServo.attach(servoPin);
  lockServo.write(0);
  pinMode(buzzerPin, OUTPUT);
  digitalWrite(buzzerPin, LOW);
  delay(1000);
  lcd.clear();
  lcd.print("Enter Password:");
}

void loop() {
  char key = keypad.getKey();

  if (key) {
    if (key == '#') {
      lcd.clear();
      if (inputPassword == setPassword) {
        lcd.print("Access Granted");
        Serial.println("Access Granted");
        lockServo.write(180);
        ThingSpeak.setField(1, "Access Granted");
      } else {
        lcd.print("Access Denied");
        Serial.println("Access Denied");
        beep(3,100);
        ThingSpeak.setField(1, "Access Denied");
      }
      ThingSpeak.writeFields(myChannelNumber, myWriteAPIKey);
      delay(2000);
      lockServo.write(0);
      inputPassword = "";
      lcd.clear();
      lcd.print("Enter Password:");
    } 
    else if (key == '*') {
      inputPassword = "";
      lcd.clear();
      lcd.print("Cleared");
      delay(500);
      lcd.clear();
      lcd.print("Enter Password:");
    } 
    else {
      inputPassword += key;
      lcd.setCursor(0,1);
      lcd.print(inputPassword);
    }
  }
}

void beep(int times, int duration) {
  for (int i=0; i<times; i++) {
    digitalWrite(buzzerPin, HIGH);
    delay(duration);
    digitalWrite(buzzerPin, LOW);
    delay(100);
  }
}