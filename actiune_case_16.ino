void actiunecase16()
 {
  mb.loop();
  do
    {
      mb.loop();
      lcd.setCursor(0,1);
      lcd.print(" ");
      lcd.setCursor(3,1);
      lcd.print(">");
      if (butonID==4)
          {
            butonID = -1;
            mb.loop();
            menu = 15;
            loop();
            return;
          }
      if (butonID==2)
          {
            butonID = -1;
            mb.loop();
            lcd.setCursor(3,1);
            lcd.print(">     ");
            led1state++;
            if (led1state > maxledstate)
              {
                led1state = maxledstate;
              }
          }
      if (butonID==1)
          {
            butonID = -1;
            mb.loop();
            lcd.setCursor(3,1);
            lcd.print(">     ");
            led1state--;
            if (led1state < 0)
              {
                led1state = 0;
              }  
          }
      if (butonID==3)
          {
            butonID = -1;
            EEPROM.write(41, led1state);
            EEPROM.commit();
            mb.loop();
            storebuzz();
            subrutine = 0;
            actiunecase15();
            afcase16();
            loop();
            return;
          }
      lcd.setCursor(4,1);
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
      delay(programdelay);
    }
    while (subrutine = 1);
 }
