bool scanAndInitializeLCD(int address) {
  Wire.beginTransmission(address);
  byte error = Wire.endTransmission();

  if (error == 0) {
    Serial.print("Dispozitiv I2C gasit la adresa 0x");
    Serial.println(address, HEX);
    return true;
  }

  return false;
}

void initializeLCD() {
  lcd.begin(20, 4);
  lcd.backlight();
  lcd.clear();
  logo();
}

void testsensors()
  {
  Val=1;
  Wire.beginTransmission (TEMP_SENSOR_ADDRESS);
  Wire.write (Val);
  Wire.endTransmission ();
  Serial.println();
  Serial.print("Check temp sensor: ");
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
      EEPROM.write(55, 1); //maxlcdTimeout
      Serial.println();
      Serial.print("-------------- Temperature sensor Ok !!!! --------------");
      Serial.println();
      tempstatus = 1;
      doublebuzz();
    }
  else
    {
      EEPROM.write(55, 0); //maxlcdTimeout
      Serial.println();
      Serial.print("-------------- Temperature sensor FAIL !!!! --------------");
      Serial.println();
      errorbuzz();
      tempstatus = 0;
    }
  delay(500); //give some time to relax
  Val=0;
  }


void temprequest() {
  unsigned long currentMillis = millis();
  if (currentMillis - prvMillis >= tempcheckinterval)
    {
      prvMillis = currentMillis;
      Val=2;
      Wire.beginTransmission (TEMP_SENSOR_ADDRESS);
      Wire.write (Val);
      Wire.endTransmission ();
      Wire.requestFrom(8, 5);    // request 3 bytes from slave device #8
      int i=0; //counter for each bite as it arrives
      while (Wire.available()) { 
        t[i] = Wire.read(); // every character that arrives it put in order in the empty array "t"
        i=i+1;
      }
      Val=0;
      Wire.beginTransmission (TEMP_SENSOR_ADDRESS);
      Wire.write (Val);
      Wire.endTransmission ();
      int temperat = atoi(t);
    } 
}

void sendmint() {
  Serial.println();
  Serial.print("Trimit EEPROM mintemp = ");
  Serial.print(mintemp);
  Serial.println();
  Wire.beginTransmission(TEMP_SENSOR_ADDRESS);
  Wire.write(mintemp);
  delay(50);
  Wire.endTransmission();
  delay(450);
}

void sendmaxt() {
  Wire.beginTransmission(TEMP_SENSOR_ADDRESS);
  Serial.println();
  Serial.print("Trimit EEPROM maxtemp = ");
  Serial.print(maxtemp+30);
  Serial.println();
  Wire.write(maxtemp+30);
  delay(50);
  Wire.endTransmission();
  delay(450);
}
