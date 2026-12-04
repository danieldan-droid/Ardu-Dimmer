void actiunecase76()
 {
  do
    {
      mb.loop();
      lcd.setCursor(15,1);
      if (lcdTimeout < 10)
        {
          lcd.print("0"); 
        }   
      lcd.print(lcdTimeout);
      lcd.setCursor(0,2);
      lcd.print("                    ");
      lcd.setCursor(15,2);
      lcd.print("^^");
      if (butonID==4)
          {
            butonID = -1;
            menu = 10;
            loop();
            return;
          }
      if (butonID==2)
          {
            butonID = -1;
            lcdTimeout++;
            if (lcdTimeout > maxlcdTimeout)
              {
                lcdTimeout = maxlcdTimeout;
              }
          }
      if (butonID==1)
          {
            butonID = -1;
            lcdTimeout--;
            if (lcdTimeout < 1)
              {
                lcdTimeout = 1;
              }  
          }
      if (butonID==3)
          {
            butonID = -1;
            EEPROM.write(53, lcdTimeout);
            EEPROM.commit();
            storebuzz();
            subrutine = 0;
            menu = 76;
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
