void actiunecase21()
 {
  do
    {
      mb.loop();
      lcd.setCursor(14,1);
      if (hourc1on < 10)
            lcd.print("0");
      lcd.print(hourc1on);
      if (butonID==4)
          {
            butonID = -1;
            menu = 20;
            loop();
            return;
          }
      if (butonID==2)
          {
            butonID = -1;
            hourc1on++;
            if (hourc1on > 23)
              {
                hourc1on = 0;
              }
          }
      if (butonID==1)
          {
            butonID = -1;
            hourc1on--;
            if (hourc1on < 0)
              {
                hourc1on = 23;
              }
          }
      if (butonID==3)
          {
            butonID = -1;
            afcase22();
            actiunecase22();
            return;
          } 
      else
          {
            delay(programdelay);
          }
    }
    while (subrutine = 1);
 }
