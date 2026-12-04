void actiunecase100()
 {
            mb.loop();
            lcd.clear();
            led1power = EEPROM.read(61);
            led2power = EEPROM.read(62);
            led3power = EEPROM.read(63);
            led4power = EEPROM.read(64);
            analogWrite(Led1, led1power);
            analogWrite(Led2, led2power);
            analogWrite(Led3, led3power);
            analogWrite(Led4, led4power);
            //maxledpower = EEPROM.read(45);
            lcd.setCursor(1,1);
            lcd.print("W =");
            lcd.print(led1power);
            lcd.setCursor(12,1);
            lcd.print("R =");
            lcd.print(led2power);
            lcd.setCursor(1,2);
            lcd.print("G =");
            lcd.print(led3power);
            lcd.setCursor(12,2);
            lcd.print("B =");
            lcd.print(led4power);
 }
