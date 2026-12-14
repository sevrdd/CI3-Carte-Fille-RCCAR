#ifndef ROBOT_H
#define ROBOT_H

#include "Arduino.h"
#include "user_define.h"
#include "Lumiere.h"
#include "Moteur.h"
#include "Batterie.h"
#include "Accelerometre.h"
#include "Ecran.h"

class Robot {
private:
  unsigned long lastIMUReading = 0;
  const unsigned long IMUInterval = 50;

  unsigned long lastBatteryCheck = 0;
  const unsigned long BatteryCheckInterval = 30000;

  bool etait_renverse = false;

  volatile unsigned long derniere_commande = 0;
  volatile bool lien_actif = false;

#if OFFLINE_MODE
  bool simulation_moteur = false;
  bool dernier_etat_bouton = HIGH;
  unsigned long lastOfflinePrint = 0;
#endif

  void gerer_renversement() {
    bool renverse = accelerometre.est_renverse();

    if (renverse && !etait_renverse) {
      Serial.println("!!! TILT LIMIT EXCEEDED -> motors OFF");
      moteur.desactiver();
      lumiere.demarrer_clignotement();       
    } else if (!renverse && etait_renverse) {
      Serial.println("Back under recover angle -> motors enabled");
      moteur.activer();
      lumiere.arreter_clignotement();           
      batterie.gestion_des_threshold(lumiere);  
    }
    etait_renverse = renverse;
  }

#if OFFLINE_MODE
  void mode_hors_ligne(unsigned long now) {
    bool bouton = digitalRead(BUTTON_PIN);
    if (bouton == LOW && dernier_etat_bouton == HIGH) {
      simulation_moteur = !simulation_moteur;
      Serial.printf("[OFFLINE] fake drive %s\n", simulation_moteur ? "ON" : "OFF");
      if (!simulation_moteur) moteur.stop();
    }
    dernier_etat_bouton = bouton;

    if (simulation_moteur) {
      moteur.tourner(0);
      moteur.accelerer(OFFLINE_TEST_SPEED);
      moteur.duty_cycle();
    }

    if (now - lastOfflinePrint >= 250) {
      lastOfflinePrint = now;
      if (!accelerometre.capteur_pret()) {
        Serial.println("[OFFLINE] IMU not ready (see [IMU] messages above)");
      } else {
        Serial.printf("[OFFLINE] X=%+.2f Y=%+.2f Z=%+.2f g | tilt %.1f deg | |a|=%.2f%s | %s | motors %s | fake drive %s\n",
                      accelerometre.acc_x, accelerometre.acc_y, accelerometre.acc_z,
                      accelerometre.angle, accelerometre.norme,
                      accelerometre.mesure_valide ? "" : " (IGNORED)",
                      accelerometre.est_renverse() ? "TILTED" : "level",
                      moteur.actif ? "enabled" : "DISABLED",
                      simulation_moteur ? "ON" : "off");
      }
    }
  }
#endif

public:
  Lumiere lumiere;
  Moteur moteur;
  Accelerometre accelerometre;
  Batterie batterie;
  Ecran ecran;

  void initialisation(esp_now_recv_cb_t recvCallback) {

    moteur.initialisation();
    lumiere.initialisation();
    accelerometre.initialisation_capteur();  // also starts the I2C bus
    ecran.initialisation();                  // must come after the line above

#if OFFLINE_MODE
    pinMode(BUTTON_PIN, INPUT_PULLUP);
    Serial.println("*** OFFLINE MODE: ESP-NOW disabled. BOOT button = toggle fake drive ***");
#else
    moteur.initialisation_communication(recvCallback);
#endif

    Serial.println("Performing initial battery check...");
    batterie.mettre_a_jour_les_donnees(lumiere);

    Serial.println("Setup complete, entering main loop...");

    for (int i = 0; i < 6; i++) {
      lumiere.toggle();
      delay(100);
    }
  }

  void reception_commande(const uint8_t *incomingData, int len) {
    derniere_commande = millis();
    lien_actif = true;
    lumiere.update(incomingData, len);
    moteur.update(incomingData, len);  
  }

  void update() {
    unsigned long now = millis();

    lumiere.mettre_a_jour_clignotement(now);  
    ecran.mettre_a_jour(now, accelerometre, moteur.actif);  

    if (lien_actif && now - derniere_commande > COMMAND_TIMEOUT_MS) {
      lien_actif = false;
      Serial.println("!!! No controller message -> motors STOPPED (failsafe)");
      moteur.accelerer(0);
      moteur.tourner(0);
      moteur.stop();
    }

    if (now - lastIMUReading >= IMUInterval) {
      lastIMUReading = now;
      accelerometre.mettre_a_jour_les_donnees();
      gerer_renversement();
#if OFFLINE_MODE
      mode_hors_ligne(now);
#endif
    }

    if (now - lastBatteryCheck >= BatteryCheckInterval) {
      lastBatteryCheck = now;
      batterie.mettre_a_jour_les_donnees(lumiere);
    }
  }
};

#endif // ROBOT_H
