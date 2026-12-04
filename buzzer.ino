void storebuzz()
  {
    //mb.loop();
    lcd.clear();
    lcd.setCursor(0,1);
    lcd.print("****** STORED ******");
    analogWrite(statusled, HIGH);
    if (donoise == 1)
      {
        tone(buzzer, 1250); // Send 1KHz sound signal...
        delay(100);        // ...for 1 sec
        noTone(buzzer);
        delay(100);
        tone(buzzer, 1500); // Send 1KHz sound signal...
        delay(100);
        noTone(buzzer);     // Stop sound...
        delay(100);
        tone(buzzer, 1750); // Send 1KHz sound signal...
        delay(100);
        noTone(buzzer);     // Stop sound...
      }
    else
      {
        delay(storedelay);
      }
    analogWrite(statusled, LOW);
    lcd.clear();
  }

void storebuzz2()
  {
    //mb.loop();
    if (donoise == 1)
      {
        tone(buzzer, 1250); // Send 1KHz sound signal...
        delay(100);        // ...for 1 sec
        noTone(buzzer);
        delay(100);
        tone(buzzer, 1500); // Send 1KHz sound signal...
        delay(100);
        noTone(buzzer);     // Stop sound...
        delay(100);
        tone(buzzer, 1750); // Send 1KHz sound signal...
        delay(100);
        noTone(buzzer);     // Stop sound...
      }
    else
      {
        delay(storedelay);
      }
    lcd.clear();
  }

void storebuzzeeprom()
  {
    //mb.loop();
    lcd.clear();
    lcd.setCursor(0,1);
    lcd.print("**** WeB STORED ****");
    if (donoise == 1)
      {
        tone(buzzer, 1250); // Send 1KHz sound signal...
        delay(100);        // ...for 1 sec
        noTone(buzzer);
        delay(100);
        tone(buzzer, 1250); // Send 1KHz sound signal...
        delay(100);
        noTone(buzzer);     // Stop sound...
        delay(100);
        tone(buzzer, 1750); // Send 1KHz sound signal...
        delay(100);
        noTone(buzzer);     // Stop sound...
      }
    else
      {
        delay(storedelay);
      }
    delay(1000);
    lcd.clear();
  }

void doublebuzz()
  {
    if (donoise == 1)
      {
        tone(buzzer, 1250); // Send 1KHz sound signal...
        delay(100);        // ...for 1 sec
        noTone(buzzer);
        delay(100);
        tone(buzzer, 1500); // Send 1KHz sound signal...
        delay(100);
        noTone(buzzer);     // Stop sound...
      }
    else
      {
        delay(storedelay);
      }
  }

void errorbuzz()
  {
    if (donoise == 1)
      {
        tone(buzzer, 1000); // Send 1KHz sound signal...
        delay(50);        // ...for 1 sec
        noTone(buzzer);     // Stop sound...
        delay(50);        // ...for 1 sec
        tone(buzzer, 1000); // Send 1KHz sound signal...
        delay(50);        // ...for 1 sec
        noTone(buzzer);     // Stop sound...
        delay(50);        // ...for 1 sec
        tone(buzzer, 1000); // Send 1KHz sound signal...
        delay(50);        // ...for 1 sec
        noTone(buzzer);     // Stop sound...
        delay(50);        // ...for 1 sec
        tone(buzzer, 1000); // Send 1KHz sound signal...
        delay(50);        // ...for 1 sec
        noTone(buzzer);     // Stop sound...
        delay(50);        // ...for 1 sec
        tone(buzzer, 1000); // Send 1KHz sound signal...
        delay(50);        // ...for 1 sec
        noTone(buzzer);     // Stop sound...
      }
    else
      {
        delay(storedelay);
      }
  }
