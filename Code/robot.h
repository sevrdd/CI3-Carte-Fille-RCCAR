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

  // Dead-man timer. Written from the ESP-NOW callback task, read from loop(), hence volatile.
  volatile unsigned long derniere_commande = 0;
  volatile bool lien_actif = false;

#if OFFLINE_MODE
  bool simulation_moteur = false;
  bool dernier_etat_bouton = HIGH;
  unsigned long lastOfflinePrint = 0;
#endif

  // Flip safety: cut the motors the instant the car goes upside down.
  void gerer_renversement() {
    bool renverse = accelerometre.est_renverse();

    if (renverse && !etait_renverse) {
      Serial.println("!!! FLIPPED -> motors OFF");
      moteur.desactiver();
      lumiere.demarrer_clignotement();       // flash neopixel + headlights
    } else if (!renverse && etait_renverse) {
      Serial.println("Upright again -> motors enabled");
      moteur.activer();
      lumiere.arreter_clignotement();           // restore headlights + neopixel
      batterie.gestion_des_threshold(lumiere);  // refresh battery colour
    }
    etait_renverse = renverse;
  }

#if OFFLINE_MODE
  void mode_hors_ligne(unsigned long now) {
    // BOOT button toggles the fake drive (sampled every 50 ms = free debounce)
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
      moteur.duty_cycle();  // does nothing but stop() while the motors are disabled
    }

    if (now - lastOfflinePrint >= 250) {
      lastOfflinePrint = now;
      if (!accelerometre.capteur_pret()) {
        Serial.println("[OFFLINE] IMU not ready (see [IMU] messages above)");
      } else {
        Serial.printf("[OFFLINE] X=%+.2f Y=%+.2f Z=%+.2f g | %s | motors %s | fake drive %s\n",
                      accelerometre.acc_x, accelerometre.acc_y, accelerometre.acc_z,
                      accelerometre.est_renverse() ? "FLIPPED" : "upright",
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
    moteur.update(incomingData, len);  // duty_cycle() refuses to drive while motors are disabled
  }

  void update() {
    unsigned long now = millis();

    lumiere.mettre_a_jour_clignotement(now);  // every loop for smooth flashing
    ecran.mettre_a_jour(now, accelerometre, moteur.actif);  // self-throttled

    // Failsafe: controller went silent -> stop the motors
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
