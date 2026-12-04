void actiunecase20()
  {
    hourc1on = EEPROM.read(10);
    minc1on = EEPROM.read(11);
    lcd.setCursor(0,1);
    lcd.print("                    ");
    mb.loop();
      do
        {
          mb.loop();
          lcd.setCursor(0,0);
          lcd.print(" 1'st sunrise ");
          if (hourc1on < 10)
            lcd.print("0");
          lcd.print(hourc1on);
          lcd.print(":");
          if (minc1on < 10)
            lcd.print("0");
          lcd.print(minc1on);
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
              menu = 20;
              loop();
              return;
            }
          if (butonID==3)
            {
              butonID = -1;
              menu = 21;
              loop();
              return;
            }
          delay(programdelay);
        }
      while (subrutine = 1);
  }
