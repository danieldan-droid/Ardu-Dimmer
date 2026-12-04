void actiunecase15()
 {
            mb.loop();
            lcd.clear();
            led1state = EEPROM.read(41);
            led2state = EEPROM.read(42);
            led3state = EEPROM.read(43);
            led4state = EEPROM.read(44);
            maxledstate = EEPROM.read(45);
            lcd.setCursor(1,1);
            lcd.print("L1=");
              if (led1state == 0)
                {
                  lcd.print("Auto");
                }
              if (led1state == 1)
                {
                  lcd.print("Off");
                }
              if (led1state == 2)
                {
                  lcd.print("Night");
                }
            lcd.setCursor(12,1);
            lcd.print("L2=");
              if (led2state == 0)
                {
                  lcd.print("Auto");
                }
              if (led2state == 1)
                {
                  lcd.print("Off");
                }
              if (led2state == 2)
                {
                  lcd.print("Night");
                }
            lcd.setCursor(1,2);
            lcd.print("L3=");
              if (led3state == 0)
                {
                  lcd.print("Auto");
                }
              if (led3state == 1)
                {
                  lcd.print("Off");
                }
              if (led3state == 2)
                {
                  lcd.print("Night");
                }
            lcd.setCursor(12,2);
            lcd.print("L4=");
              if (led4state == 0)
                {
                  lcd.print("Auto");
                }
              if (led4state == 1)
                {
                  lcd.print("Off");
                }
              if (led4state == 2)
                {
                  lcd.print("Night");
                }
 }
