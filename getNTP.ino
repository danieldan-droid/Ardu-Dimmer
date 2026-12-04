bool isDSTInEffect(int year, int month, int day) {
    // Verifică ultima duminică din martie
    if (month < 3 || month > 10) return false; // Nu este DST în afara lunilor martie - octombrie
    
    if (month > 3 && month < 10) return true; // Este DST între lunile martie și octombrie

    // Ultima duminică din martie
    if (month == 3) {
        // Calculăm ultima duminică din martie
        int lastSundayMarch = ( 31 - ( ( (5 + (year % 4 == 0 ? 1 : 0)) % 7) + 1 ) % 7 );
        if (day >= lastSundayMarch) return true;
    }

    // Ultima duminică din octombrie
    if (month == 10) {
        // Calculăm ultima duminică din octombrie
        int lastSundayOctober = ( 31 - ( ( (3 + (year % 4 == 0 ? 1 : 0)) % 7) + 1 ) % 7 );
        if (day >= lastSundayOctober) return false; // Nu este DST dacă suntem în ultimele zile de octombrie
    }

    return false; // Default: nu este DST
}

/*
bool isDSTInEffect(int year, int month, int day) {
  if (month < 3 || month > 9) {
    return false;
  }
  if (month > 3 && month < 9) {
    return true;
  }
  int previousSunday = day - (timeClient.getDay() + 6) % 7;
  if (month == 3) {
    return (previousSunday >= 25);
  }
  if (month == 9) {
    return (previousSunday < 25);
  }
  return false;
}
*/




void printTwoDigits(int number) {
  if (number < 10) {
    Serial.print("0");
  }
  Serial.print(number);
}

void getntp()
  {
    if (wifiautocon == 1)
    {
    timeClient.begin();
      while (!timeClient.update())
        {
          delay(100);
        }
      Serial.println();
      Serial.print("  NTP time: ");
      Serial.println(timeClient.getFormattedTime());
      time_t rawTime = timeClient.getEpochTime();
      struct tm *timeInfo;
      timeInfo = localtime(&rawTime);
      if (isDSTInEffect(timeInfo->tm_year + 1900, timeInfo->tm_mon + 1, timeInfo->tm_mday)) {
        rawTime += standardOffset;
        Serial.println("DST Enabled !");
        lcd.setCursor(0,3);
        lcd.print("Time - DST Enabled !");
        delay(2500);
      }
      else
      {
        Serial.println("No DST !");
        rawTime += dstOffset;
        lcd.setCursor(0,3);
        lcd.print("Time - DST Disable !");
        delay(2500);
      }
      setTime(rawTime);
      Serial.print("Local time: ");
      Serial.print(hour());
      Serial.print(":");
      if (minute() < 10) {
        Serial.print("0");
      }
      Serial.print(minute());
      Serial.print(":");
      if (second() < 10) {
        Serial.print("0");
      }
      Serial.println(second());
    
      // Update DS1307 RTC
      DateTime now = rtc.now();
      now = DateTime(timeInfo->tm_year + 1900, timeInfo->tm_mon + 1, timeInfo->tm_mday, hour(), minute(), second());
      rtc.adjust(now);
     
      lcd.setCursor(0,3);
      lcd.print("Time sync........NTP");
      delay(2000);
      lcd.clear();
    }
    else
    {
    lcd.setCursor(0,3);
    lcd.print("Time sync........RTC");
    delay(2000);
    lcd.clear();
    }
  }


/*
void getntp2()
  {
    lcd.setCursor(0,2);
    lcd.print("Obtaining NTP.......");
    delay(1500);
    if (wifiautocon == 1)
    {
    timeClient.begin();
      while (!timeClient.update())
        {
          delay(100);
        }
      Serial.println();
      Serial.print("  NTP time: ");
      Serial.println(timeClient.getFormattedTime());
      time_t rawTime = timeClient.getEpochTime();
      struct tm *timeInfo;
      timeInfo = localtime(&rawTime);
      if (isDSTInEffect(timeInfo->tm_year + 1900, timeInfo->tm_mon + 1, timeInfo->tm_mday)) {
        rawTime += dstOffset;
        Serial.println("DST Enabled !");
      }
      else
      {
        Serial.println("No DST !");
      }
      setTime(rawTime);
      Serial.print("Local time: ");
      Serial.print(hour());
      Serial.print(":");
      if (minute() < 10) {
        Serial.print("0");
      }
      Serial.print(minute());
      Serial.print(":");
      if (second() < 10) {
        Serial.print("0");
      }
      Serial.println(second());
    
      // Update DS1307 RTC
      DateTime now = rtc.now();
      now = DateTime(timeInfo->tm_year + 1900, timeInfo->tm_mon + 1, timeInfo->tm_mday, hour(), minute(), second());
      rtc.adjust(now);
     
      lcd.setCursor(0,2);
      lcd.print("Time sync........NTP");
      errorbuzz();
      delay(2000);
      lcd.clear();
      timeClient.end();
    }
    else
    {
    lcd.setCursor(0,2);
    lcd.print("Time sync........RTC");
    errorbuzz();
    delay(2000);
    lcd.clear();
    }
  }

*/

void getntp2()
  {
    if (wifiautocon == 1)
    {
    timeClient.begin();
      while (!timeClient.update())
        {
          delay(100);
        }
      Serial.println();
      Serial.print("  NTP time: ");
      Serial.println(timeClient.getFormattedTime());
      time_t rawTime = timeClient.getEpochTime();
      struct tm *timeInfo;
      timeInfo = localtime(&rawTime);
      if (isDSTInEffect(timeInfo->tm_year + 1900, timeInfo->tm_mon + 1, timeInfo->tm_mday)) {
        rawTime += standardOffset;
        Serial.println("DST Enabled !");
        lcd.setCursor(0,3);
        lcd.print("Time - DST Enabled !");
        delay(2500);
      }
      else
      {
        Serial.println("No DST !");
        rawTime += dstOffset;
        lcd.setCursor(0,3);
        lcd.print("Time - DST Disable !");
        delay(2500);
      }
      setTime(rawTime);
      Serial.print("Local time: ");
      Serial.print(hour());
      Serial.print(":");
      if (minute() < 10) {
        Serial.print("0");
      }
      Serial.print(minute());
      Serial.print(":");
      if (second() < 10) {
        Serial.print("0");
      }
      Serial.println(second());
    
      // Update DS1307 RTC
      DateTime now = rtc.now();
      now = DateTime(timeInfo->tm_year + 1900, timeInfo->tm_mon + 1, timeInfo->tm_mday, hour(), minute(), second());
      rtc.adjust(now);
     
      lcd.setCursor(0,3);
      lcd.print("Time sync........NTP");
      delay(2000);
      lcd.clear();
    }
    else
    {
    lcd.setCursor(0,3);
    lcd.print("Time sync........RTC");
    delay(2000);
    lcd.clear();
    }
  }
