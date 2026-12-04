void actiunecase27()
 {
  do
    {
      mb.loop();
      lcd.setCursor(17,1);
      if (minc1off < 10)
            lcd.print("0");
      lcd.print(minc1off);
      if (butonID==4)
          {
            butonID = -1;
            menu = 25;
            loop();
            return;
          }
      if (butonID==2)
          {
            butonID = -1;
            minc1off++;
            if (minc1off > 59)
              {
                minc1off = 0;
              }
          }
      if (butonID==1)
          {
            butonID = -1;
            minc1off--;
            if (minc1off < 0)
              {
                minc1off = 59;
              }
          }
      if (butonID==3)
          {
            butonID = -1;
            hourc1on = EEPROM.read(10);
            minc1on = EEPROM.read(11);
            hourc2on = EEPROM.read(14);
            minc2on = EEPROM.read(15);
            if ((hourc1off*HOUR+minc1off*MINUTE) < (hourc1on*HOUR+minc2on*MINUTE)+(rampTime*60))
              {
                lcd.clear();
                lcd.setCursor(0,0);
                lcd.print("      ! ERROR !     ");
                lcd.setCursor(0,2);
                lcd.print("        E-011       ");
                errorbuzz();
                delay(5000);
                lcd.clear();
                menu = 25;
                loop();
                return;
              }
            else if ((hourc1off*HOUR+minc1off*MINUTE)+(rampTime*60) > (hourc2on*HOUR+minc2on*MINUTE))
              {
                lcd.clear();
                lcd.setCursor(0,0);
                lcd.print("      ! ERROR !     ");
                lcd.setCursor(0,2);
                lcd.print("        E-021       ");
                errorbuzz();
                delay(5000);
                lcd.clear();
                menu = 25;
                loop();
                return;
              }
            else
              {
                EEPROM.write(12, hourc1off);
                EEPROM.write(13, minc1off);
                EEPROM.commit();
                storebuzz();
                subrutine = 0;
                menu = 25;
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
