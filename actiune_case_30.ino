void actiunecase30()
  {
    hourc2on = EEPROM.read(14);
    minc2on = EEPROM.read(15);
    lcd.setCursor(0,1);
    lcd.print("                    ");
    mb.loop();
      do
        {
          mb.loop();
          lcd.setCursor(0,0);
          lcd.print(" 2'nd sunrise ");
          if (hourc2on < 10)
            lcd.print("0");
          lcd.print(hourc2on);
          lcd.print(":");
          if (minc2on < 10)
            lcd.print("0");
          lcd.print(minc2on);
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
              menu = 30;
              loop();
              return;
            }
          if (butonID==3)
            {
              butonID = -1;
              menu = 31;
              loop();
              return;
            }
          delay(programdelay);
        }
      while (subrutine = 1);
  }
