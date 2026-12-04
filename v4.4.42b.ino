 /* Changelog
 * 4.4.32 - modificare licente (adaugare developer)
 * daca licenta = developer atunci reconfig eeprom in meniu
 * adaugat functie detectie alte dispozitive compatibile
 * adaugat temp sensor
 * adaugat in setul detectare automata dispozitive
 * adaugat in meniu temperature alarm min si max doar daca este dispozitiv instalat 
 * daca licenta = developer atunci reconfig eeprom in meniu
 * configurare licente
 * scos setare ceas in meniu
 * 
 * 
 * 
 * 
 */

/*TODO
 * - adaugat logo
 * 
*/
#include "RTClib.h"
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
//#include <AnalogMultiButton.h>
#include <MultiButtons.h>
#include <ESP_EEPROM.h>
//#include <time.h>
#include <TimeLib.h>
#include <ESP8266WiFi.h>
//#include <WiFiClient.h>
#include <ESP8266WebServer.h>
#include <DNSServer.h>
#include <WiFiManager.h>
#include <ESP8266HTTPClient.h>
#include <ESP8266httpUpdate.h>
#include <WiFiClient.h>
#include <memory>
#include <WiFiUdp.h>
#include <SoftwareSerial.h>

#define TEMP_SENSOR_ADDRESS 8 // Adresa I2C a modulului TEMP SENSOR
int table[]={0,0,0};
char t[10]={};//empty array where to put the numbers comming from the slave
volatile int Val; // varaible used by the master to sent data to the slave
const long tempcheckinterval = 10000;  // 10 seconds interval
unsigned long prvMillis = 0;
float previousTemp = 0.0;  // Variable to store the previous temperature

#include <NTPClient.h>

//const long utcOffsetInSeconds = 7200;  //  3600 = +1h
const long standardOffset = 7200;  // UTC+2 (2 hours offset)
const long dstOffset = 10800;       // UTC+3 (3 hours offset)

WiFiUDP ntpUDP;
NTPClient timeClient(ntpUDP, "europe.pool.ntp.org");

#define URL_lic "/ardudimmer/"
#define URL_lic_ext ".txt"
#define URL_fw_Version "/ardudimmer/version.4.4w.txt"
//#define URL_fw_Bin "http://webspark.ro/ardudimmer/firmware.bin"
#define URL_fw_Bin "http://webspark.ro/ardudimmer/" + NextFirmwareVer + ".ino.nodemcu.bin"

const String FirmwareVer={"v4.4.42"};
const String NextFirmwareVer={"v4.4.43"};

#define serverUrl "niel.com.ro/wp-admin/admin-ajax.php?action=handle_esp8266_request&mac_address="

unsigned long lastTime = 0;
unsigned long timerDelay = 5000;

char daysOfTheWeek[7][12] = {"Du", "Lu", "Ma", "Mi", "Jo", "Vi", "Sa"};

LiquidCrystal_I2C lcd(0x27, 20, 4);  // Inițializăm cu o adresă implicită

//RTC
RTC_DS1307 rtc;

/*-------------------------------------------*/

const int buzzer = D0; //buzzer to arduino pin 8 
//const int buzzer = D4;  //dev module
int donoise;
int showl;
int showt;
int tempstatus;
int mintemp;
int maxtemp;
int menu = 0;
int subrutine;
 
int ybrightness;
int xbrightness;
int xledState = LOW;
int xfadeDuration = 5000;

int programdelay = 10;   // timp cat trebuie tinut apasat butonul pentru a modifica    programdelay+buttondelay = 100
int storedelay = 1000;    // delay dupa ce se stocheaza datele
int buttondelay = 10;    // timp de asteptare dupa ce se apasa butonul ok

/*--------------Licenta thing----------------*/

byte versiune;
long license;
int payloadlic;
int payloadliclocal;
int wifiautocon;


/*-------------------------------------------*/

unsigned long lastLCDUpdateTime = 0;
long lcdTimeout;
long maxlcdTimeout;

/*--------------Butoane thing----------------*/
int butonID = -1;
int btnPin = A0;


/*
int voltageRanges[][2] = {
  {770,800},
  {500,530},
  {200,230},
  {20,100}
};


*/
/////////// DevBoard ///////////
int voltageRanges[][2] = {
  {1022,1025},
  {953,993},
  {625,665},
  {300,340}
};
/////////// DevBoard ///////////

int btnCount = sizeof(voltageRanges)/sizeof(voltageRanges[0]);

void buttonHandler (MultiButtons *mb, int btnIndex) {
  /*
   * NOTE: you may call method in MultiButtons object by 'mb->theMethod();'
   */
  int btnID = btnIndex + 1;
  Serial.print("Button pressed: ");
  Serial.println(btnID);
  // Actualizează variabila globală
  butonID = btnID;
}
MultiButtons mb(btnPin, btnCount, voltageRanges, buttonHandler, 4095, BTN_TRIGGER_EDGE_PRESS);

/*--------------Butoane thing----------------*/

int statusled = D3;
int Led1 = D5;
int Led2 = D6;
int Led3 = D7;
int Led4 = D8;

/*----------------CLOCK THING----------------*/

const long HOUR = 60 * 60;
const long MINUTE = 60;

int TimeZone;
int minTimeZone = 12;
int maxTimeZone = 12;
int rampTime;
int rampTimeweb = 0;
int maxrampTime;
int maxnightbright = 25;
int backlcdled;
int bledweb;
int led1state;
int led2state;
int led3state;
int led4state;
int maxledstate;
int led1power;
int led2power;
int led3power;
int led4power;

int hourc1on;
int minc1on;
int hourc1off;
int minc1off;
int hourc2on;
int minc2on;
int hourc2off;
int minc2off;
/*----------------CLOCK THING----------------*/

int nightbright = 0; //intensitate luminoasa de noapte
int bufftime = 10;
int checkupg;

byte bcdToDec(byte val)
  {
    return ( (val/16*10) + (val%16) );
  }

int RTCSecond = bcdToDec(Wire.read());
int RTCMinute = bcdToDec(Wire.read());
int RTCHour = bcdToDec(Wire.read() & 0b111111); //24 hour time

//const int TARGET_BRIGHTNESS = (255 * 4) / 4;
//const int TARGET_BRIGHTNESS = 255;
int TARGET_BRIGHTNESS_L1;
int TARGET_BRIGHTNESS_L2;
int TARGET_BRIGHTNESS_L3;
int TARGET_BRIGHTNESS_L4;

float smoothstep(float edge0, float edge1, float x) {
    // Scale, bias and saturate x to 0..1 range
    x = fmin(fmax((x - edge0) / (edge1 - edge0), 0.0), 1.0);
    // Evaluate polynomial
    return x * x * (3 - 2 * x);
}

/////////////////////////// BRIGHTNESS L1 ///////////////////////////

byte brightnessl1(unsigned long time, unsigned long fadeUpStart, unsigned long fadeDownStart) {

 if (time >= fadeUpStart + rampTime*MINUTE  && time <= fadeDownStart)
   return TARGET_BRIGHTNESS_L1;

 // Dawn: fade up the light with smoothstep
    if (time >= fadeUpStart && time <= fadeUpStart + rampTime * MINUTE) {
        unsigned long seconds = time - fadeUpStart;  // Number of seconds into the fade time
        float t = static_cast<float>(seconds) / (rampTime * MINUTE);  // Normalize time to 0..1
        float smooth = smoothstep(0.0, 1.0, t);  // Apply smoothstep function
        return static_cast<byte>(TARGET_BRIGHTNESS_L1 * smooth);
    }

 // Evening: Fade down the light with smoothstep
    if (time >= fadeDownStart && time <= fadeDownStart + rampTime * MINUTE) {
        unsigned long seconds = (fadeDownStart + (rampTime * MINUTE)) - time;  // Number of seconds remaining in the fade time
        float t = static_cast<float>(seconds) / (rampTime * MINUTE);  // Normalize time to 0..1
        float smooth = smoothstep(0.0, 1.0, t);  // Apply smoothstep function
        return static_cast<byte>(TARGET_BRIGHTNESS_L1 * smooth);
    }

 return 0;  // Shouldn't get here
 
}

/////////////////////////// BRIGHTNESS L2 ///////////////////////////

byte brightnessl2(unsigned long time, unsigned long fadeUpStart, unsigned long fadeDownStart) {

 if (time >= fadeUpStart + rampTime*MINUTE  && time <= fadeDownStart)
   return TARGET_BRIGHTNESS_L2;

 // Dawn: fade up the light with smoothstep
    if (time >= fadeUpStart && time <= fadeUpStart + rampTime * MINUTE) {
        unsigned long seconds = time - fadeUpStart;  // Number of seconds into the fade time
        float t = static_cast<float>(seconds) / (rampTime * MINUTE);  // Normalize time to 0..1
        float smooth = smoothstep(0.0, 1.0, t);  // Apply smoothstep function
        return static_cast<byte>(TARGET_BRIGHTNESS_L2 * smooth);
    }

 // Evening: Fade down the light with smoothstep
    if (time >= fadeDownStart && time <= fadeDownStart + rampTime * MINUTE) {
        unsigned long seconds = (fadeDownStart + (rampTime * MINUTE)) - time;  // Number of seconds remaining in the fade time
        float t = static_cast<float>(seconds) / (rampTime * MINUTE);  // Normalize time to 0..1
        float smooth = smoothstep(0.0, 1.0, t);  // Apply smoothstep function
        return static_cast<byte>(TARGET_BRIGHTNESS_L2 * smooth);
    }

 return 0;  // Shouldn't get here
 
}

/////////////////////////// BRIGHTNESS L3 ///////////////////////////

byte brightnessl3(unsigned long time, unsigned long fadeUpStart, unsigned long fadeDownStart) {

 if (time >= fadeUpStart + rampTime*MINUTE  && time <= fadeDownStart)
   return TARGET_BRIGHTNESS_L3;

 // Dawn: fade up the light with smoothstep
    if (time >= fadeUpStart && time <= fadeUpStart + rampTime * MINUTE) {
        unsigned long seconds = time - fadeUpStart;  // Number of seconds into the fade time
        float t = static_cast<float>(seconds) / (rampTime * MINUTE);  // Normalize time to 0..1
        float smooth = smoothstep(0.0, 1.0, t);  // Apply smoothstep function
        return static_cast<byte>(TARGET_BRIGHTNESS_L3 * smooth);
    }

 // Evening: Fade down the light with smoothstep
    if (time >= fadeDownStart && time <= fadeDownStart + rampTime * MINUTE) {
        unsigned long seconds = (fadeDownStart + (rampTime * MINUTE)) - time;  // Number of seconds remaining in the fade time
        float t = static_cast<float>(seconds) / (rampTime * MINUTE);  // Normalize time to 0..1
        float smooth = smoothstep(0.0, 1.0, t);  // Apply smoothstep function
        return static_cast<byte>(TARGET_BRIGHTNESS_L3 * smooth);
    }

 return 0;  // Shouldn't get here
 
}

/////////////////////////// BRIGHTNESS L4 ///////////////////////////

byte brightnessl4(unsigned long time, unsigned long fadeUpStart, unsigned long fadeDownStart) {

 if (time >= fadeUpStart + rampTime*MINUTE  && time <= fadeDownStart)
   return TARGET_BRIGHTNESS_L4;

 // Dawn: fade up the light with smoothstep
    if (time >= fadeUpStart && time <= fadeUpStart + rampTime * MINUTE) {
        unsigned long seconds = time - fadeUpStart;  // Number of seconds into the fade time
        float t = static_cast<float>(seconds) / (rampTime * MINUTE);  // Normalize time to 0..1
        float smooth = smoothstep(0.0, 1.0, t);  // Apply smoothstep function
        return static_cast<byte>(TARGET_BRIGHTNESS_L4 * smooth);
    }

 // Evening: Fade down the light with smoothstep
    if (time >= fadeDownStart && time <= fadeDownStart + rampTime * MINUTE) {
        unsigned long seconds = (fadeDownStart + (rampTime * MINUTE)) - time;  // Number of seconds remaining in the fade time
        float t = static_cast<float>(seconds) / (rampTime * MINUTE);  // Normalize time to 0..1
        float smooth = smoothstep(0.0, 1.0, t);  // Apply smoothstep function
        return static_cast<byte>(TARGET_BRIGHTNESS_L4 * smooth);
    }

 return 0;  // Shouldn't get here
 
}

byte wifi1[8] = {B00000,B00000,B00000,B00000,B00000,B00000,B00000,B00100,};
byte wifi2[8] = {B00000,B00000,B00000,B00000,B00100,B01010,B00000,B00100,};
byte wifi3[8] = {B00000,B01110,B10001,B00000,B00100,B01010,B00000,B00100,};
byte  man1[8] = {B01110,B01110,B00100,B01110,B10101,B00100,B01010,B01010,};

const char* host = "webspark.ro";
const char* host2 = "niel.com.ro";
const int httpPort = 80;

ESP8266WebServer server(80);

void setup () {
  Wire.begin();
  // Detectăm adresa corectă și inițializăm LCD-ul
  if (scanAndInitializeLCD(0x27)) {
    lcd = LiquidCrystal_I2C(0x27, 20, 4);
  } else if (scanAndInitializeLCD(0x3F)) {
    lcd = LiquidCrystal_I2C(0x3F, 20, 4);
  } else {
    Serial.println("Nici o adresa LCD I2C gasita!");
    while (1);  // Stăm în buclă infinită dacă nu găsim nicio adresă
  }

  pinMode(Led1, OUTPUT);
  pinMode(Led2, OUTPUT);
  pinMode(Led3, OUTPUT);
  pinMode(Led4, OUTPUT);
  pinMode(buzzer, OUTPUT); // Set buzzer - pin 8 as an output
  pinMode(statusled, OUTPUT);
  digitalWrite(Led1, LOW);
  digitalWrite(Led2, LOW);
  digitalWrite(Led3, LOW);
  digitalWrite(Led4, LOW);
  digitalWrite(buzzer, LOW);
  digitalWrite(statusled, LOW);
  
  initializeLCD();
  
  Serial.begin(115200);

  EEPROM.begin(512);
  hourc1on = EEPROM.read(10);
  minc1on = EEPROM.read(11);
  hourc1off = EEPROM.read(12);
  minc1off = EEPROM.read(13);
  hourc2on = EEPROM.read(14);
  minc2on = EEPROM.read(15);
  hourc2off = EEPROM.read(16);
  minc2off = EEPROM.read(17);
  backlcdled = EEPROM.read(18);
  donoise = EEPROM.read(19);
  showl = EEPROM.read(20);
  showt = EEPROM.read(23);
  tempstatus = EEPROM.read(55);

  checkupg = EEPROM.read(22);
  led1state = EEPROM.read(41);
  led2state = EEPROM.read(42);
  led3state = EEPROM.read(43);
  led4state = EEPROM.read(44);
  maxledstate = EEPROM.read(45);
  rampTime = EEPROM.read(50);
  maxrampTime = EEPROM.read(51);
  wifiautocon = EEPROM.read(52);
  lcdTimeout = EEPROM.read(53);
  maxlcdTimeout = EEPROM.read(54);
  led1power = EEPROM.read(61);
  led2power = EEPROM.read(62);
  led3power = EEPROM.read(63);
  led4power = EEPROM.read(64);

  TARGET_BRIGHTNESS_L1 = led1power;
  TARGET_BRIGHTNESS_L2 = led2power;
  TARGET_BRIGHTNESS_L3 = led3power;
  TARGET_BRIGHTNESS_L4 = led4power;

  //const long utcOffsetInSeconds = (TimeZone*3600);
   
  lcd.createChar(0, wifi1);
  lcd.createChar(1, wifi2);
  lcd.createChar(2, wifi3);
  lcd.createChar(3, man1);
  

  if (backlcdled == 0)
    {
      lcd.noBacklight();
    }
  else if (backlcdled == 1)
    {
      lcd.backlight();
    }
  
  mb.begin(); // Prepare reading button state
  rtc.begin();
  lcd.init();
  lcd.clear();
  lcd.setCursor(13,0);
  lcd.print(FirmwareVer);
  lcd.setCursor(0,0);
  lcd.print("Kernel.......");

  if (! rtc.begin()) {
    Serial.println("Couldn't find RTC");
    Serial.flush();
    lcd.setCursor(0,1);
    lcd.print("No RTC - resetting !");
    delay(10000);
    ESP.restart();
  }

  if (! rtc.isrunning()) {
    Serial.println("RTC is NOT running, let's set the time!");
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
  }
  
  WiFiManager wifiManager;

  if (WiFi.SSID() != "") {  // Verificăm dacă există un AP predefinit
    Serial.println("xxx - Attempting to connect to saved WiFi...");
    lcd.clear();
    lcd.setCursor(0,1); 
    lcd.print(" Trying to connect! ");  

    // Încercăm să ne conectăm la WiFi
    WiFi.begin();

    // Așteptăm 15 secunde pentru a încerca conectarea
    unsigned long startAttemptTime = millis();
    while (WiFi.status() != WL_CONNECTED && millis() - startAttemptTime < 15000) {
      delay(500);
      Serial.print(".");
    }

  if (WiFi.status() == WL_CONNECTED) {
      Serial.println("\nConnected to WiFi!");
      lcd.setCursor(0,1);
      lcd.print(" Connected to WiFi! ");
      
    } else {
      Serial.println("\nFailed to connect to saved WiFi.");
      lcd.setCursor(0,1);
      lcd.print("  Connect failed !  ");

      // Pornim portalul de configurare WiFiManager
      Serial.println("Starting WiFiManager portal...");
      wifiManager.resetSettings();
      lcd.setCursor(0,2);
      lcd.print("    WiFi portal !   ");
      wifiManager.startConfigPortal("ArduDimmer", "connectme");
      ESP.restart();
    }
  } else {
    // Dacă nu avem un AP predefinit, pornim portalul de configurare WiFiManager
    Serial.println("No WiFi credentials found. Starting WiFiManager portal...");
    wifiManager.resetSettings();
    lcd.setCursor(0,1);   
    lcd.print("    No WiFi AP !    ");
    lcd.setCursor(0,2); 
    lcd.print("    WiFi portal !   ");
    wifiManager.startConfigPortal("ArduDimmer", "connectme");
    ESP.restart();

  }

  lcd.clear();
  lcd.setCursor(13,0);
  lcd.print(FirmwareVer);
  lcd.setCursor(0,0);
  lcd.print("Kernel.......");

  if (wifiautocon == 1)
    {
      //wifiManager.autoConnect();
      while (WiFi.status()!=WL_CONNECTED)
        {
          lcd.setCursor(19, 3);
          lcd.write(byte(0));
          delay(200);
          lcd.setCursor(19, 3);
          lcd.write(byte(1));
          delay(200);
          lcd.setCursor(19, 3);
          lcd.write(byte(2));
          delay(200);
          lcd.setCursor(19, 3);
          lcd.write(byte(1));
          delay(200);
        }
      //lcd.setCursor(0,1);  
      //lcd.print("Booting...........OK");
    }

  else if (wifiautocon == 0)
    {
      WiFi.mode(WIFI_OFF);
    }

  if (checkupg == 1)
    {
      testsensors();
      FirmwareUpdate();
      verificarelicenta();
      //actiunecase56(); //// get ntp on start
      getntp();
      analogWrite(statusled, LOW);
    }

tone(buzzer, 1000); // Send 1KHz sound signal...
delay(50);        // ...for 1 sec
noTone(buzzer);     // Stop sound...
delay(50);        // ...for 1 sec
tone(buzzer, 1000); // Send 1KHz sound signal...
delay(50);        // ...for 1 sec
noTone(buzzer);     // Stop sound...

if (rampTime == 0)
  {
    actiunecase99();
    lcd.setCursor(0,0);
    lcd.print("  Welcome to your   ");
    lcd.setCursor(0,1);
    lcd.print("     ArduDimmer     ");
    lcd.setCursor(0,2);
    lcd.print(FirmwareVer);
    lcd.setCursor(0,3);
    lcd.print("Dev. not configured!");
    delay(2000);
    tone(buzzer, 1000); // Send 1KHz sound signal...
    delay(50);        // ...for 1 sec
    noTone(buzzer);     // Stop sound...
    delay(50);        // ...for 1 sec
    tone(buzzer, 1000); // Send 1KHz sound signal...
    delay(50);        // ...for 1 sec
    noTone(buzzer);     // Stop sound...
    delay(5000);
    ESP.restart();
  }

  server.on("/", [](){
    
      const char* www_username = "admin";
      const char* www_password = "esp8266";
      
      if (!server.authenticate(www_username, www_password)) {
      return server.requestAuthentication();
      }
      
      hourc1on = EEPROM.read(10);
      minc1on = EEPROM.read(11);
      hourc1off = EEPROM.read(12);
      minc1off = EEPROM.read(13);
      hourc2on = EEPROM.read(14);
      minc2on = EEPROM.read(15);
      hourc2off = EEPROM.read(16);
      minc2off = EEPROM.read(17);
      bledweb = EEPROM.read(18);
      donoise = EEPROM.read(19);
      showl = EEPROM.read(20);
      checkupg = EEPROM.read(22);
      led1state = EEPROM.read(41);
      led2state = EEPROM.read(42);
      led3state = EEPROM.read(43);
      led4state = EEPROM.read(44);
      maxledstate = EEPROM.read(45);
      rampTime = EEPROM.read(50);
      maxrampTime = EEPROM.read(51);
      wifiautocon = EEPROM.read(52);
      
      
      char c1on[10];
      char c1off[10];
      char c2on[10];
      char c2off[10];
      
      sprintf(c1on, "%02d:%02d", hourc1on, minc1on);
      sprintf(c1off, "%02d:%02d", hourc1off, minc1off);
      sprintf(c2on, "%02d:%02d", hourc2on, minc2on);
      sprintf(c2off, "%02d:%02d", hourc2off, minc2off);
      
      Serial.print("c1on = ");
      Serial.println(c1on);
      Serial.print("c1off = ");
      Serial.println(c1off);
      Serial.print("c2on = ");
      Serial.println(c2on);
      Serial.print("c2off = ");
      Serial.println(c2off);
      Serial.print("rampTime = ");
      Serial.println(rampTime);
      
      String html = "<html><head><style>body{background-image: url('https://webspark.ro/ardudimmer/bg.png');background-repeat: no-repeat; background-size: 100%; background-position: center;} h1{color: white;text-align: center;} fieldset {background-color: #eeeeee; margin: 0 30% 0 30%;} legend {background-color: gray; color: white; padding: 5px 10px;} input {margin: 5px;}</style></head><center><body>";
      html += "<h1>ArduDimmer v.4.4w<h1>";
      html += "<h3>Config page</h3>";
      html += "<form method='get' action='/p'>";
      html += "<fieldset>";
      html += "<legend>Fade time :</legend>";
      html += "<input type='number' id='rampTimeweb' name='rampTimeweb' min='1' max='30' value='" + String(rampTime) + "'>";
      html += "</fieldset>";
      html += "<br>";
      html += "<fieldset>";
      html += "<legend>Lcd backlight:</legend>";
      html += "<input type='radio' id='bledweb' name='bledweb' value='0'>";
      html += "<label for='bledweb'>No</label>";
      html += "<input type='radio' id='bledweb' name='bledweb' value='1'>";
      html += "<label for='bledweb'>Yes</label>";
      html += "<input type='radio' id='bledweb' name='bledweb' value='2'>";
      html += "<label for='bledweb'>Auto</label>";
      html += "</fieldset>";
      html += "<br>";
      html += "<fieldset>";
      html += "<legend>Select 1'st sunrise time: </legend>";
      html += "<input type='time' name='c1onweb' value='" + String(c1on) + "'>";
      html += "</fieldset>";
      html += "<br>";
      html += "<fieldset>";
      html += "<legend>Select 1'st sunset time: </legend>";
      html += "<input type='time' name='c1offweb' value='" + String(c1off) + "'>";
      html += "</fieldset>";
      html += "<br>";
      html += "<fieldset>";
      html += "<legend>Select 2'nd sunrise time: </legend>";
      html += "<input type='time' name='c2onweb' value='" + String(c2on) + "'>";
      html += "</fieldset>";
      html += "<br>";
      html += "<fieldset>";
      html += "<legend>Select 2'nd sunset time: </legend>";
      html += "<input type='time' name='c2offweb' value='" + String(c2off) + "'>";
      html += "</fieldset>";
      html += "<br>";
      html += "<fieldset>";
      html += "<legend>User & Pass</legend>";
      html += "<input type='text' name='www_username' value='" + String(www_username) + "'>";
      html += "<input type='text' name='www_password' value='" + String(www_password) + "'>";
      html += "</fieldset>";
      html += "<br>";
      html += "<br><br><br>";
      html += "<input type='submit' value='Submit'>";
      html += "</form>";
      html += "</body></center></html>";
  
      server.send(200, "text/html", html);

    });
  
  server.on("/p", handleForm); //form action is handled here

  //server.on("/p", [](){});
   
  server.begin();
  Serial.println(" ------ ");
  Serial.print("MAC = ");
  Serial.println(WiFi.macAddress());
  lastLCDUpdateTime = millis();
}

void handleForm() {
  
 String rampTimeweb = server.arg("rampTimeweb");
 String bledweb = server.arg("bledweb");
 String c1onweb = server.arg("c1onweb");
 String c1offweb = server.arg("c1offweb");
 String c2onweb = server.arg("c2onweb");
 String c2offweb = server.arg("c2offweb");

 char c1on[10];
 char c1off[10];
 char c2on[10];
 char c2off[10];

 Serial.println();
 Serial.print("WebServer inputs !");
 Serial.print("c1on = ");
 Serial.println(c1on);
 Serial.print("c1off = ");
 Serial.println(c1off);
 Serial.print("c2on = ");
 Serial.println(c2on);
 Serial.print("c2off = ");
 Serial.println(c2off);
 Serial.print("rampTimeweb = ");
 Serial.println(rampTimeweb);
 Serial.print("bledweb = ");
 Serial.println(bledweb);

 String hourc1onweb = c1onweb.substring(0, 2);
 String minc1onweb = c1onweb.substring(3, 5);
 String hourc1offweb = c1offweb.substring(0, 2);
 String minc1offweb = c1offweb.substring(3, 5);
 String hourc2onweb = c2onweb.substring(0, 2);
 String minc2onweb = c2onweb.substring(3, 5);
 String hourc2offweb = c2offweb.substring(0, 2);
 String minc2offweb = c2offweb.substring(3, 5);

 Serial.print("hourc1onweb = ");
 Serial.println(hourc1onweb);
 Serial.print("minc1onweb = ");
 Serial.println(minc1onweb);
 Serial.print("hourc1offweb = ");
 Serial.println(hourc1offweb);
 Serial.print("minc1offweb = ");
 Serial.println(minc1offweb);
 Serial.print("hourc2onweb = ");
 Serial.println(hourc2onweb);
 Serial.print("minc2onweb = ");
 Serial.println(minc2onweb);
 Serial.print("hourc2offweb = ");
 Serial.println(hourc2offweb);
 Serial.print("minc2offweb = ");
 Serial.println(minc2offweb);

 EEPROM.begin(512);
 EEPROM.write(10, hourc1onweb.toInt()); //hourc1on
 EEPROM.write(11, minc1onweb.toInt()); //minc1on
 EEPROM.write(12, hourc1offweb.toInt()); //hourc1off
 EEPROM.write(13, minc1offweb.toInt()); //minc1off
 EEPROM.write(14, hourc2onweb.toInt()); //hourc2on
 EEPROM.write(15, minc2onweb.toInt()); //minc2on
 EEPROM.write(16, hourc2offweb.toInt()); //hourc2off
 EEPROM.write(17, minc2offweb.toInt()); //minc2off
 EEPROM.write(50, rampTimeweb.toInt()); 
 EEPROM.write(18, bledweb.toInt());
 
 EEPROM.commit();
 
 String html = "<html><head><style>body {background-color: lightblue;}h1 {color: white;text-align: center;}</style></head><center><body>";
 html += "<h1>ArduDimmer v.4.4w<h1>";
 html += "<h3>Config page</h3>";
 html += "<br><br><br><br>";
 html += "<h1>Settings updated !</h1>";
 html += "<br><br><br><br>";
 html += "<button onclick='history.back()'>Go Back</button>";
 html += "</body></center></html>";
 storebuzzeeprom();
 server.send(200, "text/html", html);
 Serial.println("Done !");
}

void loop()
{   
  subrutine = 0;
  mb.loop();
  switch (menu) {
////////////////////////////////////////////////////////////////////////////////////////////////////////    
    case 0:
      if (butonID==4)
          {
            butonID = -1;
            menu = 5;
            break;
          }
      else if (butonID==3)
          {
            butonID = -1;
            lcd.backlight();
            if (xledState == LOW) {
              lcd.setCursor(0,0);
              lcd.print("                    ");
              lcd.setCursor(0,1);
              lcd.print("*     Lights on    *");
              lcd.setCursor(0,2);
              lcd.print("                    ");
              lcd.setCursor(0,3);
              lcd.print("                    ");          
              for (int xbrightness = ybrightness; xbrightness <= 255; xbrightness += 5) {
                analogWrite(Led1, xbrightness);
                analogWrite(Led2, xbrightness);
                analogWrite(Led3, xbrightness);
                analogWrite(Led4, xbrightness);
                delay(xfadeDuration / 51);  // 51 pasi pentru a ajunge de la 0 la 255
              }
              xledState = HIGH;
              menu = 1;
            } else {
              lcd.setCursor(0,0);
              lcd.print("                    ");
              lcd.setCursor(0,1);
              lcd.print("*    Lights off    *");
              lcd.setCursor(0,2);
              lcd.print("                    ");
              lcd.setCursor(0,3);
              lcd.print("                    ");
              for (int xbrightness = 255; xbrightness >= ybrightness; xbrightness -= 5) {
                analogWrite(Led1, xbrightness);
                analogWrite(Led2, xbrightness);
                analogWrite(Led3, xbrightness);
                analogWrite(Led4, xbrightness);
                delay(xfadeDuration / 51);
              }
              xledState = LOW;
              lcd.noBacklight();
              menu = 1;
            }
            break;
          }
      butonID = -1;
      ceas();
      temprequest();
      break;
////////////////////////////////////////////////////////////////////////////////////////////////////////
    case 1:
        if (butonID==3)
          {
            butonID = -1;
            lcd.backlight();
            if (xledState == LOW) {
              lcd.setCursor(0,0);
              lcd.print("                    ");
              lcd.setCursor(0,1);
              lcd.print("*     Lights on    *");
              lcd.setCursor(0,2);
              lcd.print("                    ");
              lcd.setCursor(0,3);
              lcd.print("                    ");
              for (int xbrightness = 0; xbrightness <= 255; xbrightness += 5) {
                analogWrite(Led1, xbrightness);
                analogWrite(Led2, xbrightness);
                analogWrite(Led3, xbrightness);
                analogWrite(Led4, xbrightness);
                delay(xfadeDuration / 51);  // 51 pasi pentru a ajunge de la 0 la 255
              }
              xledState = HIGH;
              lcd.clear();
              menu = 0;
            } else {
              lcd.setCursor(0,0);
              lcd.print("                    ");
              lcd.setCursor(0,1);
              lcd.print("*    Lights off    *");
              lcd.setCursor(0,2);
              lcd.print("                    ");
              lcd.setCursor(0,3);
              lcd.print("                    ");
              for (int xbrightness = 255; xbrightness >= 0; xbrightness -= 5) {
                analogWrite(Led1, xbrightness);
                analogWrite(Led2, xbrightness);
                analogWrite(Led3, xbrightness);
                analogWrite(Led4, xbrightness);
                delay(xfadeDuration / 51);
              }
              xledState = LOW;
              lcd.clear();
              lcd.noBacklight();
              menu = 0;
            }
          }
        break;
////////////////////////////////////////////////////////////////////////////////////////////////////////
    case 5:
        if (butonID==4)
          {
            butonID = -1;
            lcd.clear();
            menu = 0;                          
            break;
          }
        if (butonID==2)
          {
            butonID = -1;
            menu = 40;
          }
        if (butonID==1)
          {
            butonID = -1;
            menu = 95;
          }
        if (butonID==3)
          {
            butonID = -1;
            menu = 10;
          }
        afcase5();
      break;
////////////////////////////////////////////////////////////////////////////////////////////////////////    
    case 10:
        if (butonID==4)
          {
            butonID = -1;
            menu = 5;
            break;
          }
        if (butonID==2)
          {
            butonID = -1;
            menu = 11;
          }
        if (butonID==1)
          {
            butonID = -1;
            menu = 35;
          }
        if (butonID==3)
          {
            mb.loop();
            butonID = -1;
            subrutine = 1;    
            actiunecase10();
          }
      afcase10();
      break;
////////////////////////////////////////////////////////////////////////////////////////////////////////    
    case 11:
        if (butonID==4)
          {
            butonID = -1;
            menu = 5;
            break;
          }
        if (butonID==2)
          {
            butonID = -1;
            menu = 15;
          }
        if (butonID==1)
          {
            butonID = -1;
            menu = 10;
          }
        if (butonID==3)
          {
            butonID = -1;
            mb.loop();
            subrutine = 1;    
            actiunecase11();
          }
      afcase11();
      break;
////////////////////////////////////////////////////////////////////////////////////////////////////////      
      case 15:
        if (butonID==4)
          {
            butonID = -1;
            lcd.clear();
            menu = 5;
            break;
          }
        if (butonID==2)
          {
            butonID = -1;
            menu = 100;
          }
        if (butonID==1)
          {
            butonID = -1;
            menu = 11;
          }
        if (butonID==3)
          {
            butonID = -1;
            actiunecase15();
            menu = 16;
            break;
          }
      afcase15();
      break;
////////////////////////////////////////////////////////////////////////////////////////////////////////      
      case 16:
        if (butonID==4)
          {
            butonID = -1;
            lcd.clear();
            menu = 5;
            break;
          }
        if (butonID==2)
          {
            butonID = -1;
            menu = 17;
          }
        if (butonID==1)
          {
            butonID = -1;
            menu = 19;
          }
        if (butonID==3)
          {
            butonID = -1;
            subrutine = 1;
            actiunecase16();
          }
      afcase16();
      break;  
////////////////////////////////////////////////////////////////////////////////////////////////////////      
      case 17:
        if (butonID==4)
          {
            butonID = -1;
            lcd.clear();
            menu = 5;
            break;
          }
        if (butonID==2)
          {
            butonID = -1;
            menu = 18;
          }
        if (butonID==1)
          {
            butonID = -1;
            menu = 16;
          }
        if (butonID==3)
          {
            butonID = -1;
            subrutine = 1;
            actiunecase17();
          }
      afcase17();
      break;
////////////////////////////////////////////////////////////////////////////////////////////////////////      
      case 18:
        if (butonID==4)
          {
            butonID = -1;
            lcd.clear();
            menu = 5;
            break;
          }
        if (butonID==2)
          {
            butonID = -1;
            menu = 19;

          }
        if (butonID==1)
          {
            butonID = -1;
            menu = 17;
          }
        if (butonID==3)
          {
            butonID = -1;
            subrutine = 1;
            actiunecase18();
          }
      afcase18();
      break;
////////////////////////////////////////////////////////////////////////////////////////////////////////      
      case 19:
        if (butonID==4)
          {
            butonID = -1;
            lcd.clear();
            menu = 5;
            break;
          }
        if (butonID==2)
          {
            butonID = -1;
            menu = 16;
          }
        if (butonID==1)
          {
            butonID = -1;
            menu = 18;
          }
        if (butonID==3)
          {
            butonID = -1;
            subrutine = 1;
            actiunecase19();
          }
      afcase19();
      break;
////////////////////////////////////////////////////////////////////////////////////////////////////////
      case 20:
        if (butonID==4)
          {
            butonID = -1;
            menu = 5;
            break;
          }
        if (butonID==2)
          {
            butonID = -1;
            menu = 25;
          }
        if (butonID==1)
          {
            butonID = -1;
            menu = 100;
          }
        if (butonID==3)
          {
            butonID = -1;
            afcase21();
            actiunecase21();
          }
      afcase20();
      break; 
////////////////////////////////////////////////////////////////////////////////////////////////////////
      case 21:
        if (butonID==4)
          {
            butonID = -1;
            menu = 5;
            break;
          }
        if (butonID==2)
          {
            butonID = -1;
            menu = 22;
          }
        if (butonID==1)
          {
            butonID = -1;
            menu = 22;
          }
        if (butonID==3)
          {
            butonID = -1;
            afcase22();
            actiunecase22();
          }
      afcase21();
      break;
////////////////////////////////////////////////////////////////////////////////////////////////////////
      case 22:
        if (butonID==4)
          {
            butonID = -1;
            menu = 5;
            break;
          }
        if (butonID==2)
          {
            butonID = -1;
            menu = 21;
          }
        if (butonID==1)
          {
            butonID = -1;
            menu = 21;
          }
        if (butonID==3)
          {
            butonID = -1;
            actiunecase22();
          }
      afcase22();
      break; 
////////////////////////////////////////////////////////////////////////////////////////////////////////
      case 25:
        if (butonID==4)
          {
            butonID = -1;
            menu = 5;
            break;
          }
        if (butonID==2)
          {
            butonID = -1;
            menu = 30;
          }
        if (butonID==1)
          {
            butonID = -1;
            menu = 20;
          }
        if (butonID==3)
          {
            butonID = -1;
            afcase26();
            actiunecase26();
          }
      afcase25();
      break;    
////////////////////////////////////////////////////////////////////////////////////////////////////////
      case 26:
        if (butonID==4)
          {
            butonID = -1;
            menu = 5;
            break;
          }
        if (butonID==2)
          {
            butonID = -1;
            menu = 27;
          }
        if (butonID==1)
          {
            butonID = -1;
            menu = 27;
          }
        if (butonID==3)
          {
            butonID = -1;
            actiunecase26();
          }
      afcase26();
      break;
////////////////////////////////////////////////////////////////////////////////////////////////////////
      case 27:
        if (butonID==4)
          {
            butonID = -1;
            menu = 5;
            break;
          }
        if (butonID==2)
          {
            butonID = -1;
            menu = 26;
          }
        if (butonID==1)
          {
            butonID = -1;
            menu = 26;
          }
        if (butonID==3)
          {
            butonID = -1;
            actiunecase27();
          }
      afcase27();
      break; 
//////////////////////////////////////////////////////////////////////////////////////////////////////// 
      case 30:
        if (butonID==4)
          {
            butonID = -1;
            menu = 5;
            break;
          }
        if (butonID==2)
          {
            butonID = -1;
            menu = 35;
          }
        if (butonID==1)
          {
            butonID = -1;
            menu = 25;
          }
        if (butonID==3)
          {
            butonID = -1;
            afcase31();
            actiunecase31();
          }
      afcase30();
      break;
//////////////////////////////////////////////////////////////////////////////////////////////////////// 
      case 31:
        if (butonID==4)
          {
            butonID = -1;
            menu = 5;
            break;
          }
        if (butonID==2)
          {
            butonID = -1;
            menu = 32;
          }
        if (butonID==1)
          {
            butonID = -1;
            menu = 32;
          }
        if (butonID==3)
          {
            butonID = -1;
            actiunecase31();
          }
      afcase31();
      break; 
//////////////////////////////////////////////////////////////////////////////////////////////////////// 
      case 32:
        if (butonID==4)
          {
            butonID = -1;
            menu = 5;
            break;
          }
        if (butonID==2)
          {
            butonID = -1;
            menu = 31;
          }
        if (butonID==1)
          {
            butonID = -1;
            menu = 31;
          }
        if (butonID==3)
          {
            butonID = -1;
            actiunecase32();
          }
      afcase32();
      break;  
////////////////////////////////////////////////////////////////////////////////////////////////////////
      case 35:
        if (butonID==4)
          {
            butonID = -1;
            menu = 5;
            break;
          }
        if (butonID==2)
          {
            butonID = -1;
            menu = 10;
          }
        if (butonID==1)
          {
            butonID = -1;
            menu = 30;
          }
        if (butonID==3)
          {
            butonID = -1;
            afcase36();
            actiunecase36();
          }
      afcase35();
      break;    
////////////////////////////////////////////////////////////////////////////////////////////////////////
      case 36:
        if (butonID==4)
          {
            butonID = -1;
            menu = 5;
            break;
          }
        if (butonID==2)
          {
            butonID = -1;
            menu = 37;
          }
        if (butonID==1)
          {
            butonID = -1;
            menu = 37;
          }
        if (butonID==3)
          {
            butonID = -1;
            actiunecase36();
          }
      afcase36();
      break;
////////////////////////////////////////////////////////////////////////////////////////////////////////
      case 37:
        if (butonID==4)
          {
            butonID = -1;
            menu = 5;
            break;
          }
        if (butonID==2)
          {
            butonID = -1;
            menu = 36;
          }
        if (butonID==1)
          {
            butonID = -1;
            menu = 36;
          }
        if (butonID==3)
          {
            butonID = -1;
            actiunecase37();
          }
      afcase37();
      break; 
//////////////////////////////////////////////////////////////////////////////////////////////////////// 
      case 40:
        if (butonID==4)
          {
            butonID = -1;
            lcd.clear();
            menu = 0;
            break;
          }
        if (butonID==2)
          {
            butonID = -1;
            menu = 55;
          }
        if (butonID==1)
          {
            butonID = -1;
            menu = 5;
          }
        if (butonID==3)
          {
            butonID = -1;
            menu = 47;
          }
      afcase45();
      break;    
//////////////////////////////////////////////////////////////////////////////////////////////////////// 
      case 45:
        if (butonID==4)
          {
            butonID = -1;
            menu = 40;
            break;
          }
        if (butonID==2)
          {
            butonID = -1;
            menu = 50;
          }
        if (butonID==1)
          {
            butonID = -1;
            menu = 50;
          }
        if (butonID==3)
          {
            butonID = -1;
            actiunecase45();
          }
      afcase45();
      break;
      //////////////////////////////////////////////////////////////////////////////////////////////////////// 
      case 47:
        if (butonID==4)
          {
            butonID = -1;
            menu = 40;
            break;
          }
        if (butonID==2)
          {
            butonID = -1;
            menu = 50;
          }
        if (butonID==1)
          {
            butonID = -1;
            menu = 50;
          }
        if (butonID==3)
          {
            butonID = -1;
            actiunecase45();
          }
      afcase47();
      break;   
////////////////////////////////////////////////////////////////////////////////////////////////////////
      case 50:
        if (butonID==4)
          {
            butonID = -1;
            menu = 40;
            break;
          }
        if (butonID==2)
          {
            butonID = -1;
            menu = 47;
          }
        if (butonID==1)
          {
            butonID = -1;
            menu = 47;
          }
        if (butonID==3)
          {
            butonID = -1;
            actiunecase50();
          }
      afcase50();
      break;    
////////////////////////////////////////////////////////////////////////////////////////////////////////
      case 55:
        if (butonID==4)
          {
            butonID = -1;
            lcd.clear();
            menu = 0;
            break;
          }
        if (butonID==2)
          {
            butonID = -1;
            menu = 70;
          }
        if (butonID==1)
          {
            butonID = -1;
            menu = 40;
          }
        if (butonID==3)
          {
            butonID = -1;
            menu = 56;
          }
      afcase55();
      break;    
////////////////////////////////////////////////////////////////////////////////////////////////////////
      case 56:
        if (butonID==4)
          {
            butonID = -1;
            menu = 55;
            break;
          }
        if (butonID==2)
          {
            butonID = -1;
            menu = 56;
          }
        if (butonID==1)
          {
            butonID = -1;
            menu = 56;
          }
        if (butonID==3)
          {
            butonID = -1;
            getntp2();
          }
      afcase56();
      break;  
////////////////////////////////////////////////////////////////////////////////////////////////////////
      case 60:
        if (butonID==4)
          {
            butonID = -1;
            menu = 55;
            break;
          }
        if (butonID==2)
          {
            butonID = -1;
            menu = 61;
          }
        if (butonID==1)
          {
            butonID = -1;
            menu = 56;
          }
        if (butonID==3)
          {
            butonID = -1;
            actiunecase60();
          }
      afcase60();
      break;    
////////////////////////////////////////////////////////////////////////////////////////////////////////
      case 61:
        if (butonID==4)
          {
            butonID = -1;
            menu = 55;
            break;
          }
        if (butonID==2)
          {
            butonID = -1;
            menu = 62;
          }
        if (butonID==1)
          {
            butonID = -1;
            menu = 60;
          }
        if (butonID==3)
          {
            butonID = -1;
            actiunecase61();
          }
      afcase61();
      break;    
////////////////////////////////////////////////////////////////////////////////////////////////////////
      case 62:
        if (butonID==4)
          {
            butonID = -1;
            menu = 55;
            break;
          }
        if (butonID==2)
          {
            butonID = -1;
            menu = 63;
          }
        if (butonID==1)
          {
            butonID = -1;
            menu = 61;
          }
        if (butonID==3)
          {
            butonID = -1;
            actiunecase62();
          }
      afcase62();
      break;    
////////////////////////////////////////////////////////////////////////////////////////////////////////
      case 63:
        if (butonID==4)
          {
            butonID = -1;
            menu = 55;
            break;
          }
        if (butonID==2)
          {
            butonID = -1;
            menu = 64;
          }
        if (butonID==1)
          {
            butonID = -1;
            menu = 62;
          }
        if (butonID==3)
          {
            butonID = -1;
            actiunecase63();
          }
      afcase63();
      break;    
////////////////////////////////////////////////////////////////////////////////////////////////////////
      case 64:
        if (butonID==4)
          {
            butonID = -1;
            menu = 55;
            break;
          }
        if (butonID==2)
          {
            butonID = -1;
            menu = 56;
          }
        if (butonID==1)
          {
            butonID = -1;
            menu = 63;
          }
        if (butonID==3)
          {
            butonID = -1;
            actiunecase64();
          }
      afcase64();
      break;
////////////////////////////////////////////////////////////////////////////////////////////////////////
      case 70:
        if (butonID==4)
          {
            butonID = -1;
            lcd.clear();
            menu = 0;
            break;
          }
        if (butonID==2)
          {
            butonID = -1;
            menu = 90;
          }
        if (butonID==1)
          {
            butonID = -1;
            menu = 55;
          }
        if (butonID==3)
          {
            butonID = -1;
            menu = 71;
          }
      afcase70();
      break;  
////////////////////////////////////////////////////////////////////////////////////////////////////////
      case 71:
        if (butonID==4)
          {
            butonID = -1;
            lcd.clear();
            menu = 70;
            break;
          }
        if (butonID==2)
          {
            butonID = -1;
            menu = 76;
          }
        if (butonID==1)
          {
            butonID = -1;
            if (wifiautocon == 1)
              {
                butonID = -1;
                menu = 75;
              }
            else
              {
                butonID = -1;
                menu = 78;
              }
            
          }
        if (butonID==3)
          {
            butonID = -1;
            actiunecase71();
          }
      afcase71();
      break;   
////////////////////////////////////////////////////////////////////////////////////////////////////////
      case 72:
        if (butonID==4)
          {
            butonID = -1;
            lcd.clear();
            menu = 70;
            break;
          }
        if (butonID==2)
          {
            butonID = -1;
            menu = 73;
          }
        if (butonID==1)
          {
            butonID = -1;
            menu = 77;
          }
        if (butonID==3)
          {
            butonID = -1;
            actiunecase72();
          }
      afcase72();
      break;
////////////////////////////////////////////////////////////////////////////////////////////////////////
      case 73:
        if (butonID==4)
          {
            butonID = -1;
            lcd.clear();
            menu = 70;
            break;
          }
        if (butonID==2)
          {
            butonID = -1;
            if (tempstatus == 1)
              {
                butonID = -1;
                menu = 78;
              }
            else
              {
                butonID = -1;
                menu = 74;
              }
          }
        if (butonID==1)
          {
            butonID = -1;
            menu = 72;
          }
        if (butonID==3)
          {
            butonID = -1;
            actiunecase73();
          }
      afcase73();
      break;
////////////////////////////////////////////////////////////////////////////////////////////////////////
      case 74:
        if (butonID==4)
          {
            butonID = -1;
            lcd.clear();
            menu = 70;
            break;
          }
        if (butonID==2)
          {
            butonID = -1;
            menu = 75;
          }
        if (butonID==1)
          {
            butonID = -1;
            if (tempstatus == 1)
              {
                butonID = -1;
                menu = 79;
              }
            else
              {
                butonID = -1;
                menu = 73;
              }
          }
        if (butonID==3)
          {
            butonID = -1;
            actiunecase74();
          }
      afcase74();
      break;
////////////////////////////////////////////////////////////////////////////////////////////////////////
      case 75:
        if (butonID==4)
          {
            butonID = -1;
            lcd.clear();
            menu = 70;
            break;
          }
        if (butonID==2)
          {
            butonID = -1;
            menu = 71;
          }
        if (butonID==1)
          {
            butonID = -1;
            menu = 74;
          }
        if (butonID==3)
          {
            butonID = -1;
            FirmwareUpdate();
          }
      afcase75();
      break;
////////////////////////////////////////////////////////////////////////////////////////////////////////
      case 76:
        if (butonID==4)
          {
            butonID = -1;
            lcd.clear();
            menu = 70;
            break;
          }
        if (butonID==2)
          {
            butonID = -1;
            menu = 77;
          }
        if (butonID==1)
          {
            butonID = -1;
            menu = 71;
          }
        if (butonID==3)
          {
            butonID = -1;
            actiunecase76();
          }
      afcase76();
      break;
////////////////////////////////////////////////////////////////////////////////////////////////////////
      case 77:
        if (butonID==4)
          {
            butonID = -1;
            lcd.clear();
            menu = 70;
            break;
          }
        if (butonID==2)
          {
            butonID = -1;
            menu = 72;
          }
        if (butonID==1)
          {
            butonID = -1;
            menu = 76;
          }
        if (butonID==3)
          {
            butonID = -1;
            actiunecase77();
          }
      afcase77();
      break;
////////////////////////////////////////////////////////////////////////////////////////////////////////
      case 78:
        if (butonID==4)
          {
            butonID = -1;
            lcd.clear();
            menu = 70;
            break;
          }
        if (butonID==2)
          {
            butonID = -1;
            menu = 79;
          }
        if (butonID==1)
          {
            butonID = -1;
            menu = 73;
          }
        if (butonID==3)
          {
            butonID = -1;
            actiunecase78();
          }
      afcase78();
      break;
////////////////////////////////////////////////////////////////////////////////////////////////////////
      case 79:
        if (butonID==4)
          {
            butonID = -1;
            lcd.clear();
            menu = 70;
            break;
          }
        if (butonID==2)
          {
            if (wifiautocon == 1)
              {
                butonID = -1;
                menu = 74;
              }
            else
              {
                butonID = -1;
                menu = 71;
              }
          }
        if (butonID==1)
          {
            butonID = -1;
            menu = 78;
          }
        if (butonID==3)
          {
            butonID = -1;
            actiunecase79();
          }
      afcase79();
      break;
////////////////////////////////////////////////////////////////////////////////////////////////////////
      case 90:
        if (butonID==4)
          {
            butonID = -1;
            lcd.clear();
            menu = 0;
            break;
          }
        if (butonID==2)
          {
            butonID = -1;
            menu = 95;
          }
        if (butonID==1)
          {
            butonID = -1;
            menu = 70;
          }
        if (butonID==3)
          {
            butonID = -1;
            menu = 91;
          }
      afcase90();
      break;
////////////////////////////////////////////////////////////////////////////////////////////////////////
      case 91:
        payloadliclocal = EEPROM.read(205);
        if (butonID==4)
          {
            butonID = -1;
            lcd.clear();
            menu = 90;
            break;
          }
        if (butonID==2)
          {
            butonID = -1;
                if(payloadliclocal == 3)   //EEPROM.write(205, 3);
                  {
                     butonID = -1;
                     menu = 92;
                  }
                     else
                  {
                     butonID = -1;
                     menu = 91;
                  }
          }
        if (butonID==1)
          {
            butonID = -1;
                if(payloadliclocal == 3)
                  {
                     butonID = -1;
                     menu = 92;
                  }
                     else
                  {
                     butonID = -1;
                     menu = 91;
                  }
          }
        if (butonID==3)
          {
            butonID = -1;
            actiunecase91();
          }
      afcase91();
      break;        
////////////////////////////////////////////////////////////////////////////////////////////////////////
      case 92:
        if (butonID==4)
          {
            butonID = -1;
            lcd.clear();
            menu = 90;
            break;
          }
        if (butonID==2)
          {
            butonID = -1;
            menu = 91;
          }
        if (butonID==1)
          {
            butonID = -1;
            menu = 91;
          }
        if (butonID==3)
          {
            butonID = -1;
            refacereeeprom();
          }
      afcase92();
      break;       
////////////////////////////////////////////////////////////////////////////////////////////////////////
      case 95:
        if (butonID==4)
          {
            butonID = -1;
            lcd.clear();
            menu = 0;
            break;
          }
        if (butonID==2)
          {
            butonID = -1;
            menu = 96;
          }
        if (butonID==1)
          {
            butonID = -1;
            menu = 90;
          }
        if (butonID==3)
          {
            butonID = -1;
            actiunecase95();
          }
      afcase95();
      break;    
////////////////////////////////////////////////////////////////////////////////////////////////////////
      case 100:
        if (butonID==4)
          {
            butonID = -1;
            lcd.clear();
            menu = 0;
            break;
          }
        if (butonID==2)
          {
            butonID = -1;
            menu = 20;
          }
        if (butonID==1)
          {
            butonID = -1;
            menu = 15;
          }
        if (butonID==3)
          {
            butonID = -1;
            actiunecase100();
            menu = 101;
            break;
          }
      afcase100();
      break;    
////////////////////////////////////////////////////////////////////////////////////////////////////////
      case 101:
        if (butonID==4)
          {
            butonID = -1;
            lcd.clear();
            menu = 100;
            break;
          }
        if (butonID==2)
          {
            butonID = -1;
            menu = 102;
          }
        if (butonID==1)
          {
            butonID = -1;
            menu = 104;
          }
        if (butonID==3)
          {
            butonID = -1;
            subrutine = 1;
            actiunecase101();
          }
      afcase101();
      break;    
////////////////////////////////////////////////////////////////////////////////////////////////////////
      case 102:
        if (butonID==4)
          {
            butonID = -1;
            lcd.clear();
            menu = 100;
            break;
          }
        if (butonID==2)
          {
            butonID = -1;
            menu = 103;
          }
        if (butonID==1)
          {
            butonID = -1;
            menu = 101;
          }
        if (butonID==3)
          {
            butonID = -1;
            subrutine = 1;
            actiunecase102();
          }
      afcase102();
      break;    
////////////////////////////////////////////////////////////////////////////////////////////////////////
      case 103:
        if (butonID==4)
          {
            butonID = -1;
            lcd.clear();
            menu = 100;
            break;
          }
        if (butonID==2)
          {
            butonID = -1;
            menu = 104;
          }
        if (butonID==1)
          {
            butonID = -1;
            menu = 102;
          }
        if (butonID==3)
          {
            butonID = -1;
            subrutine = 1;
            actiunecase103();
          }
      afcase103();
      break;    
////////////////////////////////////////////////////////////////////////////////////////////////////////
      case 104:
        if (butonID==4)
          {
            butonID = -1;
            lcd.clear();
            menu = 100;
            break;
          }
        if (butonID==2)
          {
            butonID = -1;
            menu = 101;
          }
        if (butonID==1)
          {
            butonID = -1;
            menu = 103;
          }
        if (butonID==3)
          {
            butonID = -1;
            subrutine = 1;
            actiunecase104();
          }
      afcase104();
      break;    
////////////////////////////////////////////////////////////////////////////////////////////////////////
      case 96:
            butonID = -1;
            menu = 5;
      break;
  }
}
