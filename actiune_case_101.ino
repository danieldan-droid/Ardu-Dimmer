void actiunecase101()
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
            menu = 100;
            loop();
            return;
          }
      if (butonID==2)
          {
            butonID = -1;
            mb.loop();
            lcd.setCursor(3,1);
            lcd.print(">     ");
            led1power += 5;
            analogWrite(Led1, led1power);
            if (led1power > 255)
              {
                led1power = 0;
              }
          }
      if (butonID==1)
          {
            butonID = -1;
            mb.loop();
            lcd.setCursor(3,1);
            lcd.print(">     ");
            led1power -=5 ;
            analogWrite(Led1, led1power);
            if (led1power < 0)
              {
                led1power = 255;
              }  
          }
      if (butonID==3)
          {
            butonID = -1;
            EEPROM.write(61, led1power);
            EEPROM.commit();
            TARGET_BRIGHTNESS_L1 = led1power;
            mb.loop();
            storebuzz();
            subrutine = 0;
            actiunecase100();
            afcase101();
            loop();
            return;
          }
      lcd.setCursor(4,1);
      lcd.print(led1power);
      
      delay(programdelay);
    }
    while (subrutine = 1);
 }
