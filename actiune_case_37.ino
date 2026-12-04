void actiunecase37()
 {
  do
    {
      mb.loop();
      lcd.setCursor(17,1);
      if (minc2off < 10)
            lcd.print("0");
      lcd.print(minc2off);
      if (butonID==4)
          {
            butonID = -1;
            menu = 35;
            loop();
            return;
          }
      if (butonID==2)
          {
            butonID = -1;
            minc2off++;
            if (minc2off > 59)
              {
                minc2off = 0;
              }
          }
      if (butonID==1)
          {
            butonID = -1;
            minc2off--;
            if (minc2off < 0)
              {
                minc2off = 59;
              }
          }
      if (butonID==3)
          {
            butonID = -1;
            hourc2on = EEPROM.read(14);
            minc2on = EEPROM.read(15);
            if ((hourc2off*HOUR+minc2off*MINUTE) < (hourc2on*HOUR+minc2on*MINUTE)+(rampTime*60))
              {
                lcd.clear();
                lcd.setCursor(0,0);
                lcd.print("      ! ERROR !     ");
                lcd.setCursor(0,2);
                lcd.print("        E-013       ");
                errorbuzz();
                delay(5000);
                lcd.clear();
                menu = 35;
                loop();
                return;
              }
            else
              {
                EEPROM.write(16, hourc2off);
                EEPROM.write(17, minc2off);
                EEPROM.commit();
                storebuzz();
                subrutine = 0;
                menu = 35;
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
