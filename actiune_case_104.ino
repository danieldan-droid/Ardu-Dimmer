void actiunecase104()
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
            menu = 100;
            loop();
            return;
          }
      if (butonID==2)
          {
            butonID = -1;
            mb.loop();
            lcd.setCursor(14,2);
            lcd.print(">     ");
            led4power +=5 ;
            analogWrite(Led4, led4power);
            if (led4power > 255)
              {
                led4power = 0;
              }
          }
      if (butonID==1)
          {
            butonID = -1;
            mb.loop();
            lcd.setCursor(14,2);
            lcd.print(">     ");
            led4power -=5 ;
            analogWrite(Led4, led4power);
            if (led4power < 0)
              {
                led4power = 255;
              }  
          }
      if (butonID==3)
          {
            butonID = -1;
            EEPROM.write(64, led4power);
            EEPROM.commit();
            TARGET_BRIGHTNESS_L4 = led4power;
            mb.loop();
            storebuzz();
            subrutine = 0;
            actiunecase100();
            afcase103();
            loop();
            return;
          }
      lcd.setCursor(15,2);
      lcd.print(led4power);
      delay(programdelay);
    }
    while (subrutine = 1);
 }
