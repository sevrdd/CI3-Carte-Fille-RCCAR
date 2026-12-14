#ifndef ECRAN_H
#define ECRAN_H

#include "Arduino.h"
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "user_define.h"
#include "Information.h"
#include "Accelerometre.h"

// SSD1306 OLED on the same I2C bus as the BMI323.
// Needs libraries: "Adafruit SSD1306" + "Adafruit GFX Library" (Library Manager).
class Ecran {
private:
  Adafruit_SSD1306 display;
  bool pret = false;
  bool inverse = false;
  unsigned long dernier_rafraichissement = 0;

public:
  // Both I2C clock speeds = 400 kHz so the display never slows down the IMU reads
  Ecran() : display(OLED_WIDTH, OLED_HEIGHT, &Wire, -1, 400000UL, 400000UL) {}

  // Call AFTER the bus is started (Accelerometre::initialisation_capteur does Wire.begin)
  bool initialisation() {
    // last arg false = do NOT call Wire.begin() again (it would reset the pins)
    if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_I2C_ADDR, true, false)) {
      Serial.println("[OLED] SSD1306 not found -> check OLED_I2C_ADDR in user_define.h (0x3C or 0x3D)");
      pret = false;
      return false;
    }
    display.clearDisplay();
    display.setTextColor(SSD1306_WHITE);
    display.setTextSize(1);
    display.setCursor(0, 0);
    display.println("Booting...");
    display.display();
    Serial.printf("[OLED] SSD1306 ready at 0x%02X\n", OLED_I2C_ADDR);
    pret = true;
    return true;
  }

  // Self-throttled: call it every loop, it only redraws every ECRAN_INTERVAL_MS.
  void mettre_a_jour(unsigned long now, const Accelerometre& acc, bool moteurs_actifs) {
    if (!pret) return;
    if (now - dernier_rafraichissement < ECRAN_INTERVAL_MS) return;
    dernier_rafraichissement = now;

    int   pct = Information::donnees.pourcentage;
    float v   = Information::donnees.tension;
    bool  renverse = acc.est_renverse();

    // Invert the whole screen while flipped (only send the command on change)
    if (renverse != inverse) {
      inverse = renverse;
      display.invertDisplay(inverse);
    }

    display.clearDisplay();
    display.setTextColor(SSD1306_WHITE);
    display.setTextSize(1);

    // --- battery text + bar ---
    display.setCursor(0, 0);
    display.printf("BAT %3d%%  %.2fV", pct, v);
    int hauteur_barre = (OLED_HEIGHT >= 64) ? 8 : 6;
    display.drawRect(0, 9, OLED_WIDTH, hauteur_barre, SSD1306_WHITE);
    int largeur = (OLED_WIDTH - 4) * constrain(pct, 0, 100) / 100;
    display.fillRect(2, 11, largeur, hauteur_barre - 4, SSD1306_WHITE);

    const char* etat = !acc.capteur_pret() ? "IMU ERR" : (renverse ? "FLIPPED" : "UPRIGHT");

#if OLED_HEIGHT >= 64
    // --- 128x64 layout ---
    display.setCursor(0, 24);
    display.printf("X%+.2f  Y%+.2f g", acc.acc_x, acc.acc_y);

    display.setTextSize(2);
    display.setCursor(0, 36);
    display.printf("Z%+.2f g", acc.acc_z);

    display.setTextSize(1);
    display.setCursor(0, 56);
    display.printf("%s  MOT:%s", etat, moteurs_actifs ? "ON" : "OFF");
#else
    // --- 128x32 layout ---
    display.setCursor(0, 16);
    display.printf("X%+.2f Y%+.2f", acc.acc_x, acc.acc_y);
    display.setCursor(0, 24);
    display.printf("Z%+.2f %s", acc.acc_z, etat);
#endif

    display.display();
  }
};

#endif // ECRAN_H
