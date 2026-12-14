#ifndef MOTEUR_H
#define MOTEUR_H

#include "Arduino.h"
#include "driver/mcpwm.h"
#include "user_define.h"
#include "Commande.h"

class Moteur : public Commande {
public:
  int direction = 0; 
  int cote = 0;      
  int vitesse = 0;   
  bool actif = true; 
  int pin[4] = {RIGHT_MOTOR_FWD, RIGHT_MOTOR_BWD, LEFT_MOTOR_FWD, LEFT_MOTOR_BWD};

  void initialisation() {
    
    mcpwm_gpio_init(MCPWM_UNIT_0, MCPWM0A, pin[0]);
    mcpwm_gpio_init(MCPWM_UNIT_0, MCPWM0B, pin[1]);

    
    mcpwm_gpio_init(MCPWM_UNIT_0, MCPWM1A, pin[2]);
    mcpwm_gpio_init(MCPWM_UNIT_0, MCPWM1B, pin[3]);

    
    mcpwm_config_t pwm_config;
    pwm_config.frequency = 5000;              
    pwm_config.cmpr_a = 0;                    
    pwm_config.cmpr_b = 0;
    pwm_config.counter_mode = MCPWM_UP_COUNTER;
    pwm_config.duty_mode = MCPWM_DUTY_MODE_0;

    
    mcpwm_init(MCPWM_UNIT_0, MCPWM_TIMER_0, &pwm_config); 
    mcpwm_init(MCPWM_UNIT_0, MCPWM_TIMER_1, &pwm_config); 

    stop();
  }

  void stop() {
#if MOTOR_LOG
    Serial.println("Stopping motors");
#endif
    mcpwm_set_duty(MCPWM_UNIT_0, MCPWM_TIMER_0, MCPWM_OPR_A, 0);
    mcpwm_set_duty(MCPWM_UNIT_0, MCPWM_TIMER_0, MCPWM_OPR_B, 0);
    mcpwm_set_duty(MCPWM_UNIT_0, MCPWM_TIMER_1, MCPWM_OPR_A, 0);
    mcpwm_set_duty(MCPWM_UNIT_0, MCPWM_TIMER_1, MCPWM_OPR_B, 0);
  }

  void toggle() {
    actif = !actif;
    if (!actif) {
      stop();
    }
  }

  // Used by the accelerometer safety: cut motors NOW and refuse to drive until re-enabled
  void desactiver() {
    actif = false;
    vitesse = 0;
    direction = 0;
    stop();
  }

  void activer() {
    actif = true;
  }

  void accelerer(int y) {
    vitesse = y;
  }

  void tourner(int x) {
    direction = x;
  }

  void duty_cycle() {
    
    if (!actif) {
#if MOTOR_LOG
      Serial.println("Tilt detected - motors disabled for safety");
#endif
      stop();
      return;
    }

    int x = direction;
    int y = vitesse;

#if MOTOR_LOG
    Serial.printf("Joystick X: %d, Y: %d\n", x, y);
#endif

    
    if (abs(x) < 10 && abs(y) < 10) {
#if MOTOR_LOG
      Serial.println("X and Y below threshold, stopping motors");
#endif
      stop();
    }

    
    float turn_factor = 1.0f - pow(abs(x) / 100.0f, 2.0f);
    turn_factor = max(0.9f, min(1.0f, turn_factor));

    
    int adjusted_x = (y < -10) ? -x : x;
    float weight = 0.5f;
    int duty_cycle_right = y + (adjusted_x * weight);
    int duty_cycle_left  = y - (adjusted_x * weight);

    duty_cycle_right *= turn_factor;
    duty_cycle_left  *= turn_factor;

    duty_cycle_right = max(-100, min(100, duty_cycle_right));
    duty_cycle_left  = max(-100, min(100, duty_cycle_left));

#if MOTOR_LOG
    Serial.printf("Duty Cycle Right: %d, Left: %d\n", duty_cycle_right, duty_cycle_left);
#endif

    
    if (duty_cycle_right > 0) {
      mcpwm_set_duty(MCPWM_UNIT_0, MCPWM_TIMER_0, MCPWM_OPR_A, duty_cycle_right);
      mcpwm_set_duty(MCPWM_UNIT_0, MCPWM_TIMER_0, MCPWM_OPR_B, 0);
    } else {
      mcpwm_set_duty(MCPWM_UNIT_0, MCPWM_TIMER_0, MCPWM_OPR_A, 0);
      mcpwm_set_duty(MCPWM_UNIT_0, MCPWM_TIMER_0, MCPWM_OPR_B, -duty_cycle_right);
    }

    if (duty_cycle_left > 0) {
      mcpwm_set_duty(MCPWM_UNIT_0, MCPWM_TIMER_1, MCPWM_OPR_A, 0);
      mcpwm_set_duty(MCPWM_UNIT_0, MCPWM_TIMER_1, MCPWM_OPR_B, duty_cycle_left);
    } else {
      mcpwm_set_duty(MCPWM_UNIT_0, MCPWM_TIMER_1, MCPWM_OPR_A, -duty_cycle_left);
      mcpwm_set_duty(MCPWM_UNIT_0, MCPWM_TIMER_1, MCPWM_OPR_B, 0);
    }
  }

  void update(const uint8_t *incomingData, int len) {
    
    Commande::reception_de_message(incomingData, len);

    
    tourner(donnees.jRX);
    accelerer(donnees.jRY);
    duty_cycle();
  }
};

#endif // MOTEUR_H