void actiunecase91()
{
  do
  {
  versiune = EEPROM.read(100); //versiune 4
  license = EEPROM.read(200); //licenta 128
  payloadlic = EEPROM.read(205);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(" http://niel.com.ro ");
  lcd.setCursor(0, 1);
  lcd.print("V.= ");
  lcd.print(FirmwareVer);
  lcd.setCursor(0, 2);
  lcd.print(" ");
  lcd.print(WiFi.macAddress());
  lcd.setCursor(0, 3);
  lcd.print("License = ");
  if (payloadlic == 1)
    {
      lcd.print("STARTER");
    }
  else if (payloadlic == 2)
    {
      lcd.print("ADVANCED");
    }
  else if (payloadlic == 3)
    {
      lcd.print("DEVELOPER");
    }
  else
    {
      lcd.print("inactive");
    }
  delay(5000);
  lcd.clear();
  menu = 91;
  loop();
  return;
}
while (subrutine = 1);
}
