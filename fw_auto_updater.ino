void FirmwareUpdate()
{
  if (wifiautocon == 1) 
  { 
  analogWrite(statusled, HIGH);
  WiFiManager wifiManager;
  //wifiManager.autoConnect();
  checkupg = EEPROM.read(22);
  lcd.setCursor(0,1);
  lcd.print("Connecting to server");
  WiFiClient client;
  if (!client.connect(host, httpPort)) {
    //lcd.clear();
    lcd.setCursor(0,1);
    lcd.print("Upgrade............X");
    //delay(2000);
    return;
  }

  if (checkupg == 1)
    {
      lcd.setCursor(0,1);
      lcd.print("Upgrade.............");
      lcd.setCursor(0,2);
      lcd.print("                    ");
      lcd.setCursor(0,3);
      lcd.print("                    ");
    }
  Serial.print(String("GET ") + URL_fw_Version + " HTTP/1.1\r\n" +
               "Host: " + host + "\r\n" +
               "User-Agent: BuildFailureDetectorESP8266\r\n" +
               "Connection: close\r\n\r\n");
  client.print(String("GET ") + URL_fw_Version + " HTTP/1.1\r\n" +
               "Host: " + host + "\r\n" +
               "User-Agent: BuildFailureDetectorESP8266\r\n" +
               "Connection: close\r\n\r\n");
  while (client.connected()) {
    String line = client.readStringUntil('\n');
    if (line == "\r") {
      break;
    }
  }
  String payload = client.readStringUntil('\n');

  payload.trim();

  Serial.print(payload);
  
  if(payload.equals(FirmwareVer) )
  {   
     lcd.setCursor(0,1);
     lcd.print("Upgrade.........LAST"); 
  }
  else
  {
    lcd.setCursor(0,0);
    lcd.print("                    ");
    lcd.setCursor(0,1);
    lcd.print(" New firm. detected ");
    delay(1500);
    lcd.setCursor(0,1);
    lcd.print("!!!!! Updating !!!!!");
    ESPhttpUpdate.setLedPin(LED_BUILTIN, LOW); 
    ESPhttpUpdate.onProgress([](unsigned int progress, unsigned int total)
    {
      static int last_percent = 0;
      int percent = (100 * progress) / total;
      if (percent != last_percent)
      {
        lcd.setCursor(0, 2);
        for (uint8_t i = 0; i < percent; i+=5)
          lcd.print("*");
        lcd.setCursor(9, 3);
        lcd.printf("%d%%", percent);
        last_percent = percent;
      }
    });

    t_httpUpdate_return ret = ESPhttpUpdate.update(client, URL_fw_Bin);
    
    switch (ret) {
      case HTTP_UPDATE_FAILED:
        lcd.setCursor(0,1);
        lcd.print("!HTTP UPDATE FAILED!");
        delay(2000);
        Serial.printf("HTTP_UPDATE_FAILD Error (%d): %s\n", ESPhttpUpdate.getLastError(), ESPhttpUpdate.getLastErrorString().c_str());
        break;

      case HTTP_UPDATE_NO_UPDATES:
        lcd.setCursor(0,1);
        lcd.print("!!!HTTP NO UPDATE!!!");
        delay(2000);
        Serial.println("HTTP_UPDATE_NO_UPDATES");
        break;

      case HTTP_UPDATE_OK:
        lcd.setCursor(0,1);
        lcd.print("---- UPDATE OK! ----");
        delay(2000);
        Serial.println("HTTP_UPDATE_OK");
        break;
    } 
  }
  analogWrite(statusled, LOW);
 }
 else
 {
   lcd.setCursor(0,1);
   lcd.print("Upgrade............X");
 }
}  

unsigned long previousMillis_2 = 0;
unsigned long previousMillis = 0;        // will store last time LED was updated
const long interval = 360000;
const long mini_interval = 1000;

void repeatedCall(){
    unsigned long currentMillis = millis();
    if ((currentMillis - previousMillis) >= interval) 
    {
      previousMillis = currentMillis;
      FirmwareUpdate();
    }

    if ((currentMillis - previousMillis_2) >= mini_interval) {
      static int idle_counter=0;
      previousMillis_2 = currentMillis;    
   }
 }
