#include <Servo.h>

// --- Déclaration des deux servos ---
Servo servoVert;    // Servo pour le mouvement haut/bas
Servo servoHoriz;   // Servo pour le mouvement gauche/droite

// --- Broches des servos ---
int pinServoVert  = 9;  // Servo vertical (élévation)
int pinServoHoriz = 10;   // Servo horizontal (azimut)


// --- Broches des 4 LDR disposées en croix ---
int LDR_Haut   = A0;
int LDR_Bas    = A1;
int LDR_Gauche = A2;
int LDR_Droite = A3;

// --- Variables pour stocker les valeurs lues ---
int valHaut, valBas, valGauche, valDroite;

// --- Positions initiales des servos ---
int posHoriz = 90;  // Centre
int posVert  = 90;

// --- Seuil de sensibilité ---
int seuil = 50;     // Plus grand = moins sensible

void setup() {
  servoHoriz.attach(pinServoHoriz);
  servoVert.attach(pinServoVert);
  
  servoHoriz.write(posHoriz);  // Centre les servos au démarrage
  servoVert.write(posVert);
  
  Serial.begin(9600);
}

void loop() {
  // --- Lecture des 4 capteurs ---
  valHaut   = analogRead(LDR_Haut);
  valBas    = analogRead(LDR_Bas);
  valGauche = analogRead(LDR_Gauche);
  valDroite = analogRead(LDR_Droite);

  // --- Calcul des différences ---
  int diffHoriz = valDroite - valGauche;  // Différence gauche/droite
  int diffVert  = valBas - valHaut;       // Différence haut/bas

  // --- Affichage sur le moniteur série ---
  Serial.print("Haut: "); Serial.print(valHaut);
  Serial.print(" | Bas: "); Serial.print(valBas);
  Serial.print(" | Gauche: "); Serial.print(valGauche);
  Serial.print(" | Droite: "); Serial.print(valDroite);
  Serial.print(" || diffHoriz: "); Serial.print(diffHoriz);
  Serial.print(" | diffVert: "); Serial.println(diffVert);

  // --- Ajustement vertical (servo sur D9) ---
  if (abs(diffVert) > seuil) {
    if (diffVert > 0) posVert += 1;      // Lumière en haut → monte
    else posVert -= 1;                   // Lumière en bas → descend
  }
  
  // --- Ajustement horizontal (servo sur D10) ---
  if (abs(diffHoriz) > seuil) {
    if (diffHoriz > 0) posHoriz += 1;    // Lumière à gauche → tourne à gauche
    else posHoriz -= 1;                  // Lumière à droite → tourne à droite
  }



  // --- Limite les positions des servos ---
  posHoriz = constrain(posHoriz, 0, 180);
  posVert  = constrain(posVert, 0, 180);

  // --- Applique les nouvelles positions ---
  servoHoriz.write(posHoriz);
  servoVert.write(posVert);

  delay(50); // Petite pause pour la stabilité
}
