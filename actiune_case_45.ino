void actiunecase45()
 {
   do
      {
        mb.loop();
        lcd.setCursor(11,1);
        lcd.print(">");
        if (wifiautocon == 0)
          lcd.print("OFF");
        if (wifiautocon == 1)
          lcd.print("ON ");
        if (butonID==2)
          {
            butonID = -1;
            wifiautocon++;
            if (wifiautocon > 1)
              {
                wifiautocon = 0;
              }
          }
        if (butonID==1)
          {
            butonID = -1;
            wifiautocon--;
            if (wifiautocon < 0)
              {
                wifiautocon = 1;
              }
          }
        if (butonID==3)
          {
            butonID = -1;
            EEPROM.write(52, wifiautocon);
            EEPROM.commit();
            lcd.clear();
            if (wifiautocon == 0)
              {
                WiFi.mode(WIFI_OFF);
              }
            if (wifiautocon == 1)
              {
                lcd.clear();
                lcd.setCursor(0,1);
                lcd.print("**** CONNECTING ****");
                WiFiManager wifiManager;
                //wifiManager.autoConnect();
              }
            storebuzz2();
            subrutine = 0;
            menu = 47;
            loop();
            return;
          } 
        else
          {
            delay(programdelay);
          }
    }
    while (subrutine = 1);
 }
