#define BLYNK_TEMPLATE_ID "TMPL38BH-8U3i"
#define BLYNK_TEMPLATE_NAME "IOT Monitored Smart Incubator "
#define BLYNK_AUTH_TOKEN "pddlphAnq5_5rdBJynvWdTgLbju0e9MS"
//neccessary library includes
#include <DHT.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include <WiFi.h>
#include<WiFiClient.h>
#include <LiquidCrystal_I2C.h>
//blynk log print on serial monitor
#define BLYNK_PRINT Serial //to check the wifi connection
#include<BlynkSimpleEsp32.h>
char ssid[]="Wokwi-GUEST";
char pass[]="";
//pin configuration
#define dhttype DHT22
#define dhtpin 4
#define relay1 19
#define relay2 13
#define ds18pin 16
#define mq2pin 27
#define greenled 17 
#define redled 18
#define buzzerpin 23
//variable initilization
unsigned long readtime = 2000UL;
unsigned long lcd_print;
int lcd_column = 16;
int lcd_row = 2;
int heater_manual_control = 0;
 int fan_manual_control = 0;
//library object creation
DHT dht(dhtpin,dhttype);
LiquidCrystal_I2C lcd(0x27,lcd_column,lcd_row);
OneWire oneWire(ds18pin);
DallasTemperature sensors(&oneWire);
volatile bool smoke = false;

//function signature
void sys_init(void);
void alert(void);
 
int temp_detect(void);
int temp_detect2(void);
int humidity_detect(void);

void alert_off() {
  ledcWriteTone(0, 0);
}
BLYNK_WRITE(V3){
 heater_manual_control = param.asInt(); // Get value (0 or 1)
}
BLYNK_WRITE(V5){
 fan_manual_control = param.asInt(); // Get value (0 or 1)
}

void setup() {
  // put your setup code here, to run once:
   
   sys_init();
   Blynk.begin(BLYNK_AUTH_TOKEN,ssid,pass);
  
   
}

void loop() {
 Blynk.run();
smoke = digitalRead(mq2pin);
//check for the smoke or harmful gas
 if(smoke){
  Blynk.virtualWrite(V2,LOW);
  digitalWrite(redled, LOW);
  digitalWrite(greenled, HIGH);
  alert();
  }else{
  Blynk.virtualWrite(V2,HIGH);
  digitalWrite(redled, HIGH);
  digitalWrite(greenled, LOW);
  }


 int t1= temp_detect();
  int t2=  temp_detect2();
  int h = humidity_detect();
Blynk.virtualWrite(V0,h);
Blynk.virtualWrite(V1,t1);
Blynk.virtualWrite(V4,t2);

//two different sensor used to increase redundancy
  if((t2-t1)>=2)//insure that both the sensor work
  {
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("Sensor failure ");
    alert();
  }
  else  if(t2<36)//checking for the low temperature
    {
   
   digitalWrite(relay2, LOW);//heater is in NC connection low==Active
  
  lcd.setCursor(0,0);
  lcd.print("Low Temperature ");
  lcd.setCursor(0,1);
  lcd.print("Heater ON");
  delay(200);
 } else if(t2>38)//checkin for the high temperature
  {
    lcd.setCursor(0,0);
  lcd.print("High Temperature ");
    alert();

  } 
  
 else if( h<50){
 digitalWrite(relay1, LOW);//fan is in NC connection low==Active
  lcd.setCursor(0,0);
  lcd.print("Low humidity ");
 lcd.setCursor(0,1);
lcd.print("Humiditifier ON");
 alert();
 
}else if (h>60){
  digitalWrite(relay1, HIGH);//fan is in NC connection High==Deactive
  digitalWrite(relay2, LOW);
   lcd.setCursor(0,0);
  lcd.print("Low humidity ");
   lcd.setCursor(0,1);
lcd.print("Heater ON");
  
}else{
  lcd.setCursor(0,0);
  lcd.print("Normal Temperature");
  lcd.setCursor(0,0);
  lcd.print("Normal Humidity");
  digitalWrite(relay1, HIGH);//fan is in NC connection High==Deactive
  digitalWrite(relay2, HIGH);
}
 
if (heater_manual_control == 1) {
  digitalWrite(relay2, LOW);   // Heater ON (NC relay)
} else {
  digitalWrite(relay2, HIGH);  // Heater OFF
}



if (fan_manual_control == 1) {
  digitalWrite(relay1, LOW);   // fan ON (NC relay)
} else {
  digitalWrite(relay1, HIGH);  // fan OFF
}


 }

void sys_init(void){
  Serial.begin(115200);
  Serial.println("Hello, ESP32!");
  dht.begin();
  sensors.begin();
   
  pinMode(mq2pin, INPUT);
  pinMode(greenled, OUTPUT);
  pinMode(redled, OUTPUT);
  lcd.init();
  pinMode(relay1, OUTPUT);
  digitalWrite(relay1, HIGH);
   pinMode(relay2, OUTPUT);
   digitalWrite(relay2, HIGH);
   lcd.backlight();
   pinMode(mq2pin, INPUT_PULLUP);
  
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("IOT MONITORED");
  lcd.setCursor(0,1);
  lcd.print("Smart Incubator");
  delay(200);
 
  lcd.setCursor(0,0);
  lcd.print("Mini Project by:");
  lcd.setCursor(0,1);
  lcd.print("Priyanshu Dubey");
 delay(200);
}

int temp_detect(void){
  

int temp=dht.readTemperature();
if (isnan(temp)) {
  // sensor error handling
  lcd.print("DHT22 error");
}
Blynk.virtualWrite(V1,temp);
return temp;
}
int temp_detect2(void){
sensors.requestTemperatures(); 
int temperatureC = sensors.getTempCByIndex(0);
lcd.clear();
lcd.setCursor(0,0);
lcd.print("Incubator Temp:");
lcd.setCursor(0,1);
lcd.print(temperatureC); 
return temperatureC;
}


int humidity_detect(void){
 int humidity=dht.readHumidity();
 Blynk.virtualWrite(V0,humidity);
  return humidity;
}
void alert(void){
ledcAttach(buzzerpin, 2000,8);
ledcWriteTone(0, 2000);

}
