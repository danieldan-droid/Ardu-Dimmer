void actiunecase36()
 {
  do
    {
      mb.loop();
      lcd.setCursor(14,1);
      if (hourc2off < 10)
            lcd.print("0");
      lcd.print(hourc2off);
      if (butonID==4)
          {
            butonID = -1;
            menu = 35;
            loop();
            return;
          }
      if (butonID==2)
          {
            butonID = -1;
            hourc2off++;
            if (hourc2off > 23)
              {
                hourc2off = 0;
              }
          }
      if (butonID==1)
          {
            butonID = -1;
            hourc2off--;
            if (hourc2off < 0)
              {
                hourc2off = 23;
              }
          }
      if (butonID==3)
          {
            butonID = -1;
            afcase37();
            actiunecase37();
            return;
          } 
      else
          {
            delay(programdelay);
          }
    }
    while (subrutine = 1);
 }
