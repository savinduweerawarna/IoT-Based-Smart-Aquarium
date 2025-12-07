#define BLYNK_TEMPLATE_ID "TMPL6_j....46"
#define BLYNK_TEMPLATE_NAME "Smart Aquarium"
#define BLYNK_AUTH_TOKEN "5TheH4kyY0..........CB_oWbatn8J4"

#include <WiFi.h>
#include <WiFiManager.h>
#include <BlynkSimpleEsp32.h>
#include <WiFiClientSecure.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include <Wire.h>
#include <BH1750.h>
#include <time.h>

#define SERVO_PWM_FREQUENCY 50    
#define MOSFET_PWM_FREQUENCY 1000 
#define PWM_RESOLUTION 16         
#define PWM_CHANNEL_SERVO 0     
#define PWM_CHANNEL_MOSFET 2  

#define SERVO_PIN 13
#define MOSFET_PIN 26

#define LIGHT_MAX 300 
#define LIGHT_MIN 50  

#define MIN_ANGLE 0        
#define MAX_ANGLE 180      
#define MIN_DUTY 1800      
#define MAX_DUTY 7000  

#define WARMUP_READINGS 50
#define WATER_LEVEL_THRESOLD 2000

int waterLevelReadings = 0;
const char* ssid = "Samsung S23 Ultra";
const char* password = "12345678S";

const int turbidityPin = 34;
const int waterLevelPin = 35;
const int oneWireBus = 14;

const float clearWaterVoltage = 1.55; 
const float murkyWaterVoltage = 1.35;

const float EMA_ALPHA = 0.1;
float emaWaterLevel = 0;

OneWire oneWire(oneWireBus);
DallasTemperature sensors(&oneWire);
BH1750 lightMeter;

time_t nextServoRun = 0;
int servoInterval = 1;  
int numTurns = 1;      

void sendTemperature();
void sendTurbidity();
void waterLevel();
void luxMeter();
void scheduleServoTurns();
void manualServoTurns(int turns);
void syncTime();

void setup() {
  Serial.begin(115200);
  
  sensors.begin();
  Wire.begin();         
  lightMeter.begin();

  Serial.begin(115200);
    WiFi.mode(WIFI_STA); //station mode (act as client)

    WiFiManager wifiManager;

    if (!wifiManager.autoConnect("IOT Smart Aquarium Group 11")) {
        Serial.println("Failed to connect to Wi-Fi, restarting...");
        delay(3000);
        ESP.restart(); //in case of failure to connect to wifi
    }

    Serial.println("\nConnected to Wi-Fi!");
    Serial.print("Local ESP32 IP: ");
    Serial.println(WiFi.localIP());

    Blynk.begin(BLYNK_AUTH_TOKEN, WiFi.SSID().c_str(), WiFi.psk().c_str());

  configTime(19800, 0, "pool.ntp.org", "time.nist.gov");  // +5:30 timezone
  syncTime();

  ledcAttachChannel(MOSFET_PIN, MOSFET_PWM_FREQUENCY, PWM_RESOLUTION, PWM_CHANNEL_MOSFET);
  ledcAttachChannel(SERVO_PIN, SERVO_PWM_FREQUENCY, PWM_RESOLUTION, PWM_CHANNEL_SERVO);
}

void loop() {
  Blynk.run();

  time_t now = time(nullptr);
  static time_t lastUpdate = 0;

  if (now - lastUpdate >= 1) {  
    char timeStr[6];  
    strftime(timeStr, sizeof(timeStr), "%H:%M", localtime(&now));
    Blynk.virtualWrite(V7, timeStr); 
    lastUpdate = now;
  }

  if (now >= nextServoRun && nextServoRun != 0) {
    Serial.println("Scheduled servo turn time reached!");
    manualServoTurns(numTurns);

    nextServoRun = now + (servoInterval * 3600);
    Serial.printf("Next scheduled servo turn in %d hours.\n", servoInterval);
  }

  sendTemperature();
  sendTurbidity();
  waterLevel();
  luxMeter();
  delay(1000);       
}

BLYNK_WRITE(V0) {
  int buttonState = param.asInt();
  Serial.print("Button State: ");
  Serial.println(buttonState);

  if (buttonState == 1) {
    manualServoTurns(numTurns);  
  } else {
    ledcWrite(SERVO_PIN, MIN_DUTY);
  }
}

BLYNK_WRITE(V5) {
  servoInterval = param.asInt();  
  Serial.printf("Servo interval set to %d hours\n", servoInterval);

  time_t now = time(nullptr);
  nextServoRun = now + (servoInterval * 3600); 
}

BLYNK_WRITE(V6) {
  numTurns = param.asInt();
  Serial.printf("Number of turns set to %d\n", numTurns);
}

void sendTemperature() {
  sensors.requestTemperatures();
  float temperatureC = sensors.getTempCByIndex(0);

  if (temperatureC != DEVICE_DISCONNECTED_C) {
    Serial.printf("Temperature: %.2f ºC\n", temperatureC);
    Blynk.virtualWrite(V1, temperatureC);
    if (temperatureC>30 || temperatureC<24)
    {
      Blynk.logEvent("temperature_difference", "Attention... There is a critical temperature difference.");
    }
  } else {
    Serial.println("Error: Could not read temperature data.");
  }
}

void sendTurbidity() {
  int rawValue = analogRead(turbidityPin);
  float voltage = rawValue * (3.3 / 4096.0);

  String status;
  if (voltage > clearWaterVoltage) { //clearWaterVoltage = 1.55;  const float murkyWaterVoltage = 1.35;
    status = "Water is clear.";
  } else if (voltage > murkyWaterVoltage && voltage < clearWaterVoltage) {
    status = "Water is slightly murky.";
  } else if (voltage < murkyWaterVoltage && voltage > 0.5){
    status = "Water is very murky.";
    Blynk.logEvent("need_tank_cleanup", "Attention... Aquarium needs a clean up ");
  }
  else {
    status = "The water level is below the turbity sensor or the tank is empty";
  }

  Serial.printf("Turbidity: %s | Voltage: %.3f V | Raw Value: %d\n", status.c_str(), voltage, rawValue);

  Blynk.virtualWrite(V2, status);
}

void waterLevel() {
  
  String status;
  int rawValue = analogRead(waterLevelPin);
  
  if (emaWaterLevel == 0) {
    emaWaterLevel = rawValue; 
  } else {
    emaWaterLevel = (EMA_ALPHA * rawValue) + ((1 - EMA_ALPHA) * emaWaterLevel);
  }
  
  delay(500);
  waterLevelReadings++;
  Serial.printf("Water Level (EMA Smoothed): %.2f\n", emaWaterLevel);
  Serial.printf("Water level count: %d\n", waterLevelReadings);
  
  
  if (WARMUP_READINGS < waterLevelReadings )
  {
       Serial.printf("inside the loop");
      if (emaWaterLevel<WATER_LEVEL_THRESOLD){
        Serial.printf("Attention... Water Level is LOW.");
        status= "Attention... Water Level is LOW.";
        Blynk.logEvent("water_level", "Attention... Water Level is LOW. ");
        
      }
      else {
        status= "Water Level is stable";
        Serial.printf("Water Level is Stable.");
      }
    Blynk.virtualWrite(V4, status);
  }
}

void luxMeter() {
  time_t now = time(nullptr);  
  struct tm* currentTime = localtime(&now);  

  int currentHour = currentTime->tm_hour;  

  if (currentHour >= 6 && currentHour <20) {
    float lux = lightMeter.readLightLevel();
    Serial.printf("Lux: %.2f\n", lux);
    int mosfetDuty = map(constrain(lux, LIGHT_MIN, LIGHT_MAX), LIGHT_MIN, LIGHT_MAX, 65535, 0);
    ledcWrite(MOSFET_PIN, mosfetDuty);  
    if (lux>=LIGHT_MIN)
    {
      Blynk.virtualWrite(V3, "Light is OFF");
    }
    else 
    {
      Blynk.virtualWrite(V3,"Light is ON");
    }

  } else {
    ledcWrite(MOSFET_PIN, 0);
    Serial.println("Outside operational hours (6:00 AM to 8:00 PM). MOSFET turned off.");
    Blynk.virtualWrite(V3,"Outside operational hours (6:00 AM to 8:00 PM).");
  }
}

void manualServoTurns(int turns) {
  if (turns <= 0) {
    Serial.println("Invalid number of turns. Must be greater than 0.");
    return;
  }

  for (int i = 0; i < turns; i++) {
    Serial.printf("Executing turn %d of %d\n", i + 1, turns);

    for (int angle = MIN_ANGLE; angle <= MAX_ANGLE; angle++) {
      int dutyCycle = map(angle, MIN_ANGLE, MAX_ANGLE, MIN_DUTY, MAX_DUTY);
      ledcWrite(SERVO_PIN, dutyCycle); 
      delay(1); 
    }

    delay(500);

    for (int angle = MAX_ANGLE; angle >= MIN_ANGLE; angle--) {
      int dutyCycle = map(angle, MIN_ANGLE, MAX_ANGLE, MIN_DUTY, MAX_DUTY);
      ledcWrite(SERVO_PIN, dutyCycle);  
      delay(1); 
    }

    delay(500); 
  }

  ledcWrite(SERVO_PIN, MIN_DUTY);
  Serial.println("All turns completed.");
}


void syncTime() {
  time_t now = time(nullptr);
  while (now < 8 * 3600) { 
    delay(500);
    now = time(nullptr);
  }
  Serial.println("Time synchronized!");
}
