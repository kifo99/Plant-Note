#include <Arduino.h>
#include <Wire.h>
#include "DHT.h"
#include "ezButton.h"
#include "Adafruit_GFX.h"
#include "Adafruit_SSD1306.h"

#define SETTLE_TIME 50
#define SCREEN_WIDTH 128
#define SCREEN_HIGHT 64

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HIGHT, &Wire, -1);
// Raw ADC thresholds (higher = darker with this wiring). Tune from your own readings.
const int BRIGHT_MAX = 500;
const int LIGHT_MAX = 1500;
const int DIM_MAX = 2800;

// Raw values measured for brightest and darkest conditions, used for the percent
const int RAW_BRIGHTEST = 80;
const int RAW_DARKEST = 3500;

DHT dht(DHT_PIN, DHT_TYPE);
float h, t, hic;
int analogValue;
int csmAnalogValue;
int brightnessPercent;
const char *lightStatus;
unsigned long lastRead = 0;
unsigned long READ_INTERVAL = 2UL * 60UL * 1000UL;
bool readNow = false;
bool isOn = false;
int confirmedLevel;

// ezButton button(BUTTON_PIN);

void readDht();
void readLight();
void printResults();
void readCSM();
void setIsOn();
void setupOLED();

const char *stateName(int level)
{
  return (level == HIGH) ? "ON" : "OFF";
}

void setup()
{
  Serial.begin(9600);
  setupOLED();
  dht.begin();
  analogSetAttenuation(ADC_11db);
  pinMode(LED_PIN, OUTPUT);
  pinMode(SLIDE_SWITCH_PIN, INPUT);
  digitalWrite(LED_PIN, LOW);

  confirmedLevel = digitalRead(SLIDE_SWITCH_PIN);
  e
      display.display();
  isOn = false;

  // button.setDebounceTime(50);
}

void loop()
{
  setIsOn();
  int level = digitalRead(SLIDE_SWITCH_PIN);

  if (level != confirmedLevel)
  {                                        // the pin seems to have changed
    delay(SETTLE_TIME);                    // let the metal bridge settle
    level = digitalRead(SLIDE_SWITCH_PIN); // read the pin a second time

    if (level != confirmedLevel)
    {                         // still different, so the handle really moved
      confirmedLevel = level; // remember the new position
      display.print("Slide switch is now ");
      display.println(stateName(level));
      display.display();
    }
  }
  if (isOn && (readNow || millis() - lastRead >= READ_INTERVAL))
  {
    readNow = false;
    lastRead = millis();
    readLight();
    readDht();
    readCSM();
    printResults();
  }
}

void setupOLED()
{
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C))
  {
    Serial.println(F("SSD1306 allocation failed"));
    for (;;)
      ;
  }
  delay(2000);

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);
  display.setCursor(0, 10);
}

void readDht()
{
  h = dht.readHumidity();
  t = dht.readTemperature();
  hic = dht.computeHeatIndex(t, h, false);
}

void readLight()
{
  analogValue = analogRead(LDR_PIN);

  brightnessPercent = map(analogValue, RAW_BRIGHTEST, RAW_DARKEST, 100, 0);
  brightnessPercent = constrain(brightnessPercent, 0, 100);

  if (analogValue < BRIGHT_MAX)
    lightStatus = "Bright";
  else if (analogValue < LIGHT_MAX)
    lightStatus = "Light";
  else if (analogValue < DIM_MAX)
    lightStatus = "Dim";
  else
    lightStatus = "Dark";
}

void readCSM()
{
  csmAnalogValue = analogRead(CSM_SENSOR_PIN);
}

void setIsOn()
{
  // button.loop();

  // if (button.isReleased())
  // {
  //   isOn = !isOn;
  //   digitalWrite(LED_PIN, isOn ? HIGH : LOW);
  //   readNow = isOn;
  // }
}

void printResults()
{
  display.print(F("Light: "));
  display.print(lightStatus);
  display.print(F(" ("));
  display.print(brightnessPercent);
  display.print(F("%, raw "));
  display.print(analogValue);
  display.print(F(")  "));

  if (isnan(h) || isnan(t) || isnan(hic))
  {
    display.println(F("DHT read failed"));
    return;
  }

  display.print(F("Humidity: "));
  display.print(h);
  display.print(F("%  Temp: "));
  display.print(t);
  display.print(F("°C  Heat index: "));
  display.print(hic);
  display.println(F("°C"));

  display.print(F("Soil condition raw value is: "));
  display.print(csmAnalogValue);
  display.println(F(""));
  display.display();
}
