void downmenu()
{
lastLCDUpdateTime = millis();
if (backlcdled == 0)
  {
    lcd.noBacklight();
  }
if (backlcdled == 1)
  {
    lcd.backlight();
  }
lcd.setCursor(0,3);
lcd.print("<-> <+>   <ENT>  <X>");
}

void afcase1()
{
lcd.setCursor(0,0);
lcd.print("                    ");
lcd.setCursor(0,1);
lcd.print("*   Light On/Off   *");
lcd.setCursor(0,2);
lcd.print("                    ");
lcd.setCursor(0,3);
lcd.print("                    ");
}

void afcase5()
{
lcd.setCursor(0,0);
lcd.print("***** Settings *****");
lcd.setCursor(0,1);
lcd.print("* Lights operation *");
lcd.setCursor(0,2);
lcd.print("                    ");
downmenu();
}

void afcase10()
{
rampTime = EEPROM.read(50);
maxrampTime = EEPROM.read(51);
lcd.setCursor(0,0);
lcd.print("* Lights operation *");
lcd.setCursor(0,1);
lcd.print("   Fade time = ");
if (rampTime < 10)
  lcd.print(" ");
lcd.print(rampTime);
lcd.print("   ");
lcd.setCursor(0,2);
lcd.print("      Change ?      ");
downmenu();
}

void afcase11()
{
nightbright = EEPROM.read(20);
lcd.setCursor(0,0);
lcd.print("* Lights operation *");
lcd.setCursor(0,1);
lcd.print(" Night power = ");
if (nightbright < 10)
  lcd.print(" ");
lcd.print(nightbright);
lcd.print("%  ");
lcd.setCursor(0,2);
lcd.print("      Change ?      ");
downmenu();
}

void afcase15()
{
lcd.setCursor(0,0);
lcd.print("* Lights operation *");
lcd.setCursor(0,1);
lcd.print("  Led channel mode  ");
lcd.setCursor(0,2);
lcd.print("      Change ?      ");
downmenu();
}

void afcase16()
{
lcd.setCursor(0,0);
lcd.print("  Led channel mode  ");
lcd.setCursor(0,1);
lcd.print(">");
lcd.setCursor(1,1);
lcd.print("L1=");
  if (led1state == 0)
    {
      lcd.print("Auto");
    }
  if (led1state == 1)
    {
      lcd.print("Off");
    }
  if (led1state == 2)
    {
      lcd.print("Night");
    }
lcd.setCursor(11,1);
lcd.print(" ");
lcd.setCursor(0,2);
lcd.print(" ");
lcd.setCursor(11,2);
lcd.print(" ");
downmenu();
}

void afcase17()
{
lcd.setCursor(0,0);
lcd.print("  Led channel mode  ");
lcd.setCursor(0,1);
lcd.print(" ");
lcd.setCursor(11,1);
lcd.print(">");
lcd.setCursor(0,2);
lcd.print(" ");
lcd.setCursor(11,2);
lcd.print(" ");
downmenu();
}

void afcase18()
{
lcd.setCursor(0,0);
lcd.print("  Led channel mode  ");
lcd.setCursor(0,1);
lcd.print(" ");
lcd.setCursor(11,1);
lcd.print(" ");
lcd.setCursor(0,2);
lcd.print(">");
lcd.setCursor(11,2);
lcd.print(" ");
downmenu();
}

void afcase19()
{
lcd.setCursor(0,0);
lcd.print("  Led channel mode  ");
lcd.setCursor(0,1);
lcd.print(" ");
lcd.setCursor(11,1);
lcd.print(" ");
lcd.setCursor(0,2);
lcd.print(" ");
lcd.setCursor(11,2);
lcd.print(">");
downmenu();
}

void afcase20()
{
hourc1on = EEPROM.read(10);
minc1on = EEPROM.read(11);
lcd.setCursor(0,0);
lcd.print("* Lights operation *");
lcd.setCursor(0,1);
lcd.print(" 1'st sunrise ");
if (hourc1on < 10)
  lcd.print("0");
lcd.print(hourc1on);
lcd.print(":");
if (minc1on < 10)
  lcd.print("0");
lcd.print(minc1on);
lcd.setCursor(19,1);
lcd.print(" ");
lcd.setCursor(0,2);
lcd.print("      Change ?      ");
downmenu();
}

void afcase21()
{
lcd.setCursor(0,0);
lcd.print("* Lights operation *");
lcd.setCursor(0,1);
lcd.print(" 1'st sunrise ");
lcd.setCursor(0,2);
lcd.print("                    ");
lcd.setCursor(14,2);
lcd.print("^^");
downmenu();
}

void afcase22()
{
lcd.setCursor(0,0);
lcd.print("* Lights operation *");
lcd.setCursor(0,1);
lcd.print(" 1'st sunrise ");
lcd.setCursor(0,2);
lcd.print("                    ");
lcd.setCursor(17,2);
lcd.print("^^");
downmenu();
}

void afcase25()
{
hourc1off = EEPROM.read(12);
minc1off = EEPROM.read(13);
lcd.setCursor(0,0);
lcd.print("* Lights operation *");
lcd.setCursor(0,1);
lcd.print("  1'st sunset ");
if (hourc1off < 10)
  lcd.print("0");
lcd.print(hourc1off);
lcd.print(":");
if (minc1off < 10)
  lcd.print("0");
lcd.print(minc1off);
lcd.setCursor(19,1);
lcd.print(" ");
lcd.setCursor(0,2);
lcd.print("      Change ?      ");
downmenu();
}

void afcase26()
{
lcd.setCursor(0,0);
lcd.print("* Lights operation *");
lcd.setCursor(0,1);
lcd.print("  1'st sunset ");
lcd.setCursor(0,2);
lcd.print("                    ");
lcd.setCursor(14,2);
lcd.print("^^");
downmenu();
}

void afcase27()
{
lcd.setCursor(0,0);
lcd.print("* Lights operation *");
lcd.setCursor(0,1);
lcd.print("  1'st sunset ");
lcd.setCursor(0,2);
lcd.print("                    ");
lcd.setCursor(17,2);
lcd.print("^^");
downmenu();
}

void afcase30()
{
hourc2on = EEPROM.read(14);
minc2on = EEPROM.read(15);
lcd.setCursor(0,0);
lcd.print("* Lights operation *");
lcd.setCursor(0,1);
lcd.print(" 2'nd sunrise ");
if (hourc2on < 10)
  lcd.print("0");
lcd.print(hourc2on);
lcd.print(":");
if (minc2on < 10)
  lcd.print("0");
lcd.print(minc2on);
lcd.setCursor(19,1);
lcd.print(" ");
lcd.setCursor(0,2);
lcd.print("      Change ?      ");
downmenu();
}

void afcase31()
{
lcd.setCursor(0,0);
lcd.print("* Lights operation *");
lcd.setCursor(0,1);
lcd.print(" 2'nd sunrise ");
lcd.setCursor(0,2);
lcd.print("                    ");
lcd.setCursor(14,2);
lcd.print("^^");
downmenu();
}

void afcase32()
{
lcd.setCursor(0,0);
lcd.print("* Lights operation *");
lcd.setCursor(0,1);
lcd.print(" 2'nd sunrise ");
lcd.setCursor(0,2);
lcd.print("                    ");
lcd.setCursor(17,2);
lcd.print("^^");
downmenu();
}

void afcase35()
{
hourc2off = EEPROM.read(16);
minc2off = EEPROM.read(17);
lcd.setCursor(0,0);
lcd.print("* Lights operation *");
lcd.setCursor(0,1);
lcd.print("  2'nd sunset ");
if (hourc2off < 10)
  lcd.print("0");
lcd.print(hourc2off);
lcd.print(":");
if (minc2off < 10)
  lcd.print("0");
lcd.print(minc2off);
lcd.setCursor(19,1);
lcd.print(" ");
lcd.setCursor(0,2);
lcd.print("      Change ?      ");
downmenu();
}

void afcase36()
{
lcd.setCursor(0,0);
lcd.print("* Lights operation *");
lcd.setCursor(0,1);
lcd.print("  2'nd sunset ");
lcd.setCursor(0,2);
lcd.print("                    ");
lcd.setCursor(14,2);
lcd.print("^^");
downmenu();
}

void afcase37()
{
lcd.setCursor(0,0);
lcd.print("* Lights operation *");
lcd.setCursor(0,1);
lcd.print("  2'nd sunset ");
lcd.setCursor(0,2);
lcd.print("                    ");
lcd.setCursor(17,2);
lcd.print("^^");
downmenu();
}

void afcase40()
{
lcd.setCursor(0, 0);
lcd.print("***** Settings *****");
lcd.setCursor(0, 1);
lcd.print("** Network  setup **");
downmenu();
}

void afcase45()
{
lcd.setCursor(0, 0);
lcd.print("** Network  setup **");
lcd.setCursor(0, 1);
lcd.print("** WiFi  settings **");
lcd.setCursor(0, 2);
lcd.print("                    ");
downmenu();
}

void afcase47()
{
lcd.setCursor(0, 0);
lcd.print("** WiFi  settings **");
lcd.setCursor(0, 1);
lcd.print("**   Wifi = ");
  if (wifiautocon == 0)
    lcd.print("OFF   **");
  if (wifiautocon == 1)
    lcd.print("ON    **");
lcd.setCursor(0,2);
lcd.print("      Change ?      ");
downmenu();
}

void afcase50()
{
lcd.setCursor(0, 0);
lcd.print("** WiFi  settings **");
lcd.setCursor(0, 1);
lcd.print("**   IP  Config   **");
lcd.setCursor(0, 2);
lcd.print("       View ?       ");
downmenu();
}

void afcase55()
{
lcd.setCursor(0, 0);
lcd.print("***** Settings *****");
lcd.setCursor(0, 1);
lcd.print("**   Clock setup  **");
downmenu();
}

void afcase56()
{
lcd.setCursor(0, 0);
lcd.print("**   Clock setup  **");
lcd.setCursor(0, 1);
lcd.print("****   Get NTP  ****");
downmenu();
}

void afcase60()
{
lcd.setCursor(0, 0);
lcd.print("**   Clock setup  **");
lcd.setCursor(0, 1);
lcd.print("* Input new hour ***");
downmenu();
}

void afcase61()
{
lcd.setCursor(0, 0);
lcd.print("**   Clock setup  **");
lcd.setCursor(0, 1);
lcd.print("* Input new minute *");
downmenu();
}

void afcase62()
{
lcd.setCursor(0, 0);
lcd.print("**   Clock setup  **");
lcd.setCursor(0, 1);
lcd.print("* Input new year ***");
downmenu();
}

void afcase63()
{
lcd.setCursor(0, 0);
lcd.print("**   Clock setup  **");
lcd.setCursor(0, 1);
lcd.print("* Input new month **");
downmenu();
}

void afcase64()
{
lcd.setCursor(0, 0);
lcd.print("**   Clock setup  **");
lcd.setCursor(0, 1);
lcd.print("* Input new day ****");
downmenu();
}

void afcase70()
{
lcd.setCursor(0, 0);
lcd.print("***** Settings *****");
lcd.setCursor(0, 1);
lcd.print("*** Device setup ***");
downmenu();
}

void afcase71()
{
backlcdled = EEPROM.read(18);
lcd.setCursor(0,0);
lcd.print("*** Device setup ***");
lcd.setCursor(0,1);
lcd.print("   LCD light = ");
if (backlcdled == 0)
  lcd.print("OFF");
else if (backlcdled == 1)
  lcd.print("ON ");
lcd.print("  ");
lcd.setCursor(0,2);
lcd.print("      Change ?      ");
downmenu();
}

void afcase72()
{
donoise = EEPROM.read(19);
lcd.setCursor(0,0);
lcd.print("*** Device setup ***");
lcd.setCursor(0,1);
lcd.print("     Speaker = ");
if (donoise == 0)
  lcd.print("OFF");
else if (donoise == 1)
  lcd.print("ON ");
lcd.print("  ");
lcd.setCursor(0,2);
lcd.print("      Change ?      ");
downmenu();
}

void afcase73()
{
showl = EEPROM.read(20);
lcd.setCursor(0,0);
lcd.print("*** Device setup ***");
lcd.setCursor(0,1);
lcd.print("Show L power = ");
if (showl == 0)
  lcd.print("OFF");
else if (showl == 1)
  lcd.print("ON ");
lcd.print("  ");
lcd.setCursor(0,2);
lcd.print("      Change ?      ");
downmenu();
}

void afcase74()
{
checkupg = EEPROM.read(22);
lcd.setCursor(0,0);
lcd.print("*** Device setup ***");
lcd.setCursor(0,1);
lcd.print("Auto Upgrade = ");
if (checkupg == 0)
  lcd.print("OFF");
else if (checkupg == 1)
  lcd.print("ON ");
lcd.print("  ");
lcd.setCursor(0,2);
lcd.print("      Change ?      ");
downmenu();
}

void afcase75()
{
lcd.setCursor(0,0);
lcd.print("*** Device setup ***");
lcd.setCursor(0,1);
lcd.print("Check for upg. now ?");
lcd.setCursor(0,2);
lcd.print("                    ");
downmenu();
}

void afcase76()
{
lcdTimeout = EEPROM.read(53);
maxlcdTimeout = EEPROM.read(54);
lcd.setCursor(0,0);
lcd.print("*** Device setup ***");
lcd.setCursor(0,1);
lcd.print("LCDBackLight = ");
if (lcdTimeout < 10)
  lcd.print(" ");
lcd.print(lcdTimeout);
lcd.print("   ");
lcd.setCursor(0,2);
lcd.print("      Change ?      ");
downmenu();
}

void afcase77()
{
lcd.setCursor(0,0);
lcd.print("*** Device setup ***");
lcd.setCursor(0,1);
lcd.print("Check temp. sensor ?");
lcd.setCursor(0,2);
lcd.print("                    ");
downmenu();
}

void afcase78()
{
showt = EEPROM.read(23);
lcd.setCursor(0,0);
lcd.print("*** Device setup ***");
lcd.setCursor(0,1);
lcd.print(" Show Temp.  = ");
if (showt == 0)
  lcd.print("OFF");
else if (showt == 1)
  lcd.print("ON ");
lcd.print("  ");
lcd.setCursor(0,2);
lcd.print("      Change ?      ");
downmenu();
}

void afcase79()
{
mintemp = EEPROM.read(24);
maxtemp = EEPROM.read(25);
lcd.setCursor(0,0);                  ///// 012345678901234567890
lcd.print("**  Temperatures  **");   ///// Min= 20.00 Max= 30.00
lcd.setCursor(0,1);
lcd.print(" Min= ");
if (mintemp < 10)
  lcd.print(" ");
lcd.print(mintemp);
lcd.print(" ");
lcd.setCursor(8,1);
lcd.print("   Max= ");
if (maxtemp < 10)
  lcd.print(" ");
lcd.print(maxtemp);
lcd.print(" ");
lcd.setCursor(0,2);
lcd.print("      Change ?      ");
downmenu();
}

void afcase90()
{
lcd.setCursor(0, 0);
lcd.print("***** Settings *****");
lcd.setCursor(0, 1);
lcd.print("****   Credit  *****");
downmenu();
}

void afcase91()
{
lcd.setCursor(0, 0);
lcd.print("****   Credit  *****");
lcd.setCursor(0, 1);
lcd.print("*****   About  *****");
downmenu();
}

void afcase92()
{
lcd.setCursor(0, 0);
lcd.print("**** Developer *****");
lcd.setCursor(0, 1);
lcd.print("** Restore EEPROM **");
downmenu();
}

void afcase95()
{
lcd.setCursor(0, 0);
lcd.print("***** Settings *****");
lcd.setCursor(0, 1);
lcd.print("** Factory reset! **");
downmenu();
}

void afcase100()
{
lcd.setCursor(0,0);
lcd.print("* Lights operation *");
lcd.setCursor(0,1);
lcd.print("    Led max power   ");
lcd.setCursor(0,2);
lcd.print("      Change ?      ");
downmenu();
}

void afcase101()
{
lcd.setCursor(0,0);
lcd.print("    Led max power   ");
lcd.setCursor(0,1);
lcd.print(">");
lcd.setCursor(11,1);
lcd.print(" ");
lcd.setCursor(0,2);
lcd.print(" ");
lcd.setCursor(11,2);
lcd.print(" ");
downmenu();
}

void afcase102()
{
lcd.setCursor(0,0);
lcd.print("    Led max power   ");
lcd.setCursor(0,1);
lcd.print(" ");
lcd.setCursor(11,1);
lcd.print(">");
lcd.setCursor(0,2);
lcd.print(" ");
lcd.setCursor(11,2);
lcd.print(" ");
downmenu();
}

void afcase103()
{
lcd.setCursor(0,0);
lcd.print("    Led max power   ");
lcd.setCursor(0,1);
lcd.print(" ");
lcd.setCursor(11,1);
lcd.print(" ");
lcd.setCursor(0,2);
lcd.print(">");
lcd.setCursor(11,2);
lcd.print(" ");
downmenu();
}

void afcase104()
{
lcd.setCursor(0,0);
lcd.print("    Led max power   ");
lcd.setCursor(0,1);
lcd.print(" ");
lcd.setCursor(11,1);
lcd.print(" ");
lcd.setCursor(0,2);
lcd.print(" ");
lcd.setCursor(11,2);
lcd.print(">");
downmenu();
}
