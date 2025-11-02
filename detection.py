# ls /dev/tty* pour verier le port serie de la carte

import time
import serial

# CONFIGURATION DES BROCHES
BOARD_PORT = '/dev/ttyUSB0'
BAUD_RATE = 9600  # la vitesse de l'Arduino
TRIG_PIN = 9
ECHO_PIN = 10
SERVO_PIN = 2
LED_ROUGE_PIN = 3
LED_BLEUE_PIN = 4
BUZZER_PIN = 5
SEUIL_DISTANCE = 10  # Seuil en cm

#  INITIALISATION 
ser = serial.Serial(BOARD_PORT, BAUD_RATE)
time.sleep(2)  # Attendre que la connexion soit établie

#  FONCTIONS 
def mesure_distance():
    ser.write(b'1')  # Envoyer une commande à l'Arduino pour mesurer la distance
    time.sleep(0.1)  # Attendre un peu pour que l'Arduino traite la commande
    distance = ser.readline()  # Lire la distance envoyée par l'Arduino en mode binaire
    print(f"Valeur reçue (binaire) : {distance}")  # Débogage

    try:
        # Convertir les données en chaîne et nettoyer
        distance_str = distance.decode('utf-8', errors='ignore').strip()  # Ignorer les erreurs de décodage
        return float(distance_str)
    except ValueError:
        print(f"=======> {distance_str}")
        return None  # Ou une valeur par défaut

def controler_leds(objet_proche):
    if objet_proche:
        ser.write(b'LED_ROUGE_ON')
        ser.write(b'LED_BLEUE_OFF')
    else:
        ser.write(b'LED_ROUGE_OFF')
        ser.write(b'LED_BLEUE_ON')

def controler_buzzer(actif):
    if actif:
        ser.write(b'BUZZER_ON')
    else:
        ser.write(b'BUZZER_OFF')

def rotation_servo(angle):
    ser.write(f'SERVO_{angle}'.encode())  # Envoyer l'angle au servo

# BOUCLE PRINCIPALE
try:
    while True:
        distance = mesure_distance()
        if distance is not None:  # Vérifier si la distance est valide
            print(f"Distance mesurée : {distance:.2f} cm")

            if distance <= SEUIL_DISTANCE:
                print("ALERTE : Objet PROCHE détecté !!!")
                controler_leds(True)
                controler_buzzer(True)
                rotation_servo(180)  # Rotation à 180°
            else:
                print("Objet ÉLOIGNÉ détecté")
                controler_leds(False)
                controler_buzzer(False)
                rotation_servo(0)  # Retour à 0°

        time.sleep(0.1)  # Délai avant la prochaine mesure

except KeyboardInterrupt:
    print("Arrêt du programme.")
finally:
    ser.close()  # Fermer la connexion série
