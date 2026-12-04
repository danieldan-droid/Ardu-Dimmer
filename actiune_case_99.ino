void expirareecran()
{
  if (millis() - lastLCDUpdateTime > (lcdTimeout*1000))
  {
    lcd.noBacklight();  // Opriți iluminarea LCD-ului după timeout
  }
}

void verificarelicenta()
{  
  analogWrite(statusled, HIGH);                                                                      
  WiFiClient client;
  if (!client.connect(host, httpPort)) {
    lcd.setCursor(0,2);
    lcd.print("License........TRIAL");
    delay(1500);
    //lcd.setCursor(0,1);
    //lcd.print("                    ");
    EEPROM.write(205, 0);   //Set to STARTER
    return;
  }
  lcd.setCursor(0,2);
  lcd.print("License.............");
  
 
  String mac = WiFi.macAddress();
  Serial.println(String("GET ") + URL_lic + mac + URL_lic_ext" HTTP/1.1\r\n" +
               "Host: " + host + "\r\n" +
               "User-Agent: BuildFailureDetectorESP8266\r\n" +
               "Connection: close\r\n\r\n");
  client.print(String("GET ") + URL_lic + mac + URL_lic_ext" HTTP/1.1\r\n" +
               "Host: " + host + "\r\n" +
               "User-Agent: BuildFailureDetectorESP8266\r\n" +
               "Connection: close\r\n\r\n");
  while (client.connected()) {
    String linelic = client.readStringUntil('\n');
    if (linelic == "\r") {
      break;
    }
  }
  String payloadlic = client.readStringUntil('\n');

  payloadlic.trim();

  Serial.print(payloadlic);
  if(payloadlic.equals("NO") )
  {   
     EEPROM.write(205, 0);
     lcd.setCursor(0,2);
     lcd.print("License...try again!");
  }
  if(payloadlic.equals("STARTER") )
  {   
     EEPROM.write(205, 1);
     lcd.setCursor(0,2);
     lcd.print("License......STARTER"); 
  }
  if(payloadlic.equals("ADVANCED") )
  {   
     EEPROM.write(205, 2);
     lcd.setCursor(0,2);
     lcd.print("License.....ADVANCED"); 
  }
  if(payloadlic.equals("DEVELOPER") )
  {   
     EEPROM.write(205, 3);
     lcd.setCursor(0,2);
     lcd.print("License....DEVELOPER"); 
  }
  analogWrite(statusled, LOW);
}


void actiunecase99()
{
//lcd.setCursor(0,2);
//lcd.print("Debug sent over USB!");
/*
EEPROM.write(100, 4);   
EEPROM.write(200, 128);
EEPROM.write(10, 6); //hourc1on
EEPROM.write(11, 0); //minc1on
EEPROM.write(12, 10); //hourc1off
EEPROM.write(13, 0); //minc1off
EEPROM.write(14, 18); //hourc2on
EEPROM.write(15, 30); //minc2on
EEPROM.write(16, 21); //hourc2off
EEPROM.write(17, 30); //minc2off
EEPROM.write(18, 0); //backlcdled
EEPROM.write(19, 0); //donoise
EEPROM.write(20, 0); //showl
EEPROM.write(21, 0); //nightbright
EEPROM.write(22, 0); //checkupg
EEPROM.write(41, 0); //led1state
EEPROM.write(42, 1); //led2state
EEPROM.write(43, 2); //led3state
EEPROM.write(44, 0); //led4state
EEPROM.write(45, 2); //maxledstate 0-AUTO 1-OFF 2-NIGHT
EEPROM.write(50, 15); //rampTime //fadetime
EEPROM.write(51, 30); //maxrampTime
EEPROM.write(52, 0); //wifiautocon
EEPROM.commit();
*/

versiune = EEPROM.read(100); //versiune 4
license = EEPROM.read(200); //licenta 128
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
nightbright = EEPROM.read(21);
checkupg = EEPROM.read(22); 
rampTime = EEPROM.read(50);
maxrampTime = EEPROM.read(51);
wifiautocon = EEPROM.read(52);
led1state = EEPROM.read(41);
led2state = EEPROM.read(42);
led3state = EEPROM.read(43);
led4state = EEPROM.read(44);
maxledstate = EEPROM.read(45);
payloadlic = EEPROM.read(205);

Serial.println();
Serial.print("Versiune = ");
Serial.println(versiune);
Serial.print("LicenseWEB = ");
Serial.println(payloadlic);
Serial.print("License = ");
Serial.println(license);
Serial.print("rampTime = ");
Serial.println(rampTime);
Serial.print("maxrampTime = ");
Serial.println(maxrampTime);
Serial.print("led1state = ");
Serial.println(led1state);
Serial.print("led2state = ");
Serial.println(led2state);
Serial.print("led3state = ");
Serial.println(led3state);
Serial.print("led4state = ");
Serial.println(led4state);
Serial.print("maxledstate = ");
Serial.println(maxledstate);
Serial.print("hourc1on = ");
Serial.println(hourc1on);
Serial.print("minc1on = ");
Serial.println(minc1on);
Serial.print("hourc1off = ");
Serial.println(hourc1off);
Serial.print("minc1off = ");
Serial.println(minc1off);
Serial.print("hourc2on = ");
Serial.println(hourc2on);
Serial.print("minc2on = ");
Serial.println(minc2on);
Serial.print("hourc2off = ");
Serial.println(hourc2off);
Serial.print("minc2off = ");
Serial.println(minc2off);
Serial.print("wifiautocon = ");
Serial.println(wifiautocon);
Serial.print("backlcdled = ");
Serial.println(backlcdled);
Serial.print("donoise = ");
Serial.println(donoise);
Serial.print("showl = ");
Serial.println(showl);
Serial.print("nightbright = ");
Serial.println(nightbright);
Serial.print("checkupg = ");
Serial.println(checkupg);


mb.loop();
doublebuzz();
delay(2500);
doublebuzz();
//lcd.setCursor(0,2);
//lcd.print("                    ");
menu = 90;
loop();
return;
//ESP.restart();
}
