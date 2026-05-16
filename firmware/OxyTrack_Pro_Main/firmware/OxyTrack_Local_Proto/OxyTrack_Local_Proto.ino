#define BLYNK_TEMPLATE_ID "TMP3WSqPeqkf"
#define BLYNK_TEMPLATE_NAME "Oxitrack"
#define BLYNK_AUTH_TOKEN "CbNEAaUrHB9QZ_RMCxNTxyGO80QeEyYX"

#include <SoftwareSerial.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include <BlynkSimpleEsp32.h>

#define ONE_WIRE_BUS 2
#define RED 19
#define BLUE 18
#define GREEN 23  

SoftwareSerial mySerial(16, 17);
LiquidCrystal_I2C lcd(0x27, 16, 2);
OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);

float ph;   
char ssid[] = "iotdata";
char pass[] = "12345678";
char auth[] = "CbNEAaUrHB9QZ_RMCxNTxyGO80QeEyYX";

void setup() {
  Serial.begin(9600);
  mySerial.begin(9600);
  Blynk.begin(auth, ssid, pass);
  sensors.begin();

  pinMode(RED, OUTPUT);
  pinMode(BLUE, OUTPUT);
  pinMode(GREEN, OUTPUT);
  
  digitalWrite(GREEN, LOW);
  digitalWrite(RED, LOW);
  digitalWrite(BLUE, LOW);
  
  lcd.begin();
  lcd.backlight();
  lcd.clear();
}

void loop() {
  Blynk.run();
  sensors.requestTemperatures();
  float tempC = sensors.getTempCByIndex(0);

  if (mySerial.available()) {
    String data = mySerial.readStringUntil('\n');
    ph = data.substring(3, data.indexOf(',')).toFloat();
    Serial.print("pH = ");
    Serial.println(ph);
  }

  lcd.setCursor(0, 0);
  lcd.print("PH:");
  lcd.print(ph);
  Blynk.virtualWrite(V1, ph);
  lcd.print(" TEM:");
  lcd.print(tempC, 1);
  Blynk.virtualWrite(V0, tempC);

  lcd.setCursor(0, 1);
  if (ph > 9.00) { 
    Blynk.virtualWrite(V2, "Molly, ZibraDanio, TigerBarb, Tiapia, Bluegill");
    lcd.print("Molly, Tiapia  ");
    Blynk.virtualWrite(V3, 19.10);
    digitalWrite(RED, HIGH);
    digitalWrite(GREEN, LOW);
    digitalWrite(BLUE, LOW);
  }
  else if (ph < 5.00) { 
    Blynk.virtualWrite(V2, "shrimp, catfish, platy, rasbora");
    lcd.print("shrimp, catfish");
    Blynk.virtualWrite(V3, 12.80); 
    digitalWrite(GREEN, LOW);
    digitalWrite(BLUE, HIGH);
    digitalWrite(RED, LOW);
  }
  else { 
    Blynk.virtualWrite(V2, "betta, guppy, goldfish, swordtail, oscar");
    lcd.print("betta, guppy   ");
    Blynk.virtualWrite(V3, 0.45);
    digitalWrite(GREEN, HIGH);
    digitalWrite(RED, LOW);
    digitalWrite(BLUE, LOW);
  }
  delay(1000);
}
