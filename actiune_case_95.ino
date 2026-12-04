void actiunecase95()
{
  lcd.clear();
  lcd.setCursor(0,1);
  lcd.print(" ---- DELETING ---- ");
  lcd.setCursor(0,2);
  lcd.print("    Please wait!    ");

  EEPROM.begin(512);
  for (int i = 0 ; i < 90 ; i++) {
    EEPROM.write(i, 0);
  }

  WiFiManager wifiManager;
  wifiManager.resetSettings();
  delay(1500);
  doublebuzz();
  lcd.clear();
  ESP.restart();
}
