void actiunecase72()
 {
   do
      {
        mb.loop();
        lcd.setCursor(14,1);
        lcd.print(">");
        if (donoise == 0)
          {
            lcd.print("OFF");
          }
        else if (donoise == 1)
          {
            lcd.print("ON ");
          }
        if (butonID==2)
          {
            butonID = -1;
            donoise++;
            if (donoise > 1)
              {
                donoise = 0;
              }
          }
        if (butonID==1)
          {
            butonID = -1;
            donoise--;
            if (donoise < 0)
              {
                donoise = 1;
              }
          }
        if (butonID==3)
          {
            butonID = -1;
            EEPROM.write(19, donoise);
            EEPROM.commit();
            storebuzz();
            subrutine = 0;
            menu = 72;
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
