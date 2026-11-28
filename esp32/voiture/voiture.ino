// voiture.ino : étape P3-04, un simple pont
const int RECOIT_UNO = 13;    // reçoit D3 de l'UNO, par le diviseur
const int ENVOIE_UNO = 14;   // va sur D2 de l'UNO

void setup() {
  // put your setup code here, to run once: 
  Serial.begin(115200);
  Serial2.begin(9600, SERIAL_8N1, RECOIT_UNO, ENVOIE_UNO);

}

void loop() {
  // put your main code here, to run repeatedly:
  while(Serial.available()) Serial2.write(Serial.read()); // PC -> UNO
  while(Serial2.available()) Serial.write(Serial2.read()); // UNO -> PC

}
