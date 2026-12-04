void actiunecase18()
 {
  mb.loop();
  do
    {
      mb.loop();
      lcd.setCursor(0,2);
      lcd.print(" ");
      lcd.setCursor(3,2);
      lcd.print(">");
      if (butonID==4)
          {
            butonID = -1;
            mb.loop();
            menu = 15;
            loop();
            return;
          }
      if (butonID==2)
          {
            butonID = -1;
            mb.loop();
            lcd.setCursor(3,2);
            lcd.print(">     ");
            led3state++;
            if (led3state > maxledstate)
              {
                led3state = maxledstate;
              }
          }
      if (butonID==1)
          {
            butonID = -1;
            mb.loop();
            lcd.setCursor(3,2);
            lcd.print(">     ");
            led3state--;
            if (led3state < 0)
              {
                led3state = 0;
              }  
          }
      if (butonID==3)
          {
            butonID = -1;
            mb.loop();
            EEPROM.write(43, led3state);
            EEPROM.commit();
            storebuzz();
            subrutine = 0;
            actiunecase15();
            afcase18();
            loop();
            return;
          }
      lcd.setCursor(4,2);
        if (led3state == 0)
          {
            lcd.print("Auto");
          }
        if (led3state == 1)
          {
            lcd.print("Off");
          }
        if (led3state == 2)
          {
            lcd.print("Night");
          } 
      delay(programdelay);
    }
    while (subrutine = 1);
 }
