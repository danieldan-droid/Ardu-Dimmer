void refacereeeprom()
{
Serial.println("Start !");
delay(1000);
Serial.begin(115200);

EEPROM.begin(512);
Serial.println("Initiere EEPROM...");
delay(1000);
Serial.println("Start stergere !!");
delay(1000);
for (int i = 0; i < 512; i++)
  {
    EEPROM.write(i, 0);
  }
delay(1000);
Serial.println("Am sters ! Acum scriu noile informatii...");
 
EEPROM.write(100, 4);   
EEPROM.write(200, 128);
EEPROM.write(205, 1);  /// 0 - no license, 1 - starter, 2 - advanced, 3 - PRO
EEPROM.write(10, 6); //hourc1on
EEPROM.write(11, 0); //minc1on
EEPROM.write(12, 10); //hourc1off
EEPROM.write(13, 0); //minc1off
EEPROM.write(14, 18); //hourc2on
EEPROM.write(15, 30); //minc2on
EEPROM.write(16, 21); //hourc2off
EEPROM.write(17, 30); //minc2off
EEPROM.write(18, 1); //backlcdled
EEPROM.write(19, 0); //donoise
EEPROM.write(20, 0); //showl
EEPROM.write(21, 0); //nightbright
EEPROM.write(22, 0); //checkupg
EEPROM.write(41, 0); //led1state
EEPROM.write(42, 0); //led2state
EEPROM.write(43, 0); //led3state
EEPROM.write(44, 0); //led4state
EEPROM.write(45, 2); //maxledstate 0-AUTO 1-OFF 2-NIGHT
EEPROM.write(50, 15); //rampTime //fadetime
EEPROM.write(51, 30); //maxrampTime
EEPROM.write(52, 1); //wifiautocon
EEPROM.write(53, 1); //lcdTimeout
EEPROM.write(54, 30); //maxlcdTimeout

EEPROM.commit();
delay(1000);
versiune = EEPROM.read(100); //versiune 4
license = EEPROM.read(200); //licenta 128
payloadlic = EEPROM.read(205); //payloadlic
hourc1on = EEPROM.read(10);
minc1on = EEPROM.read(11);
hourc1off = EEPROM.read(12);
minc1off = EEPROM.read(13);
hourc2on = EEPROM.read(14);
minc2on = EEPROM.read(15);
hourc2off = EEPROM.read(16);
minc2off = EEPROM.read(17);
backlcdled = EEPROM.read(18);
donoise = EEPROM.read(19);
showl = EEPROM.read(20);
nightbright = EEPROM.read(21);
checkupg = EEPROM.read(22);
rampTime = EEPROM.read(50);
maxrampTime = EEPROM.read(51);
wifiautocon = EEPROM.read(52);
led1state = EEPROM.read(41);
led2state = EEPROM.read(42);
led3state = EEPROM.read(43);
led4state = EEPROM.read(44);
maxledstate = EEPROM.read(45);
lcdTimeout = EEPROM.read(53);
maxlcdTimeout = EEPROM.read(54);


Serial.println();
Serial.print("Versiune = ");
Serial.println(versiune);
Serial.print("License = ");
Serial.println(license);
Serial.print("LicenseWEB = ");
Serial.println(payloadlic);
Serial.print("rampTime = ");
Serial.println(rampTime);
Serial.print("maxrampTime = ");
Serial.println(maxrampTime);
Serial.print("led1state = ");
Serial.println(led1state);
Serial.print("led2state = ");
Serial.println(led2state);
Serial.print("led3state = ");
Serial.println(led3state);
Serial.print("led4state = ");
Serial.println(led4state);
Serial.print("maxledstate = ");
Serial.println(maxledstate);
Serial.print("hourc1on = ");
Serial.println(hourc1on);
Serial.print("minc1on = ");
Serial.println(minc1on);
Serial.print("hourc1off = ");
Serial.println(hourc1off);
Serial.print("minc1off = ");
Serial.println(minc1off);
Serial.print("hourc2on = ");
Serial.println(hourc2on);
Serial.print("minc2on = ");
Serial.println(minc2on);
Serial.print("hourc2off = ");
Serial.println(hourc2off);
Serial.print("minc2off = ");
Serial.println(minc2off);
Serial.print("wifiautocon = ");
Serial.println(wifiautocon);
Serial.print("backlcdled = ");
Serial.println(backlcdled);
Serial.print("donoise = ");
Serial.println(donoise);
Serial.print("showl = ");
Serial.println(showl);
Serial.print("nightbright = ");
Serial.println(nightbright);
Serial.print("checkupg = ");
Serial.println(checkupg);
Serial.print("lcdTimeout = ");
Serial.println(lcdTimeout);
Serial.print("maxlcdTimeout = ");
Serial.println(maxlcdTimeout);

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

EEPROM.end();
}
