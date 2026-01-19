#include <DHT.h>
#include <LiquidCrystal_I2C.h>
#include <Wire.h>

LiquidCrystal_I2C lcd(0x27,16,2);
#define DHTPIN A3
#define DHTTYPE DHT11
#define MIN_TEMP 10
#define MAX_TEMP 51
DHT dht(DHTPIN, DHTTYPE);

int h;
int t;
int treshold;
bool funWorking = false;
unsigned long lastTimeDisplayed = 0;

const int pinINA = 9;
const int pinINB = 8;

unsigned long startFan(bool displayInfo) {
  digitalWrite(pinINA, HIGH);
  digitalWrite(pinINB, LOW);
  if (displayInfo) {
    lcd.clear();
    lcd.setCursor(2, 0);
    lcd.print("Fan started");
    return millis();
  }
  return 0;
}

unsigned long stopFan(bool displayInfo) {
  digitalWrite(pinINA, LOW);
  digitalWrite(pinINB, LOW);
  if (displayInfo) {
    lcd.clear();
    lcd.setCursor(2, 0);
    lcd.print("Fan stoped");
    return millis();
  }
  return 0;
}

void displayInfo() {
  if (lastTimeDisplayed != 0 && millis() - lastTimeDisplayed >= 2000) {
    lastTimeDisplayed = 0;
    lcd.clear();
  } else if (lastTimeDisplayed != 0) {
    return;
  }
  lcd.setCursor(0, 0);
  lcd.print("Temp:");
  lcd.print(t);
  lcd.print("C |");
  lcd.print(" H:");
  lcd.print(h);
  lcd.print("%");
  lcd.setCursor(1, 1);
  lcd.print("Treshold: ");
  lcd.print(treshold);
  lcd.print(" C");
}

void setup()
{
    Serial.begin(9600);
    Serial.println("Begin");
    dht.begin();
    lcd.init();
    lcd.backlight();
    pinMode(A0, INPUT);
    pinMode(pinINA, OUTPUT);
    pinMode(pinINB, OUTPUT);
    stopFan(false);
}

void loop()
{
    h = dht.readHumidity();
    t = dht.readTemperature();
    treshold = map(analogRead(A0), 0, 1023, MIN_TEMP, MAX_TEMP);

    Serial.print(t);
    Serial.print(" ");
    Serial.println(treshold);

    if (t >= treshold && !funWorking) {
      Serial.println("Fan started");
      lastTimeDisplayed = startFan(true);
      funWorking = true;
    } else if (t < treshold && funWorking) {
      Serial.println("Fan stoped");
      lastTimeDisplayed = stopFan(true);
      funWorking = false;
    }

    displayInfo();

    delay(100); 
}
