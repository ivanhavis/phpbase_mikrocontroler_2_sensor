#define BLYNK_TEMPLATE_ID "TMPL6ZUawAfJY"
#define BLYNK_TEMPLATE_NAME "penutup"
#define BLYNK_AUTH_TOKEN "t1J-Ksqn8MaEgkHaXRpiq9uIyvKU1-a2"

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <ESP32Servo.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>

// Pins
#define TFT_CS   15
#define TFT_DC   21
#define TFT_RST  17
#define TRIG_PIN 12
#define ECHO_PIN 14
#define AO_PIN   34
#define SERVO_PIN_1 2
#define SERVO_PIN_2 4

Adafruit_ILI9341 tft = Adafruit_ILI9341(TFT_CS, TFT_DC, TFT_RST);
Servo servo1;
Servo servo2;

char auth[] = "t1J-Ksqn8MaEgkHaXRpiq9uIyvKU1-a2";
char ssid[] = "Wokwi-GUEST"; 
char pass[] = "";

int curtainPos = 0;
String currentMode = "AUTO";
String statusMsg = ""; 
String lastMsg = "";

long getDistance() {
  digitalWrite(TRIG_PIN, LOW); 
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH); 
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  long duration = pulseIn(ECHO_PIN, HIGH);
  return duration * 0.034 / 2;
}

BLYNK_WRITE(V1) {
  if (currentMode == "MANUAL") {
    curtainPos = param.asInt();
  }
}

BLYNK_WRITE(V0) {
  int value = param.asInt();
  currentMode = (value == 1) ? "AUTO" : "MANUAL";
}

BLYNK_CONNECTED() {
  Blynk.syncVirtual(V0, V1);
}

void setup() {
  Serial.begin(115200);
  
  tft.begin();
  tft.setRotation(1);
  tft.fillScreen(ILI9341_BLACK);
  tft.setTextColor(ILI9341_WHITE);
  tft.setTextSize(2);

  servo1.attach(SERVO_PIN_1);
  servo2.attach(SERVO_PIN_2);
  
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  Blynk.begin(auth, ssid, pass);
}

void loop() {
  Blynk.run(); 

  if (currentMode == "AUTO") {
    int lightVal = analogRead(AO_PIN);
    long distance = getDistance();

    if (distance > 0 && distance < 50 || lightVal > 2500) {
      
      if (distance > 0 && distance < 50) {
        statusMsg = "CLOSE";
      } 

      else {
        statusMsg = "Ada yang datang";
      }
      
      curtainPos = 180; 
    } 
 
    else if (distance >= 50 && lightVal <= 2500) {
      statusMsg = "SAFE/NOBODY";
      curtainPos = 0; 
    }

    Serial.print("D: "); Serial.print(distance);
    Serial.print(" | L: "); Serial.print(lightVal);
    Serial.print(" | Msg: "); Serial.println(statusMsg);

    Blynk.virtualWrite(V3, statusMsg);
  }

  servo1.write(curtainPos);
  servo2.write(curtainPos);
  Blynk.virtualWrite(V2, curtainPos);
  
  if (statusMsg != lastMsg) {
    tft.fillScreen(ILI9341_BLACK);
    tft.setCursor(10, 10);
    tft.print(statusMsg);
    lastMsg = statusMsg;
  }

  delay(500);
}