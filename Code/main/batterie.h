#ifndef BATTERIE_H
#define BATTERIE_H

#include "Arduino.h"
#include "user_define.h"
#include "Information.h"
#include "Lumiere.h"

class Batterie : public Information {
public:
  int pourcentage = 0;
  float tension = 0.0f;
  int pin = ADC_BATTERY_PIN;
  int valeur_brute = 0;
  int threshold_rouge = BATTERY_RED_THRESHOLD;
  int threshold_jaune = BATTERY_YELLOW_THRESHOLD;
  float valeur_max = MAX_VOLTAGE;
  float valeur_min = MIN_VOLTAGE;

  void mettre_a_jour_les_donnees(Lumiere& lumiere) {
    Serial.println("-------------- Reading battery voltage --------------");
    valeur_brute = analogRead(pin);
    conversion();
    gestion_des_threshold(lumiere);
    
    donnees.tension = tension;
    donnees.pourcentage = pourcentage;
    Information::envoie_message();
  }

  void conversion() {
    
    tension = valeur_brute / 4095.0f * 3.3f * 2.0f + 0.24f;
    Serial.print("Voltage: ");
    Serial.println(tension);
    
    pourcentage = map(tension * 1000, valeur_min * 1000, valeur_max * 1000, 0, 100);
    if (pourcentage > 100) pourcentage = 100;
    if (pourcentage < 0) pourcentage = 0;

    Serial.print("Battery Percentage: ");
    Serial.println(pourcentage);
  }

  void gestion_des_threshold(Lumiere& lumiere) {
    if (pourcentage < threshold_rouge) {
      Serial.println("Battery low, setting LED to red");
      lumiere.changer_la_couleur(0xFF0000); 
    } else if (pourcentage < threshold_jaune) {
      Serial.println("Battery medium, setting LED to yellow");
      lumiere.changer_la_couleur(0xFFFF00); 
    } else {
      Serial.println("Battery good, setting LED to green");
      lumiere.changer_la_couleur(0x00FF00); 
    }
  }
};

#endif // BATTERIE_H