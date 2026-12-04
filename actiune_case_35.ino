void actiunecase35()
  {
    hourc2off = EEPROM.read(16);
    minc2off = EEPROM.read(17);
    lcd.setCursor(0,1);
    lcd.print("                    ");
    mb.loop();
      do
        {
          mb.loop();
          lcd.setCursor(0,0);
          lcd.print(" 2'nd sunrise ");
          if (hourc2off < 10)
            lcd.print("0");
          lcd.print(hourc2off);
          lcd.print(":");
          if (minc2off < 10)
            lcd.print("0");
          lcd.print(minc2off);
          lcd.setCursor(19,0);
          lcd.print(" ");
          lcd.setCursor(0,2);
          lcd.print("      Change ?      ");
          if (butonID==4)
            {
              butonID = -1;
              mb.loop();
              lcd.setCursor(0,2);
              lcd.print("                    ");
              menu = 35;
              loop();
              return;
            }
          if (butonID==3)
            {
              butonID = -1;
              menu = 36;
              loop();
              return;
            }
          delay(programdelay);
        }
      while (subrutine = 1);
  }
