#include <WiFi.h>
#include <WebServer.h>

const char *NOM_RESEAU = "TNG_Car_L";
const char *MOT_DE_PASSE = "123456789";
const int CANAL_WIFI = 1;
WebServer serveur(80);

const int RECOIT_UNO = 13;    // reçoit D3 de l'UNO, par le diviseur
const int ENVOIE_UNO = 14;   // va sur D2 de l'UNO

void pageAccueil(){
  serveur.send(200, "text/plain", "ok");
}

void setup() {
  // put your setup code here, to run once: 
  delay(1000);
  Serial.begin(115200);
  Serial2.begin(9600, SERIAL_8N1, RECOIT_UNO, ENVOIE_UNO);

  WiFi.mode(WIFI_AP);
  WiFi.softAP(NOM_RESEAU, MOT_DE_PASSE, CANAL_WIFI);
  WiFi.setTxPower(WIFI_POWER_8_5dBm);   // moins de courant au démarrage du Wi-Fi
  WiFi.setSleep(false);

  Serial.print("\n Dazaniel IP : ");
  Serial.println(WiFi.softAPIP());

  serveur.on("/", pageAccueil);
  serveur.begin();

}

void loop() {
  // put your main code here, to run repeatedly:
  while(Serial.available()) Serial2.write(Serial.read()); // PC -> UNO
  while(Serial2.available()) Serial.write(Serial2.read()); // UNO -> PC

  serveur.handleClient();

}
