void actiunecase79()
 {
  do
    {
      mb.loop();
      lcd.setCursor(6,1);
      if (mintemp < 10)
        {
          lcd.print("0"); 
        }   
      lcd.print(mintemp);
      lcd.setCursor(5,1);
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
            mintemp++;
            if (mintemp > maxtemp)
              {
                mintemp = maxtemp;
              }
          }
      if (butonID==1)
          {
            butonID = -1;
            mintemp--;
            if (mintemp < 14)
              {
                mintemp = 14;
              }   
          }
      if (butonID==3)
          {
            butonID = -1;
            //EEPROM.write(24, mintemp);
            //EEPROM.commit();
            //storebuzz();
            //subrutine = 0;
            //menu = 799;
            //loop();
            //return;

            //butonID = -1;
            //afcase22();
            actiunecase799();
            return;
          } 
      else
          {
            delay(programdelay);
          }
    }
    while (subrutine = 1);
    
 }
