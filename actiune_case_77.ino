void actiunecase77() {
  Val=1;
  Wire.beginTransmission (TEMP_SENSOR_ADDRESS);
  Wire.write (Val);
  Wire.endTransmission ();
  Serial.println();
  Serial.print("Val: ");
  Serial.print(Val);
  Serial.println();
  Wire.requestFrom(8, 5);    // request 3 bytes from slave device #8
  int i=0; //counter for each bite as it arrives
  while (Wire.available()) { 
    t[i] = Wire.read(); // every character that arrives it put in order in the empty array "t"
    i=i+1;
  }
  Serial.println("Data: ");
  Serial.print(t);   //shows the data in the array t
  if (strcmp(t, "tsens") == 0)
    {
      lcd.setCursor(0,2);
      lcd.print("    !!!! OK !!!     ");
      doublebuzz();
      EEPROM.write(55, 1); //maxlcdTimeout
      Serial.println();
      Serial.print("-------------- Temperature sensor Ok !!!! --------------");
      Serial.println();
      tempstatus = 1;
    }
  else
    {
      lcd.setCursor(0,2);
      lcd.print("    !!! FAIL !!!    ");
      errorbuzz();
      EEPROM.write(55, 0); //maxlcdTimeout
      Serial.println();
      Serial.print("-------------- Temperature sensor Ok !!!! --------------");
      Serial.println();
      tempstatus = 0;
    }
  delay(500); //give some time to relax
  Val=0;
  Wire.beginTransmission (TEMP_SENSOR_ADDRESS);
  Wire.write (Val);
  Wire.endTransmission ();
  Serial.println();
  Serial.print("Val: ");
  Serial.print(Val);
  Serial.println();
}
