void actiunecase11()
 {
  do
    {
      mb.loop();
      lcd.setCursor(15,1);
      if (nightbright < 10)
        {
          lcd.print(" "); 
        }   
      lcd.print(nightbright);
      lcd.setCursor(0,2);
      lcd.print("                    ");
      lcd.setCursor(15,2);
      if (nightbright < 10)
        {
          lcd.print(" ^"); 
        }
      else
        {
          lcd.print("^^");   
        }
      if (butonID==4)
          {
            butonID = -1;
            menu = 11;
            loop();
            return;
          }
      if (butonID==2)
          {
            butonID = -1;
            nightbright++;
            if (nightbright > maxnightbright)
              {
                nightbright = maxnightbright;
              }
          }
      if (butonID==1)
          {
            butonID = -1;
            nightbright--;
            if (nightbright < 1)
              {
                nightbright = 1;
              }
          }
      if (butonID==3)
          {
            butonID = -1;
            EEPROM.write(20, nightbright);
            EEPROM.commit();
            storebuzz();
            subrutine = 0;
            menu = 11;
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
