#define BLYNK_TEMPLATE_ID "TMPL6pM3uWEr7"
#define BLYNK_TEMPLATE_NAME "Rumah Pintar"
#define BLYNK_AUTH_TOKEN "oBn53oJAsrwP_MYT4er-AVZ0X0dyoMwR"

#include <Servo.h>
#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>
#include <DHT.h>
#define DHTTYPE DHT11

char ssid[] = "AY";
char pass[] = "12345678";

const int LedPin = D0;
const int Servo1Pin = D1;
const int Servo2Pin = D2;
const int BuzzerPin = D3;
const int SuhuPin = D4;
const int GasPin = D5;
const int MagnetPin = D6;
const int HujanPin = D7;
const int MotorPin = D8;
const int CahayaPin = A0;

bool lampuNyala = false;
bool lockState = false;
DHT dhtSensor(SuhuPin, DHTTYPE);
Servo Garasi, Jemuran;

int suhuValue = 0;
int gasValue = 1;
int magnetState = 0;
int hujanState = 1;
int cahayaValue = 1023;

BLYNK_WRITE(V0) {
  int tombolLampu = param.asInt();
  digitalWrite(LedPin, tombolLampu == 1 ? LOW : HIGH);
}

BLYNK_WRITE(V1) {
  lockState = param.asInt();
}

BLYNK_WRITE(V2) {
  int tombolGarasi = param.asInt();
  if (tombolGarasi == 1) {
    Garasi.write(0);
  } else {
    Garasi.write(180);
  }
}

BLYNK_WRITE(V4) {
  int tombolKipas = param.asInt();
  digitalWrite(MotorPin, tombolKipas == 1 ? HIGH : LOW);
}

void monitorSuhu() {
  Blynk.virtualWrite(V3, suhuValue);
}

void kebocoranGas() {
  if (gasValue == 0) {
    tone(BuzzerPin, 3700, 300);
    delay(800); 
  } else {
    noTone(BuzzerPin);
  }
}

void deteksiMaling() {
  if (magnetState == HIGH && lockState == true) {
    tone(BuzzerPin, 4000, 100);
    delay(70);
  } else {
    noTone(BuzzerPin);
  }
}

void jemuranOtomatis() {
  if (hujanState == 1 && cahayaValue < 700) {
    Jemuran.write(180);
  } else {
    Jemuran.write(0);
  }
}

void setup() {
  pinMode(LedPin, OUTPUT);
  pinMode(BuzzerPin, OUTPUT);
  pinMode(MotorPin, OUTPUT);
  pinMode(GasPin, INPUT);  
  pinMode(MagnetPin, INPUT_PULLUP);
  pinMode(HujanPin, INPUT);
  Garasi.attach(Servo1Pin);
  Jemuran.attach(Servo2Pin);
  Garasi.write(180);
  Jemuran.write(0);
  dhtSensor.begin();
  Serial.begin(9600);
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
}

void loop() {
  suhuValue = dhtSensor.readTemperature();
  gasValue = digitalRead(GasPin);
  magnetState = digitalRead(MagnetPin);
  hujanState = digitalRead(HujanPin);
  cahayaValue = analogRead(CahayaPin);

  monitorSuhu();
  kebocoranGas();
  deteksiMaling();
  jemuranOtomatis();

  Blynk.run();
}
