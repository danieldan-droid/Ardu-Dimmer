void actiunecase78()
 {
   do
      {
        mb.loop();
        lcd.setCursor(14,1);
        lcd.print(">");
        if (showt == 0)
          {
            lcd.print("OFF");
          }
        else if (showt == 1)
          {
            lcd.print("ON ");
          }
        if (butonID==2)
          {
            butonID = -1;
            showt++;
            if (showt > 1)
              {
                showt = 0;
              }
          }
        if (butonID==1)
          {
            butonID = -1;
            showt--;
            if (showt < 0)
              {
                showt = 1;
              }
          }
        if (butonID==3)
          {
            butonID = -1;
            EEPROM.write(23, showt);
            EEPROM.commit();
            storebuzz();
            subrutine = 0;
            menu = 78;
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
