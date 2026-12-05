// voiture.ino : étapes P3 et P4 (relais PC <-> Uno + point d'accès Wi-Fi)
//
// Le même fichier sert aux deux voitures. La carte choisie dans l'IDE
// décide toute seule des réglages, rien à modifier à la main :
//   - « ESP32 Wrover Module »  -> voiture L (Freenove ESP32-WROVER CAM)
//   - « ESP32S3 Dev Module »   -> voiture J (GOOUUU ESP32-S3-CAM)

#include <WiFi.h>
#include <WebServer.h>

#if defined(CONFIG_IDF_TARGET_ESP32S3)
  // ---- Voiture J : ESP32-S3-CAM ----
  // Sur la S3, la caméra prend le GPIO 13 : on utilise 21 et 14.
  const char *NOM_RESEAU = "TNG_Car_J";
  const int CANAL_WIFI = 6;      // canal différent de L pour ne pas se brouiller
  const int RECOIT_UNO = 21;     // reçoit D3 de l'UNO, par le diviseur
  const int ENVOIE_UNO = 14;     // va sur D2 de l'UNO
#else
  // ---- Voiture L : ESP32-WROVER CAM ----
  const char *NOM_RESEAU = "TNG_Car_L";
  const int CANAL_WIFI = 1;
  const int RECOIT_UNO = 13;     // reçoit D3 de l'UNO, par le diviseur
  const int ENVOIE_UNO = 14;     // va sur D2 de l'UNO
#endif

const char *MOT_DE_PASSE = "123456789";
WebServer serveur(80);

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

  Serial.print("\n");
  Serial.print(NOM_RESEAU);
  Serial.print(" IP : ");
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
