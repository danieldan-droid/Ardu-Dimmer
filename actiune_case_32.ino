void actiunecase32()
 {
  do
    {
      mb.loop();
      lcd.setCursor(17,1);
      if (minc2on < 10)
            lcd.print("0");
      lcd.print(minc2on);
      if (butonID==4)
          {
            butonID = -1;
            menu = 30;
            loop();
            return;
          }
      if (butonID==2)
          {
            butonID = -1;
            minc2on++;
            if (minc2on > 59)
              {
                minc2on = 0;
              }
          }
      if (butonID==1)
          {
            butonID = -1;
            minc2on--;
            if (minc2on < 0)
              {
                minc2on = 59;
              }
          }
      if (butonID==3)
          {
            butonID = -1;
            hourc1off = EEPROM.read(12);
            minc1off = EEPROM.read(13);
            hourc2off = EEPROM.read(16);
            minc2off = EEPROM.read(17);
            if ((hourc2on*HOUR+minc2on*MINUTE) < (hourc1off*HOUR+minc1off*MINUTE)+(rampTime*60))
              {
                lcd.clear();
                lcd.setCursor(0,0);
                lcd.print("      ! ERROR !     ");
                lcd.setCursor(0,2);
                lcd.print("        E-012       ");
                errorbuzz();
                delay(5000);
                lcd.clear();
                menu = 30;
                loop();
                return;;
              }
            else if ((hourc2on*HOUR+minc2on*MINUTE)+(rampTime*60) > (hourc2off*HOUR+minc2off*MINUTE))
              {
                lcd.clear();
                lcd.setCursor(0,0);
                lcd.print("      ! ERROR !     ");
                lcd.setCursor(0,2);
                lcd.print("        E-022       ");
                errorbuzz();
                delay(5000);
                lcd.clear();
                menu = 30;
                loop();
                return;
              }
            else
              {
                EEPROM.write(14, hourc2on);
                EEPROM.write(15, minc2on);
                EEPROM.commit();
                storebuzz();
                subrutine = 0;
                menu = 30;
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
