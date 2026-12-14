#ifndef ACCELEROMETRE_H
#define ACCELEROMETRE_H

#include "Arduino.h"
#include <Wire.h>
#include "user_define.h"
#include "Information.h"

class Accelerometre : public Information {
private:
  static constexpr uint8_t  REG_CHIP_ID    = 0x00;
  static constexpr uint8_t  REG_ACC_DATA_X = 0x03;  
  static constexpr uint8_t  REG_ACC_CONF   = 0x20;
  static constexpr uint8_t  REG_CMD        = 0x7E;
  static constexpr uint16_t CMD_SOFT_RESET = 0xDEAF;

  static constexpr uint16_t ACC_CONF_VALUE = 0x7018;
  static constexpr float    LSB_PER_G      = 8192.0f;  

  uint8_t adresse = 0;
  bool pret = false;
  bool renverse = false;
  int compteur = 0;
  int echecs_lecture = 0;
  unsigned long derniere_tentative_init = 0;
  unsigned long dernier_envoi = 0;
  bool dernier_etat_envoye = false;

  bool ecrire_registre(uint8_t addr, uint8_t reg, uint16_t valeur) {
    Wire.beginTransmission(addr);
    Wire.write(reg);
    Wire.write((uint8_t)(valeur & 0xFF));
    Wire.write((uint8_t)(valeur >> 8));
    return Wire.endTransmission() == 0;
  }

  bool lire_registres(uint8_t addr, uint8_t reg, uint8_t* buf, uint8_t len) {
    Wire.beginTransmission(addr);
    Wire.write(reg);
    if (Wire.endTransmission(false) != 0) return false;

    int attendu = len + 2;  
    if ((int)Wire.requestFrom((int)addr, attendu) != attendu) return false;

    Wire.read();  
    Wire.read();  
    for (uint8_t i = 0; i < len; i++) buf[i] = Wire.read();
    return true;
  }

  bool est_un_bmi323(uint8_t addr) {
    uint8_t b[2];
    if (!lire_registres(addr, REG_CHIP_ID, b, 2)) return false;
    return b[0] == 0x43;
  }

public:
  float acc_x = 0, acc_y = 0, acc_z = 0;  
  float angle = 0;                        
  float norme = 1.0f;                     
  bool mesure_valide = true;              

  bool initialisation_capteur() {
    Wire.begin(IMU_SDA_PIN, IMU_SCL_PIN);  
    Wire.setClock(400000);
    delay(5);

    adresse = 0;
    const uint8_t candidats[2] = {0x68, 0x69};
    for (int essai = 0; essai < 2 && adresse == 0; essai++) {  
      for (uint8_t a : candidats) {
        if (est_un_bmi323(a)) { adresse = a; break; }
      }
      delay(5);
    }

    if (adresse == 0) {
      Serial.println("[IMU] BMI323 NOT FOUND on 0x68/0x69 -> check wiring and IMU_SDA_PIN / IMU_SCL_PIN in user_define.h");
      pret = false;
      return false;
    }

    ecrire_registre(adresse, REG_CMD, CMD_SOFT_RESET);
    delay(100);

    if (!est_un_bmi323(adresse) || !ecrire_registre(adresse, REG_ACC_CONF, ACC_CONF_VALUE)) {
      Serial.println("[IMU] BMI323 found but configuration failed");
      pret = false;
      return false;
    }
    delay(20);

    Serial.printf("[IMU] BMI323 ready at 0x%02X\n", adresse);
    pret = true;
    echecs_lecture = 0;
    return true;
  }

  bool lecture_acceleration() {
    uint8_t b[6];
    if (!lire_registres(adresse, REG_ACC_DATA_X, b, 6)) return false;

    int16_t x = (int16_t)(b[0] | (b[1] << 8));
    int16_t y = (int16_t)(b[2] | (b[3] << 8));
    int16_t z = (int16_t)(b[4] | (b[5] << 8));
    if (z == (int16_t)0x8000) return true;  

    acc_x = x / LSB_PER_G;
    acc_y = y / LSB_PER_G;
    acc_z = (z / LSB_PER_G) * IMU_Z_SIGN;

    angle = atan2f(sqrtf(acc_x * acc_x + acc_y * acc_y), acc_z) * 57.29578f;

    norme = sqrtf(acc_x * acc_x + acc_y * acc_y + acc_z * acc_z);
    mesure_valide = (norme > ACC_NORME_MIN_G && norme < ACC_NORME_MAX_G);
    return true;
  }

  void detection_chute() {
    donnees.acc_z = acc_z;

    if (!mesure_valide) {     
      compteur = 0;
      donnees.fall_flag = renverse;  
      return;
    }

    if (!renverse) {
      if (angle > TILT_LIMIT_DEG) {
        if (++compteur >= FLIP_CONFIRM_SAMPLES) { renverse = true; compteur = 0; }
      } else {
        compteur = 0;
      }
    } else {
      if (angle < TILT_RECOVER_DEG) {
        if (++compteur >= FLIP_RECOVER_SAMPLES) { renverse = false; compteur = 0; }
      } else {
        compteur = 0;
      }
    }
    donnees.raw_acc_z = (angle > TILT_LIMIT_DEG);
    donnees.fall_flag = renverse;
    donnees.acc_z = acc_z;
  }

  void mettre_a_jour_les_donnees() {
    unsigned long now = millis();

    if (!pret) {  
      if (now - derniere_tentative_init < 2000) return;
      derniere_tentative_init = now;
      if (!initialisation_capteur()) return;
    }

    if (!lecture_acceleration()) {
      if (++echecs_lecture >= 5) {
        Serial.println("[IMU] Lost communication with BMI323, re-initialising...");
        pret = false;
      }
      return;
    }
    echecs_lecture = 0;

    detection_chute();

    if (renverse != dernier_etat_envoye || now - dernier_envoi >= 1000) {
      dernier_etat_envoye = renverse;
      dernier_envoi = now;
      Information::envoie_message();
    }
  }

  bool est_renverse() const { return renverse; }
  bool capteur_pret() const { return pret; }
};

#endif // ACCELEROMETRE_H
