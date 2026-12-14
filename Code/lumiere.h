#ifndef LUMIERE_H
#define LUMIERE_H

#include "Arduino.h"
#include "Adafruit_NeoPixel.h"
#include "user_define.h"
#include "Commande.h"

class Lumiere : public Commande {
private:
  Adafruit_NeoPixel pixelsBattery;

  uint8_t percentToPWM(int percent) {
    percent = constrain(percent, 0, 100);
    return (uint8_t)map(percent, 0, 100, 0, 255);
  }

public:
  int intensite = HIGH_BEAM_POWER;
  bool etat = false; 
  int pin = LIGHTS_PIN;
  uint32_t couleur = 0x0000FF;

  // Flashing (used when the car is flipped). Non-blocking: call mettre_a_jour_clignotement() often.
  bool clignote = false;
  bool phase_clignotement = false;
  unsigned long dernier_clignotement = 0;

  Lumiere() : pixelsBattery(NEOPIXEL_BATTERY_NUMBER, NEOPIXEL_BATTERY_PIN, NEO_GRB + NEO_KHZ800) {}

  void initialisation() {
    
    ledcAttach(pin, 5000, 8); 
    ledcWrite(pin, 0);        

    
    pixelsBattery.begin();
    pixelsBattery.setBrightness(NEOPIXEL_BRIGHTNESS);
    changer_la_couleur(0x0000FF); 
  }

  void toggle() {
    if (clignote) {            // flashing owns the LEDs: just remember the new state
      etat = !etat;
      return;
    }
    if (etat) {
      ledcWrite(pin, 0);
      etat = false;
    } else {
      ledcWrite(pin, percentToPWM(intensite));
      etat = true;
    }
  }

  void changer_la_couleur(uint32_t nouvelleCouleur) {
    couleur = nouvelleCouleur;
    if (clignote) return;      // restored when flashing stops
    pixelsBattery.fill(couleur);
    pixelsBattery.show();
  }

  void changer_l_intensite(int nouvelleIntensite) {
    intensite = nouvelleIntensite;
    if (etat && !clignote) {
      ledcWrite(pin, percentToPWM(intensite));
    }
  }

  void demarrer_clignotement() {
    if (clignote) return;
    clignote = true;
    phase_clignotement = false;
    dernier_clignotement = 0;  // first flash happens immediately
  }

  void arreter_clignotement() {
    if (!clignote) return;
    clignote = false;
    // put everything back how it was
    ledcWrite(pin, etat ? percentToPWM(intensite) : 0);
    pixelsBattery.fill(couleur);
    pixelsBattery.show();
  }

  void mettre_a_jour_clignotement(unsigned long now) {
    if (!clignote) return;
    if (now - dernier_clignotement < CLIGNOTEMENT_PERIODE_MS) return;
    dernier_clignotement = now;
    phase_clignotement = !phase_clignotement;

    pixelsBattery.fill(phase_clignotement ? COULEUR_CHUTE : 0x000000);
    pixelsBattery.show();
    ledcWrite(pin, phase_clignotement ? percentToPWM(HIGH_BEAM_POWER) : 0);
  }

  void update(const uint8_t *incomingData, int len) {
    
    Commande::reception_de_message(incomingData, len);

    
    if (donnees.sePressed) {
      Serial.println("SELECT button pressed, toggling lights");
      toggle();
    }
    if (donnees.uPressed && etat) {
      Serial.println("U button pressed, setting lights to high beam power");
      changer_l_intensite(HIGH_BEAM_POWER);
    }
    if (donnees.dPressed && etat) {
      Serial.println("D button pressed, setting lights to low beam power");
      changer_l_intensite(LOW_BEAM_POWER);
    }
  }
};

#endif // LUMIERE_H