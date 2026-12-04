void actiunecase103()
 {
  mb.loop();
  do
    {
      mb.loop();
      lcd.setCursor(0,2);
      lcd.print(" ");
      lcd.setCursor(3,2);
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
            lcd.setCursor(3,2);
            lcd.print(">     ");
            led3power +=5 ;
            analogWrite(Led3, led3power);
            if (led3power > 255)
              {
                led3power = 0;
              }
          }
      if (butonID==1)
          {
            butonID = -1;
            mb.loop();
            lcd.setCursor(3,2);
            lcd.print(">     ");
            led3power -=5 ;
            analogWrite(Led3, led3power);
            if (led3power < 0)
              {
                led3power = 255;
              }  
          }
      if (butonID==3)
          {
            butonID = -1;
            EEPROM.write(63, led3power);
            EEPROM.commit();
            TARGET_BRIGHTNESS_L3 = led3power;
            mb.loop();
            storebuzz();
            subrutine = 0;
            actiunecase100();
            afcase103();
            loop();
            return;
          }
      lcd.setCursor(4,2);
      lcd.print(led3power);
      delay(programdelay);
    }
    while (subrutine = 1);
 }
