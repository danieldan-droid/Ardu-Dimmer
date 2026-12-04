void actiunecase19()
 {
  mb.loop();
  do
    {
      mb.loop();
      lcd.setCursor(11,2);
      lcd.print(" ");
      lcd.setCursor(14,2);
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
            lcd.setCursor(14,2);
            lcd.print(">     ");
            led4state++;
            if (led4state > maxledstate)
              {
                led4state = maxledstate;
              }
          }
      if (butonID==1)
          {
            butonID = -1;
            mb.loop();
            lcd.setCursor(14,2);
            lcd.print(">     ");
            led4state--;
            if (led4state < 0)
              {
                led4state = 0;
              }  
          }
      if (butonID==3)
          {
            butonID = -1;
            mb.loop();
            EEPROM.write(44, led4state);
            EEPROM.commit();
            storebuzz();
            subrutine = 0;
            actiunecase15();
            afcase19();
            loop();
            return;
          }
      lcd.setCursor(15,2);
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
      delay(programdelay);
    }
    while (subrutine = 1);
 }
