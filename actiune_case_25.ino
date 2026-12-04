void actiunecase25()
  {
    hourc1off = EEPROM.read(12);
    minc1off = EEPROM.read(13);
    lcd.setCursor(0,1);
    lcd.print("                    ");
    lcd.setCursor(0,1);
    lcd.print("                    ");
    mb.loop();
      do
        {
          mb.loop();
          lcd.setCursor(0,0);
          lcd.print("  1'st sunset ");
          if (hourc1off < 10)
            lcd.print("0");
          lcd.print(hourc1off);
          lcd.print(":");
          if (minc1off < 10)
            lcd.print("0");
          lcd.print(minc1off);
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
              menu = 25;
              loop();
              return;
            }
          if (butonID==3)
            {
              butonID = -1;
              menu = 26;
              loop();
              return;
            }
          delay(programdelay);
        }
      while (subrutine = 1);
  }
