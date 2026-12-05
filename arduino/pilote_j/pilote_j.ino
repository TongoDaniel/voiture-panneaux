// pilote_j.ino : version voiture J de arduino/pilote/pilote.ino (étapes P3)
// Même protocole que la voiture L (Z S Q D C + vitesse, ex. Z150), mais avec
// les sens de rotation et la correction de ligne droite validés sur la voiture J
// en P2 (moteur_v2-jephte.ino).

#include <SoftwareSerial.h>
SoftwareSerial esp(2, 3); // (RX, TX)

const int ENA = 5;   // PWM vitesse côté gauche
const int IN1 = 4;  const int IN2 = 7;
const int IN3 = 8;  const int IN4 = 9;
const int ENB = 6;   // PWM vitesse côté droit

const unsigned long WATCHDOG_MS = 5000;
bool enMouvement = false;
unsigned long derniereCommande = 0;
const int VITESSE_DEFAUT = 150;

// P2-14 voiture J : 2 cm d'écart sur 2 m avec 0/0, donc aucune correction.
// Si la voiture part à droite, augmente reductionGauche ; à gauche, reductionDroite.
const int reductionGauche = 0;
const int reductionDroite = 0;

void gaucheAvant() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
}

void gaucheArriere() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
}

// P2-06 — Les 2 roues droites tournent vers l'avant.
void droiteAvant() {
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

// P2-07 — Les 2 roues droites tournent vers l'arrière.
void droiteArriere() {
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

// Applique une vitesse (0 à 255) à chaque côté.
void reglerVitesse(int gauche, int droite) {
  // Test P2-08 : essaie 100, 180, 255 et écoute la différence.
  analogWrite(ENA, constrain(gauche - reductionGauche, 0, 255));
  analogWrite(ENB, constrain(droite - reductionDroite, 0, 255));
}

void stop() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
  
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
  enMouvement = false;
}

void avancer() {
  gaucheAvant();
  droiteAvant();
}

void reculer() {
  gaucheArriere();
  droiteArriere();
}

// Voiture J : pivots validés en P2-11 et P2-12
void tournerGauche() {
  gaucheArriere();
  droiteAvant();
}

void tournerDroite() {
  gaucheAvant();
  droiteArriere();
}

void traiter(String ligne){
  if(ligne.length() == 0) return;
  char lettre = toupper(ligne.charAt(0));
  int vitesse = VITESSE_DEFAUT;
  if(ligne.length() > 1){
    vitesse = ligne.substring(1).toInt();   // "150" -> 150
    vitesse = constrain(vitesse, 0, 255);   // jamais hors de 0..255
  }
  Serial.print("Lettre : ");      Serial.print(lettre);
  Serial.print(", vitesse : ");   Serial.println(vitesse);

  switch (lettre) {
    case 'Z': avancer(); break;
    case 'S': reculer(); break;
    case 'Q': tournerGauche(); break;
    case 'D': tournerDroite(); break;
    case 'C': stop(); break;
    default:Serial.println("Commande inconnue"); return;
  }
  reglerVitesse(vitesse, vitesse);
  enMouvement = true;
  derniereCommande = millis();    // l'heure de la commande
}


void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);   // moniteur USB
  esp.begin(9600);      // liaison carte caméra
  esp.setTimeout(50);
  
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  stop();                         // sécurité : rien ne bouge au démarrage
  Serial.println("Pilote J pret : Z S Q D C (+ vitesse, ex. Z150)");

}

void loop() {
  // put your main code here, to run repeatedly:
  if(esp.available()){                            // un caravtère sur D2
    String ligne = esp.readStringUntil('\n');     // jusqu'au retour à la ligne
    ligne.trim();                                 // enlève \n et espaces
    // Serial.print("Recu de l'ESP32 : " );
    // Serial.println(ligne);  
    // if(ligne == "PING"){
    //   esp.println("PONG");
    // }
    traiter(ligne);
  }

  if(enMouvement && millis()  - derniereCommande > WATCHDOG_MS){
    stop();
    Serial.println("Watchdog : Dû à une absence de commande la voiture s'est arretée, STOP");
  }

}
