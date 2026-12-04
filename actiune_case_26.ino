void actiunecase26()
 {
  do
    {
      mb.loop();
      lcd.setCursor(14,1);
      if (hourc1off < 10)
            lcd.print("0");
      lcd.print(hourc1off);
      if (butonID==4)
          {
            butonID = -1;
            menu = 25;
            loop();
            return;
          }
      if (butonID==2)
          {
            butonID = -1;
            hourc1off++;
            if (hourc1off > 23)
              {
                hourc1off = 0;
              }
          }
      if (butonID==1)
          {
            butonID = -1;
            hourc1off--;
            if (hourc1off < 0)
              {
                hourc1off = 23;
              }
          }
      if (butonID==3)
          {
            butonID = -1;
            afcase27();
            actiunecase27();
            return;
          } 
      else
          {
            delay(programdelay);
          }
    }
    while (subrutine = 1);
 }
