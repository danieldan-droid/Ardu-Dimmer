//oldNTP
/*
void actiunecase56() {
  lcd.setCursor(0,3);
  lcd.print("Time sync...........");
  time(&now);                                 // read the current time
  localtime_r(&now, &tm);                     // update the structure tm with the current time
  Serial.println("year:");
  Serial.print(tm.tm_year + 1900);            // years since 1900
  Serial.print("\tmonth:");
  Serial.print(tm.tm_mon + 1);                // January = 0 (!)
  Serial.print("\tday:");
  Serial.print(tm.tm_mday);                   // day of month
  Serial.print("\thour:");
  Serial.print(tm.tm_hour);                   // hours since midnight  0-23
  Serial.print("\tmin:");
  Serial.print(tm.tm_min);                    // minutes after the hour  0-59
  Serial.print("\tsec:");
  Serial.print(tm.tm_sec);                    // seconds after the minute  0-61*
  Serial.print("\twday");
  Serial.print(tm.tm_wday);                   // days since Sunday 0-6
  if (tm.tm_isdst == 1)                       // Daylight Saving Time flag
    {
    Serial.print("\tDST");
    lcd.setCursor(0,3);
    lcd.print("Time sync........DST");
    rtc.adjust(DateTime(tm.tm_year + 1900, tm.tm_mon, tm.tm_mday, tm.tm_hour, tm.tm_min, tm.tm_sec));
    delay(1000);
    lcd.clear();
    }
  else
    {
    Serial.print("\tstandard");
    lcd.setCursor(0,3);
    lcd.print("Time sync........RTC");
    delay(2000);
    //lcd.setCursor(0,3);
    //lcd.print("Time sync......retry");
    //delay(3000);
    //actiunecase56();
    lcd.clear();
    }
  Serial.println();
}

/*
{    

  delay(storedelay);
  if (WiFi.status() != WL_CONNECTED)
    {
      lcd.setCursor(0,2);
      lcd.print("  Not connected !!  ");
      delay(5000);
      lcd.clear();
      menu = 56;
      loop();
      return;
    }

  while (WiFi.status() != WL_CONNECTED) {
      lcd.setCursor(19, 2);
      lcd.write(byte(0));
      delay(200);
      lcd.setCursor(19, 2);
      lcd.write(byte(1));
      delay(200);
      lcd.setCursor(19, 2);
      lcd.write(byte(2));
      delay(200);
      lcd.setCursor(19, 2);
      lcd.write(byte(1));
      delay(200);
  }
  
  lcd.setCursor(0,2);
  lcd.print("SSID=");
  WiFiManager wifiManager;
  lcd.print(wifiManager.getWiFiSSID());
  lcd.setCursor(0,2);
  lcd.print("                    ");
  lcd.setCursor(0,2);
  lcd.print("IP:");
  lcd.print(WiFi.localIP());
  Udp.begin(localPort);
  setSyncProvider(getNtpTime);
  setSyncInterval(300);
//////////////////

      time_t prevDisplay = 0; // when the digital clock was displayed
      prevDisplay = now();
      digitalClockDisplay();
}

void digitalClockDisplay()
{
  // digital clock display of the time
  lcd.setCursor(0,2);
  lcd.print("                    ");
  lcd.setCursor(0,2);
  lcd.print("** ");
  if (hour() < 10)
    lcd.print("0");
  lcd.print(hour());
  lcd.print(":");
  if (minute() < 10)
    lcd.print("0");
  lcd.print(minute());
  lcd.print(":");
  if (second() < 10)
    lcd.print("0");
  lcd.print(second());
  lcd.print(" - ");
  lcd.print("OK ! **");
  rtc.adjust(DateTime(year(),month(),day(),hour(),minute(),second()));
  doublebuzz();
  delay(5000);
  lcd.clear();
  menu = 56;
  loop();
  return;
}

const int NTP_PACKET_SIZE = 48; // NTP time is in the first 48 bytes of message
byte packetBuffer[NTP_PACKET_SIZE]; //buffer to hold incoming & outgoing packets

time_t getNtpTime()
{
  IPAddress ntpServerIP; // NTP server's ip address

  while (Udp.parsePacket() > 0) ; // discard any previously received packets
  Serial.println("Transmit NTP Request");
  WiFi.hostByName(ntpServerName, ntpServerIP);
  sendNTPpacket(ntpServerIP);
  uint32_t beginWait = millis();
  while (millis() - beginWait < 1500) {
    int size = Udp.parsePacket();
    if (size >= NTP_PACKET_SIZE) {
      Serial.println("Receive NTP Response");
      Udp.read(packetBuffer, NTP_PACKET_SIZE);  // read packet into the buffer
      unsigned long secsSince1900;
      secsSince1900 =  (unsigned long)packetBuffer[40] << 24;
      secsSince1900 |= (unsigned long)packetBuffer[41] << 16;
      secsSince1900 |= (unsigned long)packetBuffer[42] << 8;
      secsSince1900 |= (unsigned long)packetBuffer[43];     
      return secsSince1900 - 2208988800UL + timeZone * SECS_PER_HOUR;
    }
  }
  Serial.println("No NTP Response :-(");
  return 0; // return 0 if unable to get the time
}

void sendNTPpacket(IPAddress &address)

{
  memset(packetBuffer, 0, NTP_PACKET_SIZE);
  packetBuffer[0] = 0b11100011;   // LI, Version, Mode
  packetBuffer[1] = 0;     // Stratum, or type of clock
  packetBuffer[2] = 6;     // Polling Interval
  packetBuffer[3] = 0xEC;  // Peer Clock Precision
  packetBuffer[12] = 49;
  packetBuffer[13] = 0x4E;
  packetBuffer[14] = 49;
  packetBuffer[15] = 52;
  Udp.beginPacket(address, 123); //NTP requests are to port 123
  Udp.write(packetBuffer, NTP_PACKET_SIZE);
  Udp.endPacket();
}
*/
