

🍼 IoT Monitored Smart Infant Incubator

An ESP32-based Smart Infant Incubator that continuously monitors temperature, humidity, and harmful gases, provides redundant sensing for safety, supports remote monitoring & manual control via Blynk, and triggers local alerts in abnormal conditions.

📌 Features

🌡 Dual Temperature Monitoring (Redundancy)

DHT22 (ambient temperature)

DS18B20 (incubator body temperature)

Detects sensor mismatch and raises alert

💧 Humidity Monitoring & Control

Automatic control of humidifier/fan based on humidity levels

🔥 Temperature Control

Automatic heater control using relay (NC configuration)

☁️ IoT Monitoring (Blynk Cloud)

Live temperature, humidity, gas status

Manual ON/OFF control for heater and fan

🚨 Safety Alerts

Buzzer alert

LED indication

LCD warnings

Gas/smoke detection using MQ-2

📟 LCD Display

Real-time status and alerts on 16×2 I2C LCD

🧠 System Architecture

Controller: ESP32
Connectivity: Wi-Fi (Blynk IoT Platform)
Control Type: Automatic + Manual override

🔌 Hardware Components
Component	Purpose
ESP32	Main controller & Wi-Fi
DHT22	Temperature & Humidity
DS18B20	Redundant temperature sensing
MQ-2 Gas Sensor	Smoke / harmful gas detection
Relay Module (2-channel)	Heater & Fan control
Buzzer	Audible alerts
Green & Red LEDs	Status indication
16×2 I2C LCD	Local display
Heater	Temperature regulation
Fan / Humidifier	Humidity control
📍 Pin Configuration
#define dhtpin 4
#define relay1 19   // Fan / Humidifier
#define relay2 13   // Heater
#define ds18pin 16
#define mq2pin 27
#define greenled 17 
#define redled 18
#define buzzerpin 23


⚠️ Note: Relays are Normally Closed (NC)

LOW → Device ON

HIGH → Device OFF

📱 Blynk Virtual Pins
Virtual Pin	Function
V0	Humidity
V1	Temperature (DHT22)
V2	Gas/Smoke Status
V3	Manual Heater Control
V4	Temperature (DS18B20)
V5	Manual Fan Control
⚙️ Control Logic
🌡 Temperature

Below 36°C → Heater ON

Above 38°C → Alert triggered

Sensor difference ≥ 2°C → Sensor failure alert

💧 Humidity

Below 50% → Humidifier/Fan ON

Above 60% → Heater ON

50–60% → Normal condition

🚨 Gas Detection

MQ-2 detects smoke or harmful gas

Triggers:

Buzzer

Red LED

Blynk alert

🔔 Alert System

Buzzer: PWM-based tone using ESP32 LEDC

Visual: Red/Green LED indication

LCD: Error & warning messages

Cloud: Live alert through Blynk

🛠 Software & Libraries Used

DHT.h

OneWire.h

DallasTemperature.h

LiquidCrystal_I2C.h

WiFi.h

BlynkSimpleEsp32.h

🚀 Setup Instructions

Install required libraries in Arduino IDE

Update Wi-Fi credentials:

char ssid[] = "Wokwi-GUEST";
char pass[] = "";


Configure Blynk Template ID & Auth Token

Upload code to ESP32

Open Blynk app & monitor in real time

📊 System Output

Real-time sensor values on Blynk Dashboard

Local display on LCD

Automatic actuation using relays

Manual override from mobile app

👨‍💻 Author

Priyanshu Dubey
Mini Project – IoT & Embedded Systems

##Simulate this project on https://wokwi.com/projects/454741337814876161

📌 Future Enhancements

Data logging & cloud storage

Mobile notifications (push alerts)

Oxygen level monitoring

AI-based temperature prediction

Camera-based infant monitoring
