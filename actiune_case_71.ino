void actiunecase71()
 {
   do
      {
        mb.loop();
        lcd.setCursor(14,1);
        lcd.print(">");
        if (backlcdled == 0)
          {
            //lcd.noBacklight();
            lcd.print("OFF");
          }
        else if (backlcdled == 1)
          {
            //lcd.backlight();
            lcd.print("ON ");
          }
        if (butonID==2)
          {
            butonID = -1;
            backlcdled++;
            if (backlcdled > 1)
              {
                backlcdled = 0;
              }
          }
        if (butonID==1)
          {
            butonID = -1;
            backlcdled--;
            if (backlcdled < 0)
              {
                backlcdled = 1;
              }
          }
        if (butonID==3)
          {
            butonID = -1;
            if (backlcdled == 0)
              {
                lcd.noBacklight();
              }
            if (backlcdled == 1)
              {
                lcd.backlight();
              }
            EEPROM.write(18, backlcdled);
            EEPROM.commit();
            storebuzz();
            subrutine = 0;
            menu = 71;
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
