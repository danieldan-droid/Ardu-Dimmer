void actiunecase799()
 {
  do
    {
      mb.loop();
      lcd.setCursor(16,1);
      if (maxtemp < 10)
        {
          lcd.print("0"); 
        }   
      lcd.print(maxtemp);
      lcd.setCursor(5,1);
      lcd.print(" ");
      lcd.setCursor(15,1);
      lcd.print(">");
      lcd.setCursor(0,2);
      lcd.print("                    ");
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
            maxtemp++;
            if (maxtemp > 39)
              {
                maxtemp = 39;
              }
          }
      if (butonID==1)
          {
            butonID = -1;
            maxtemp--;
            if (maxtemp < mintemp)
              {
                maxtemp = mintemp;
              }  
          }
      if (butonID==3)
          {
            butonID = -1;
            
            EEPROM.write(24, mintemp);
            EEPROM.write(25, maxtemp);
            EEPROM.commit();
            sendmint();
            sendmaxt();
            storebuzz();
            subrutine = 0;
            menu = 79;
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
