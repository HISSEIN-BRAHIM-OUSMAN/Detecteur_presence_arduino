// BIBLIOTHEQUE POUR SERVOMOTEUR
#include <Servo.h>

// CONFIGURATION DES PINS
const int TRIG_PIN = 9; // Broche au quel le capteur est configuree pour l'emission du signal
const int ECHO_PIN = 10; // Broche au quel le capteur est configuree en entree 
const int SERVO_PIN = 2; // Broche au quel le servomoteur est branchee 
const int LED_ROUGE = 3; // Broche au quelle la Led rouge est branchee 
const int LED_BLEUE = 4; // Broche au quelle la Led bleu est branchee 
const int BUZZER_PIN = 5; // Broche pour le buzzer

// CONSTANTES
const int SEUIL_DISTANCE = 10;  // Seuil en cm
const int DELAI_MESURE = 100;   // Délai entre mesures en ms
const int VITESSE_ROTATION = 0; // Délai entre chaque degré (ms)

// OBJETS 
Servo monServo;

// VARIABLES GLOBALES 
int angleActuel = 90; // Position initiale du servo
bool dernierEtatProche = false;

// FONCTION DE MESURE DE DISTANCE
float mesureDistance() {
  // Envoi de l'impulsion ultrason
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  
  // Lecture de l'écho
  long duree = pulseIn(ECHO_PIN, HIGH, 30000); // Timeout de 30ms
  
  // Calcul de la distance
  if (duree == 0) {
    return -1; // Aucun écho reçu
  }
  
  float distance = duree * 0.034 / 2;
  return distance;
}

// FONCTION DE ROTATION PROGRESSIVE DU SERVO
void rotationProgressive(int angleDebut, int angleFin) {
  Serial.print("Rotation du servo de ");
  Serial.print(angleDebut);
  Serial.print("° à ");
  Serial.print(angleFin);
  Serial.println("°");
  
  if (angleDebut < angleFin) {
    // Rotation de 0° vers 180° (sens horaire)
    for (int angle = angleDebut; angle <= angleFin; angle++) {
      monServo.write(angle);
      angleActuel = angle;
      delay(VITESSE_ROTATION);
    }
  } else {
    // Rotation de 180° vers 0° (sens anti-horaire)
    for (int angle = angleDebut; angle >= angleFin; angle--) {
      monServo.write(angle);
      angleActuel = angle;
      delay(VITESSE_ROTATION);
    }
  }
}

// FONCTION DE CONTRÔLE DES LEDS
void controlerLEDs(bool objetProche) {
  if (objetProche) {
    digitalWrite(LED_ROUGE, HIGH);
    digitalWrite(LED_BLEUE, LOW);
    Serial.println(">>> LED ROUGE activée");
  } else {
    digitalWrite(LED_ROUGE, LOW);
    digitalWrite(LED_BLEUE, HIGH);
    Serial.println(">>> LED BLEUE activée");
  }
}

// FONCTION DE CONTRÔLE DU BUZZER 
void controlerBuzzer(bool actif) {
  if (actif) {
    tone(BUZZER_PIN, 1000); // Émettre un son à 1000 Hz
    Serial.println("Buzzer activé");
  } else {
    noTone(BUZZER_PIN); // Arrêter le son
    Serial.println("Buzzer désactivé");
  }
}

// CONFIGURATION INITIALE
void setup() {
  // Initialisation du port série
  Serial.begin(9600);
  Serial.println("========================================");
  Serial.println("  Système de Détection avec Rotation  ");
  Serial.println("========================================");
  Serial.println("Initialisation...");
  
  // Configuration des pins
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(LED_ROUGE, OUTPUT);
  pinMode(LED_BLEUE, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT); // Initialiser la broche du buzzer
  
  // Initialisation du servomoteur à 90°
  monServo.attach(SERVO_PIN);
  monServo.write(90);
  angleActuel = 90;
  
  // État initial des LEDs et du buzzer (éteints)
  digitalWrite(LED_ROUGE, LOW);
  digitalWrite(LED_BLEUE, LOW);
  controlerBuzzer(false);
  
  delay(1000);
  Serial.println("Système prêt !");
  Serial.println("========================================\n");
}

//  BOUCLE PRINCIPALE
void loop() {
  // Mesure de la distance
  float distance = mesureDistance();
  
  // Vérification de la validité de la mesure
  if (distance < 0) {
    Serial.println("Erreur : Aucun écho reçu");
    delay(DELAI_MESURE);
    return;
  }
  
  // Affichage de la distance
  Serial.print("Distance mesurée : ");
  Serial.print(distance);
  Serial.println(" cm");
  
  // Logique de décision selon la distance
  if (distance <= SEUIL_DISTANCE) {
    // ===== CAS 1 : Distance ≤ 10 cm =====
    Serial.println("ALERTE : Objet PROCHE détecté !");
    
    // Allumer LED rouge et activer le buzzer
    controlerLEDs(true);
    controlerBuzzer(true);
    
    // Rotation de 0° à 180° (sens horaire)
    if (angleActuel != 180 || !dernierEtatProche) {
      rotationProgressive(0, 180);
    }
    
    dernierEtatProche = true;
    
  } else {
    //  Distance > 10 cm
    Serial.println("Objet ÉLOIGNÉ détecté");
    
    // Allumer LED bleue et désactiver le buzzer
    controlerLEDs(false);
    controlerBuzzer(false);
    
    // Rotation de 180° à 0° (sens anti-horaire)
    if (angleActuel != 0 || dernierEtatProche) {
      rotationProgressive(180, 0);
    }
    
    dernierEtatProche = false;
  }
  
  Serial.print("Position actuelle du servo : ");
  Serial.print(angleActuel);
  Serial.println("°");
  Serial.println("----------------------------------------\n");
  
  // Délai avant la prochaine mesure
  delay(DELAI_MESURE);
}
