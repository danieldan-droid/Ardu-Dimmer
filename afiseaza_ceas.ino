void ceas()
{

mb.loop();

/*
int reading;
reading = MultiButtons::printReading(A0);
Serial.print("Reading: ");
Serial.println(reading);

Serial.print("L1: ");
Serial.println(TARGET_BRIGHTNESS_L1);
Serial.print("L2: ");
Serial.println(TARGET_BRIGHTNESS_L2);
Serial.print("L3: ");
Serial.println(TARGET_BRIGHTNESS_L3);
Serial.print("L4: ");
Serial.println(TARGET_BRIGHTNESS_L4);
*/

if (backlcdled == 1)
  {
    expirareecran();
  }

server.handleClient();

DateTime now = rtc.now();

if (now.hour() == 4 & now.minute() == 5 & now.second() == 0)    // dirty check at 2 AM
  {
    FirmwareUpdate();
    getntp();
    lcd.clear();
  }
 
if (WiFi.status() == WL_CONNECTED)
  {
    lcd.setCursor(19,3);
    lcd.write(byte(2));
  }
else
  {
    lcd.setCursor(19,3);
    lcd.write(byte(0));
  }

delay(100);

lcd.setCursor(6,1);
   if(now.hour() < 10)
      {
         lcd.print("0");
      }
lcd.print(now.hour(), DEC);
lcd.print(':');
   if(now.minute() < 10)
      {
         lcd.print("0");
      }
lcd.print(now.minute(), DEC);
lcd.print(':');
   if(now.second() < 10)
      {
         lcd.print("0");
      }
lcd.print(now.second(), DEC);

lcd.setCursor(5,2);
if (now.day() < 10)
  {
    lcd.print("0");
  }
lcd.print(now.day(), DEC);
lcd.print("/");
if (now.month() < 10)
  {
    lcd.print("0");
  }
lcd.print(now.month(), DEC);
lcd.print("/");
lcd.print(now.year(), DEC);

lcd.setCursor(0,3);

unsigned long time = now.hour() * HOUR + now.minute() * MINUTE + now.second();  // Time in seconds 
unsigned long ora1onled1 = hourc1on*HOUR+minc1on*MINUTE;
unsigned long ora1offled1 = hourc1off*HOUR+minc1off*MINUTE;
unsigned long ora2onled1 = hourc2on*HOUR+minc2on*MINUTE;
unsigned long ora2offled1 = hourc2off*HOUR+minc2off*MINUTE;

if (led1state == 0)
  {
    analogWrite(Led1, ((brightnessl1(time, ora1onled1, ora1offled1)))+(brightnessl1(time, ora2onled1, ora2offled1)));
  }
else if (led1state == 1)
  {
    analogWrite(Led1, LOW);
  }
else if (led1state == 2)
  {
    analogWrite(Led1, ((brightnessl1(time, ora1onled1, ora1offled1)))+(brightnessl1(time, ora2onled1, ora2offled1)));
      if (time-((rampTime*60)-bufftime) >= ora2offled1)
        {
          analogWrite(Led1, nightbright);
        }
      else if ((time-bufftime) <= ora1onled1)
        {
          analogWrite(Led1, nightbright);
        }
  }

if (led2state == 0)
  {
    analogWrite(Led2, ((brightnessl2(time, ora1onled1, ora1offled1)))+(brightnessl2(time, ora2onled1, ora2offled1)));
  }
else if (led2state == 1)
  {
    analogWrite(Led2, LOW);
  }
else if (led2state == 2)
  {
    analogWrite(Led2, ((brightnessl2(time, ora1onled1, ora1offled1)))+(brightnessl2(time, ora2onled1, ora2offled1)));
      if (time-((rampTime*60)-bufftime) >= ora2offled1)
        {
          analogWrite(Led2, nightbright);
        }
      else if ((time-bufftime) <= ora1onled1)
        {
          analogWrite(Led2, nightbright);
        }
  }
  
if (led3state == 0)
  {
    analogWrite(Led3, ((brightnessl3(time, ora1onled1, ora1offled1)))+(brightnessl3(time, ora2onled1, ora2offled1)));
  }
else if (led3state == 1)
  {
    analogWrite(Led3, LOW);
  }
else if (led3state == 2)
  {
    analogWrite(Led3, ((brightnessl3(time, ora1onled1, ora1offled1)))+(brightnessl3(time, ora2onled1, ora2offled1)));
      if (time-((rampTime*60)-bufftime) >= ora2offled1)
        {
          analogWrite(Led3, nightbright);
        }
      else if ((time-bufftime) <= ora1onled1)
        {
          analogWrite(Led3, nightbright);
        }
  }
if (led4state == 0)
  {
    analogWrite(Led4, ((brightnessl4(time, ora1onled1, ora1offled1)))+(brightnessl4(time, ora2onled1, ora2offled1)));
  }
else if (led3state == 1)
  {
    analogWrite(Led4, LOW);
  }
else if (led4state == 2)
  {
    analogWrite(Led4, ((brightnessl4(time, ora1onled1, ora1offled1)))+(brightnessl4(time, ora2onled1, ora2offled1)));
      if (time-((rampTime*60)-bufftime) >= ora2offled1)
        {
          analogWrite(Led4, nightbright);
        }
      else if ((time-bufftime) <= ora1onled1)
        {
          analogWrite(Led4, nightbright);
        }
  }

if (showl == 1)
  {
    lcd.setCursor(0,0);
    lcd.print("L=");
    
    if ((((brightnessl1(time, ora1onled1, ora1offled1))*100/255)+(brightnessl1(time, ora2onled1, ora2offled1))*100/255) == 100)
     {
      lcd.print("");
     }
    if ((((brightnessl1(time, ora1onled1, ora1offled1))*100/255)+(brightnessl1(time, ora2onled1, ora2offled1))*100/255) < 100 && (((brightnessl1(time, ora1onled1, ora1offled1))*100/255)+(brightnessl1(time, ora2onled1, ora2offled1))*100/255) > 10)
     {
      lcd.print(" ");
     }
    if ((((brightnessl1(time, ora1onled1, ora1offled1))*100/255)+(brightnessl1(time, ora2onled1, ora2offled1))*100/255) < 10)
     {
      lcd.print("  ");
     }
    lcd.print(((brightnessl1(time, ora1onled1, ora1offled1))*100/255)+(brightnessl1(time, ora2onled1, ora2offled1))*100/255);
    lcd.print("%");
  }
if (showt == 1 && tempstatus == 1)
  {
    lcd.setCursor(7,3);
    lcd.print("T=");
    lcd.print(t);
    lcd.setCursor(13,3);
    lcd.print(" ");
    if (strcmp(t, "alarm") == 0)
      {
         errorbuzz();  // Call the doublebuzz function
      }
    if (strcmp(t, ">----") == 0)
      {
         lcd.setCursor(7,3);
         lcd.print("T=  0% ");
      }
    if (strcmp(t, ">>---") == 0)
      {
         lcd.setCursor(7,3);
         lcd.print("T= 25% ");
      }
    if (strcmp(t, ">>>--") == 0)
      {
         lcd.setCursor(7,3);
         lcd.print("T= 50% ");
      }
    if (strcmp(t, ">>>>-") == 0)
      {
         lcd.setCursor(7,3);
         lcd.print("T= 75% ");
      }
    else if (strcmp(t, "-----") == 0)
      {
        lcd.setCursor(7,3);
        lcd.print("T= wait");  
      }
  }
//ybrightness = (((((brightnessl1+brightnessl2+brightnessl3+brightnessl4)/4)(time, ora1onled1, ora1offled1))*100/255)+(((brightnessl1+brightnessl2+brightnessl3+brightnessl4)/4)(time, ora2onled1, ora2offled1))*100/255);
//ybrightness = (((255(time, ora1onled1, ora1offled1))*100/255)+(255(time, ora2onled1, ora2offled1))*100/255);
ybrightness = 255;
}
