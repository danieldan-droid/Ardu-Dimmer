void actiunecase73()
 {
   do
      {
        mb.loop();
        lcd.setCursor(14,1);
        lcd.print(">");
        if (showl == 0)
          {
            lcd.print("OFF");
          }
        else if (showl == 1)
          {
            lcd.print("ON ");
          }
        if (butonID==2)
          {
            butonID = -1;
            showl++;
            if (showl > 1)
              {
                showl = 0;
              }
          }
        if (butonID==1)
          {
            butonID = -1;
            showl--;
            if (showl < 0)
              {
                showl = 1;
              }
          }
        if (butonID==3)
          {
            butonID = -1;
            EEPROM.write(20, showl);
            EEPROM.commit();
            storebuzz();
            subrutine = 0;
            menu = 73;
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
