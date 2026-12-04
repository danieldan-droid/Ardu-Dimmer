void actiunecase22()
 {
  do
    {
      mb.loop();
      lcd.setCursor(17,1);
      if (minc1on < 10)
            lcd.print("0");
      lcd.print(minc1on);
      if (butonID==4)
          {
            butonID = -1;
            menu = 20;
            loop();
            return;
          }
      if (butonID==2)
          {
            butonID = -1;
            minc1on++;
            if (minc1on > 59)
              {
                minc1on = 0;
              }
          }
      if (butonID==1)
          {
            butonID = -1;
            minc1on--;
            if (minc1on < 0)
              {
                minc1on = 59;
              }
          }
      if (butonID==3)
          {
            butonID = -1;
            hourc1off = EEPROM.read(12);
            minc1off = EEPROM.read(13);
            if ((hourc1on*HOUR+minc1on*MINUTE)+(rampTime*60) > (hourc1off*HOUR+minc1off*MINUTE))
              {
                lcd.clear();
                lcd.setCursor(0,0);
                lcd.print("      ! ERROR !     ");
                lcd.setCursor(0,2);
                lcd.print("        E-010       ");
                errorbuzz();
                delay(5000);
                lcd.clear();
                menu = 20;
                loop();
                return;
              }
            else if ((hourc1on*HOUR+minc1on*MINUTE) < (rampTime*60))
              {
                lcd.clear();
                lcd.setCursor(0,0);
                lcd.print("      ! ERROR !     ");
                lcd.setCursor(0,2);
                lcd.print("        E-020       ");
                errorbuzz();
                delay(5000);
                lcd.clear();
                menu = 20;
                loop();
                return;
              }
            else
              {
                EEPROM.write(10, hourc1on);
                EEPROM.write(11, minc1on);
                EEPROM.commit();
                storebuzz();
                subrutine = 0;
                menu = 20;
                loop();
                return;
              }
          } 
      else
          {
            delay(programdelay);
          }
    }
    while (subrutine = 1);
 }
