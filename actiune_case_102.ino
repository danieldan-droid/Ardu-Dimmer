void actiunecase102()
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
            menu = 100;
            loop();
            return;
          }
      if (butonID==2)
          {
            butonID = -1;
            mb.loop();
            lcd.setCursor(14,1);
            lcd.print(">     ");
            led2power += 5;
            analogWrite(Led2, led2power);
            if (led2power > 255)
              {
                led2power = 0;
              }
          }
      if (butonID==1)
          {
            butonID = -1;
            mb.loop();
            lcd.setCursor(14,1);
            lcd.print(">     ");
            led2power -=5 ;
            analogWrite(Led2, led2power);
            if (led2power < 0)
              {
                led2power = 255;
              }  
          }
      if (butonID==3)
          {
            butonID = -1;
            EEPROM.write(62, led2power);
            EEPROM.commit();
            TARGET_BRIGHTNESS_L2 = led2power;
            mb.loop();
            storebuzz();
            subrutine = 0;
            actiunecase100();
            afcase102();
            loop();
            return;
          }
      lcd.setCursor(15,1);
      lcd.print(led2power);
      delay(programdelay);
    }
    while (subrutine = 1);
 }
