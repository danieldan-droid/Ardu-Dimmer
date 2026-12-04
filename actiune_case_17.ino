void actiunecase17()
 {
  mb.loop();
  do
    {
      mb.loop();
      lcd.setCursor(11,1);
      lcd.print(" ");
      lcd.setCursor(14,1);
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
            lcd.setCursor(14,1);
            lcd.print(">     ");
            led2state++;
            if (led2state > maxledstate)
              {
                led2state = maxledstate;
              }
          }
      if (butonID==1)
          {
            butonID = -1;
            mb.loop();
            lcd.setCursor(14,1);
            lcd.print(">     ");
            led2state--;
            if (led2state < 0)
              {
                led2state = 0;
              }  
          }
      if (butonID==3)
          {
            butonID = -1;
            mb.loop();
            EEPROM.write(42, led2state);
            EEPROM.commit();
            storebuzz();
            subrutine = 0;
            actiunecase15();
            afcase17();
            loop();
            return;
          }
      lcd.setCursor(15,1);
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
      delay(programdelay);
    }
    while (subrutine = 1);
 }
