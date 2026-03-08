#include <WiFi.h>
#include <ThingSpeak.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// WiFi credentials
const char* ssid = "DemoWiFi";
const char* password = "password123";

// ThingSpeak setup
unsigned long channelID = 123456;
const char *writeAPIKey = "APIKEY123";

WiFiClient client;

// Sensor Pins
#define LDR_PIN 34
#define PIR_PIN 27
#define LED_PIN 26
#define CURRENT_SENSOR 35

// LCD setup
LiquidCrystal_I2C lcd(0x27,16,2);

// Variables
int ldrValue;
int motion;
int brightness;

float current;
float voltage = 230;
float power;

void setup() {

  Serial.begin(115200);

  pinMode(LDR_PIN, INPUT);
  pinMode(PIR_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);

  ledcSetup(0,5000,8);
  ledcAttachPin(LED_PIN,0);

  lcd.init();
  lcd.backlight();

  WiFi.begin(ssid,password);

  Serial.println("Connecting WiFi...");

  while(WiFi.status()!=WL_CONNECTED){
    delay(500);
    Serial.print(".");
  }

  Serial.println("Connected!");

  ThingSpeak.begin(client);
}

void loop() {

  ldrValue = analogRead(LDR_PIN);
  motion = digitalRead(PIR_PIN);

  int sensorValue = analogRead(CURRENT_SENSOR);

  current = (sensorValue * 3.3 / 4095) * 10;
  power = voltage * current;

  if(ldrValue > 2000){

    brightness = 0;

    Serial.println("DAY MODE");

  }

  else{

    if(motion == HIGH){

      brightness = 255;

      Serial.println("NIGHT MODE - MOTION");

    }

    else{

      brightness = 80;

      Serial.println("NIGHT MODE - DIM");

    }

  }

  ledcWrite(0,brightness);

  lcd.clear();

  lcd.setCursor(0,0);
  lcd.print("LDR:");
  lcd.print(ldrValue);

  lcd.setCursor(0,1);
  lcd.print("Power:");
  lcd.print(power);

  Serial.print("LDR: ");
  Serial.println(ldrValue);

  Serial.print("Motion: ");
  Serial.println(motion);

  Serial.print("Brightness: ");
  Serial.println(brightness);

  Serial.print("Power: ");
  Serial.println(power);

  ThingSpeak.setField(1,ldrValue);
  ThingSpeak.setField(2,motion);
  ThingSpeak.setField(3,brightness);
  ThingSpeak.setField(4,power);

  ThingSpeak.writeFields(channelID,writeAPIKey);

  delay(15000);

}