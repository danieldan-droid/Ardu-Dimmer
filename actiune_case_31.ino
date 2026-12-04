void actiunecase31()
 {
  do
    {
      mb.loop();
      lcd.setCursor(14,1);
      if (hourc2on < 10)
            lcd.print("0");
      lcd.print(hourc2on);
      if (butonID==4)
          {
            butonID = -1;
            menu = 30;
            loop();
            return;
          }
      if (butonID==2)
          {
            butonID = -1;
            hourc2on++;
            if (hourc2on > 23)
              {
                hourc2on = 0;
              }
          }
      if (butonID==1)
          {
            butonID = -1;
            hourc2on--;
            if (hourc2on < 0)
              {
                hourc2on = 23;
              }
          }
      if (butonID==3)
          {
            butonID = -1;
            afcase32();
            actiunecase32();
            return;
          } 
      else
          {
            delay(programdelay);
          }
    }
    while (subrutine = 1);
 }
