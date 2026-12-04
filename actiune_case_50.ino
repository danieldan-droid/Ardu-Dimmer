void actiunecase50()
 {
      lcd.clear();
      lcd.setCursor(0,0);
      lcd.print("********************");
      if (wifiautocon == 0)
        {
          lcd.setCursor(0,1);
          lcd.print("***** WiFI Off *****");
        }
      else
        {
          WiFiManager wifiManager;
          lcd.setCursor(0,1);
          lcd.print("SSID:");
          lcd.print(wifiManager.getWiFiSSID());
          lcd.setCursor(0,2);
          lcd.print("IP:");
          lcd.print(WiFi.localIP());
        } 
      lcd.setCursor(0,3);
      lcd.print("********************");
      delay(storedelay);
      delay(2000);
      lcd.clear();
 }
