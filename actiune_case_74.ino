void actiunecase74()
 {
   do
      {
        mb.loop();
        lcd.setCursor(14,1);
        lcd.print(">");
        if (checkupg == 0)
          {
            lcd.print("OFF");
          }
        else if (checkupg == 1)
          {
            lcd.print("ON ");
          }
        if (butonID==2)
          {
            butonID = -1;
            checkupg++;
            if (checkupg > 1)
              {
                checkupg = 0;
              }
          }
        if (butonID==1)
          {
            butonID = -1;
            checkupg--;
            if (checkupg < 0)
              {
                checkupg = 1;
              }
          }
        if (butonID==3)
          {
            butonID = -1;
            EEPROM.write(22, checkupg);
            EEPROM.commit();
            storebuzz();
            subrutine = 0;
            menu = 74;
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
