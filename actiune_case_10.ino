void actiunecase10()
 {
  do
    {
      mb.loop();
      lcd.setCursor(15,1);
      if (rampTime < 10)
        {
          lcd.print("0"); 
        }   
      lcd.print(rampTime);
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
            rampTime++;
            if (rampTime > maxrampTime)
              {
                rampTime = maxrampTime;
              }
          }
      if (butonID==1)
          {
            butonID = -1;
            rampTime--;
            if (rampTime < 1)
              {
                rampTime = 1;
              }  
          }
      if (butonID==3)
          {
            butonID = -1;
            EEPROM.write(50, rampTime);
            EEPROM.commit();
            storebuzz();
            subrutine = 0;
            menu = 10;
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
